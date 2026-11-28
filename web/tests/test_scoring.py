import pytest

from grachtenweb import claims, db, ingest
from grachtenweb.scoring import awards_for, value

from .conftest import fn, payload, sha


def test_value_has_a_floor_for_tiny_functions():
    assert value(1) == 4
    assert value(7) == 4
    assert value(8) == 8
    assert value(184) == 184


@pytest.mark.parametrize('best, new, expected', [
    ('todo', 'matched', [('matched', 100)]),
    ('partial', 'matched', [('matched', 100)]),
    ('todo', 'effective', [('effective', 50)]),
    ('effective', 'matched', [('matched', 50)]),
    ('matched', 'matched', []),
    ('matched', 'effective', []),
    ('effective', 'effective', []),
    ('todo', 'partial', []),
    ('todo', 'stub', []),
])
def test_awards_for(best, new, expected):
    assert awards_for(100, best, new) == expected


@pytest.fixture
def conn(settings):
    db.init(settings)
    c = db.connect(settings.db_path)
    yield c
    c.close()


def points(conn):
    return {r['login']: round(r['p'], 2) for r in
            conn.execute('SELECT login, SUM(points) p FROM awards GROUP BY login')}


def test_first_match_earns_full_value_once(conn):
    ingest.store(conn, payload([fn(0x401000, 100, 'matched', 1.0), fn(0x401100, 50)], commit=sha(1)))
    ingest.store(conn, payload([fn(0x401000, 100, 'matched', 1.0), fn(0x401100, 50)], commit=sha(2),
                               contributors=['bob']))
    assert points(conn) == {'alice': 100}


def test_effective_then_matched_splits_between_prs(conn):
    ingest.store(conn, payload([fn(0x401000, 100, 'effective', 0.9)], commit=sha(1), contributors=['alice']))
    ingest.store(conn, payload([fn(0x401000, 100, 'matched', 1.0)], commit=sha(2), contributors=['bob']))
    assert points(conn) == {'alice': 50, 'bob': 50}


def test_regression_keeps_points_and_rematch_earns_nothing(conn):
    ingest.store(conn, payload([fn(0x401000, 100, 'matched', 1.0)], commit=sha(1)))
    ingest.store(conn, payload([fn(0x401000, 100, 'partial', 0.8)], commit=sha(2), contributors=['bob']))
    ingest.store(conn, payload([fn(0x401000, 100, 'matched', 1.0)], commit=sha(3), contributors=['carol']))
    assert points(conn) == {'alice': 100}
    row = conn.execute('SELECT status, best_status FROM functions').fetchone()
    assert (row['status'], row['best_status']) == ('matched', 'matched')
    assert conn.execute('SELECT COUNT(*) FROM changes').fetchone()[0] == 3


def test_points_are_split_between_coauthors_and_bots_get_nothing(conn):
    ingest.store(conn, payload([fn(0x401000, 90, 'matched', 1.0)], commit=sha(1),
                               contributors=['alice', 'Bob', 'bob', 'dependabot[bot]', 'carol']))
    assert points(conn) == {'alice': 30, 'Bob': 30, 'carol': 30}


def test_no_contributors_means_no_points_but_progress_counts(conn):
    result = ingest.store(conn, payload([fn(0x401000, 90, 'matched', 1.0)], commit=sha(1), contributors=[]))
    assert result['status'] == 'stored'
    assert points(conn) == {}
    assert conn.execute('SELECT best_status FROM functions').fetchone()[0] == 'matched'


def test_duplicate_commit_is_ignored(conn):
    body = payload([fn(0x401000, 90, 'matched', 1.0)], commit=sha(1))
    assert ingest.store(conn, body)['status'] == 'stored'
    assert ingest.store(conn, body)['status'] == 'duplicate'
    assert points(conn) == {'alice': 90}


def test_matching_releases_the_claim(conn):
    ingest.store(conn, payload([fn(0x401000, 90)], commit=sha(1)))
    claims.claim(conn, 'bob', 0x401000)
    ingest.store(conn, payload([fn(0x401000, 90, 'matched', 1.0)], commit=sha(2)))
    row = conn.execute('SELECT released_at, release_reason FROM claims').fetchone()
    assert row['released_at'] and row['release_reason'] == 'matched'


def test_functions_that_leave_the_inventory_are_removed(conn):
    ingest.store(conn, payload([fn(0x401000, 90), fn(0x401100, 10)], commit=sha(1)))
    claims.claim(conn, 'bob', 0x401100)
    result = ingest.store(conn, payload([fn(0x401000, 90)], commit=sha(2)))
    assert result['removed'] == 1
    assert [r[0] for r in conn.execute('SELECT address FROM functions')] == [0x401000]
    assert conn.execute('SELECT release_reason FROM claims').fetchone()[0] == 'removed'


@pytest.mark.parametrize('bad', [
    {},
    {'commit': 'xyz', 'progress': {'functions': [fn(1, 1)]}},
    payload([], commit=sha(1)),
    payload([{'address': '401000', 'size': 1, 'status': 'todo'}], commit=sha(1)),
    payload([fn(0x401000, 0)], commit=sha(1)),
    payload([{**fn(0x401000, 5), 'status': 'done'}], commit=sha(1)),
    {**payload([fn(0x401000, 5)], commit=sha(1)), 'pr': {'number': 'one'}},
    {**payload([fn(0x401000, 5)], commit=sha(1)), 'contributors': 'alice'},
])
def test_invalid_payloads_are_rejected(conn, bad):
    with pytest.raises(ingest.InvalidPayload):
        ingest.store(conn, bad)
    assert conn.execute('SELECT COUNT(*) FROM ingests').fetchone()[0] == 0
