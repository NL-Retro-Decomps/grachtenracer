import json
import re

from fastapi.testclient import TestClient

from grachtenweb import db, queries, sim

from .conftest import fn, payload, post_ingest, sha


def build(client, n, matched, effective=0, contributors=('alice',)):
    """Build N of main: ten functions of 10 bytes, the first MATCHED matched and the next EFFECTIVE effective."""
    funcs = [fn(0x401000 + 0x10 * i, 10,
                'matched' if i < matched else 'effective' if i < matched + effective else 'todo')
             for i in range(10)]
    r = post_ingest(client, payload(funcs, commit=sha(n), contributors=contributors,
                                    pr={'number': 100 + n, 'title': f'Build {n}', 'author': contributors[0]}))
    assert r.status_code == 201, r.text


def data(page):
    return json.loads(re.search(r'id="milestone-data">([^<]*)<', page).group(1))


def test_checkpoints_count_matched_bytes_and_their_stretch(client, settings):
    build(client, 1, 0)
    build(client, 2, 1, effective=3, contributors=('alice',))     # 10%: effective does not count
    build(client, 3, 4, contributors=('bob', 'carol'))            # 20%, 30% and 40% at once
    build(client, 4, 3, contributors=('dave',))                   # a drop takes nothing back
    build(client, 5, 4, contributors=('erin',))                   # back at 40%: nothing new
    conn = db.connect(settings.db_path)
    ms = queries.milestones(conn)
    assert [m['at'] for m in ms] == [10, 20, 30, 40]
    assert [p['login'] for p in ms[0]['people']] == ['alice']
    assert ms[0]['pr_number'] == 102
    assert {p['login'] for p in ms[1]['people']} == {'bob', 'carol'}
    assert ms[1]['people'] == ms[3]['people']                       # one build, one stretch
    assert 'erin' not in {p['login'] for m in ms for p in m['people']}


def test_the_finish_names_everyone_who_helped(client, settings):
    build(client, 1, 0)
    build(client, 2, 5, contributors=('alice',))
    build(client, 3, 8, contributors=('bob',))
    build(client, 4, 10, contributors=('carol',))                 # 90% and 100% at once
    conn = db.connect(settings.db_path)
    ms = {m['at']: m['people'] for m in queries.milestones(conn)}
    assert [p['login'] for p in ms[90]] == ['carol']
    assert [p['login'] for p in ms[100]] == ['alice', 'bob', 'carol']      # most points first
    assert {p['login']: p['points'] for p in ms[100]} == \
        {p['login']: round(p['points'], 1) for p in queries.scoreboard(conn)}


def test_home_page_shows_the_milestones(client):
    build(client, 1, 2, contributors=('alice', 'bob'))
    page = client.get('/').text
    assert data(page)['milestones'] == [10, 20] and data(page)['sim'] is False
    assert 'id="milestone-20"' in page and 'id="milestone-10"' in page
    assert page.count('reached" style=') == 2
    assert 'href="/contributors/alice" data-avatar="https://github.com/alice.png?size=128"' in page
    assert '/static/milestones.js' in page


def test_home_page_without_milestones_has_no_script(client):
    build(client, 1, 0)
    page = client.get('/').text
    assert 'milestone-data' not in page and 'id="milestones"' not in page


def test_simulator(tmp_path, monkeypatch):
    monkeypatch.setenv('GRACHTENWEB_SIM_DATA', str(tmp_path))
    app = sim.make_app()
    with TestClient(app) as c:
        page = c.get('/').text
        assert data(page)['sim'] is True
        assert data(page)['milestones'] == [10, 20, 30]
        assert c.get('/sim/reach', params={'at': 60}).status_code == 200
        assert data(c.get('/').text)['milestones'] == [10, 20, 30, 40, 50, 60]
        assert c.get('/sim/version').json()['version']
        c.get('/sim/reset')
        page = c.get('/').text
        assert data(page)['milestones'] == [] and data(page)['sim'] is True


def test_home_page_lists_the_cheering_clips(client):
    build(client, 1, 2)
    r = client.get('/')
    sounds = data(r.text)['sounds']
    assert sounds and all(s.startswith('/static/sounds/solved/') for s in sounds)
    assert client.get(sounds[0]).status_code == 200
