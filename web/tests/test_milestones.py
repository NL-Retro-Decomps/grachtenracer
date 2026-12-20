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


def test_home_page_shows_the_milestones(client):
    build(client, 1, 2, contributors=('alice', 'bob'))
    page = client.get('/').text
    assert data(page)['milestones'] == [10, 20] and data(page)['sim'] is False
    assert 'id="milestone-20"' in page and 'id="milestone-10"' in page
    assert page.count('reached" style=') == 2
    assert 'href="/contributors/alice"' in page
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


def test_home_page_lists_the_cheering_clips_and_allows_giphy(client):
    build(client, 1, 2)
    r = client.get('/')
    sounds = data(r.text)['sounds']
    assert sounds and all(s.startswith('/static/sounds/solved/') for s in sounds)
    assert client.get(sounds[0]).status_code == 200
    assert 'https://*.giphy.com' in r.headers['content-security-policy']


def test_dancers_without_a_key_are_the_picks_only(client, monkeypatch, tmp_path):
    from grachtenweb import fx
    picks = tmp_path / 'dancers.txt'
    picks.write_text('# a comment\nhttps://giphy.com/gifs/happy-dance-AbC123\nsearch: canal party\nnot a gif\n')
    monkeypatch.setattr(fx, 'DANCERS_FILE', picks)
    assert client.get('/api/dancers', params={'n': 3}).json() == ['https://media.giphy.com/media/AbC123/giphy.gif']


def test_dancers_search_giphy_with_the_servers_key(tmp_path, monkeypatch):
    import httpx
    from grachtenweb import config, fx
    from grachtenweb.app import create_app
    monkeypatch.setattr(fx, 'DANCERS_FILE', tmp_path / 'none.txt')
    monkeypatch.setattr(fx, '_giphy', {})
    asked = []

    def giphy(request):
        asked.append(request.url)
        return httpx.Response(200, json={'data': [
            {'images': {'fixed_height': {'url': f'https://media1.giphy.com/media/g{i}/200.gif'}}} for i in range(5)]
            + [{'images': {'fixed_height': {'url': 'http://insecure.example/x.gif'}}}]})
    settings = config.from_env({'GRACHTENWEB_DATA': str(tmp_path), 'GRACHTENWEB_SECRET_KEY': 's',
                                'GIPHY_API_KEY': 'k3y'})
    with TestClient(create_app(settings, http_transport=httpx.MockTransport(giphy))) as c:
        got = c.get('/api/dancers', params={'n': 3}).json()
        assert len(got) == 3 and all(u.startswith('https://media1.giphy.com/') for u in got)
        assert 'k3y' not in c.get('/').text
        c.get('/api/dancers', params={'n': 6})
    assert len(asked) == 1 and asked[0].params['q'] == 'dance' and asked[0].params['rating'] == 'g'
