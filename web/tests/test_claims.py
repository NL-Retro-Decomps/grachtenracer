from datetime import timedelta

import pytest

from grachtenweb import claims, clock, db, ingest

from .conftest import fn, payload, sha


@pytest.fixture
def conn(settings):
    db.init(settings)
    c = db.connect(settings.db_path)
    ingest.store(c, payload([fn(0x401000 + 0x10 * i, 20) for i in range(claims.MAX_OPEN + 3)] + [fn(0x402000, 30, 'matched', 1.0)],
                            commit=sha(1)))
    yield c
    c.close()


def test_one_open_claim_per_function(conn):
    claims.claim(conn, 'alice', 0x401000)
    with pytest.raises(claims.ClaimError, match='alice is already working'):
        claims.claim(conn, 'bob', 0x401000)
    with pytest.raises(claims.ClaimError, match='already claimed'):
        claims.claim(conn, 'ALICE', 0x401000)


def test_at_most_max_open_claims(conn):
    for i in range(claims.MAX_OPEN):
        claims.claim(conn, 'alice', 0x401000 + 0x10 * i)
    with pytest.raises(claims.ClaimError, match=f'{claims.MAX_OPEN} open claims'):
        claims.claim(conn, 'alice', 0x401000 + 0x10 * claims.MAX_OPEN)


def test_matched_and_unknown_functions_cannot_be_claimed(conn):
    with pytest.raises(claims.ClaimError, match='already matches'):
        claims.claim(conn, 'alice', 0x402000)
    with pytest.raises(claims.ClaimError, match='not in the inventory'):
        claims.claim(conn, 'alice', 0x499999)


def test_claims_expire_after_seven_days_and_can_be_extended(conn):
    a = claims.claim(conn, 'alice', 0x401000)
    claims.claim(conn, 'alice', 0x401010)
    clock.advance(timedelta(days=6))
    claims.extend(conn, a, 'alice')
    clock.advance(timedelta(days=2))
    claims.expire(conn)
    open_now = [r['address'] for r in claims.open_for(conn, 'alice')]
    assert open_now == [0x401000]
    claims.claim(conn, 'bob', 0x401010)


def test_release_by_owner_or_admin_only(conn):
    a = claims.claim(conn, 'alice', 0x401000)
    with pytest.raises(claims.ClaimError, match='not your claim'):
        claims.release(conn, a, 'bob')
    claims.release(conn, a, 'boss', is_admin=True)
    assert conn.execute('SELECT release_reason FROM claims WHERE id = ?', (a,)).fetchone()[0] == 'released by admin boss'
    with pytest.raises(claims.ClaimError, match='already ended'):
        claims.release(conn, a, 'alice')
