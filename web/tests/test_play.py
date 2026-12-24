"""The Play page, which is there when the image has the browser version of the port."""
from dataclasses import replace

import pytest
from fastapi.testclient import TestClient

from grachtenweb.app import PLAY_FILES, create_app


@pytest.fixture
def play_dir(tmp_path):
    folder = tmp_path / 'play'
    folder.mkdir()
    for name in PLAY_FILES:
        (folder / name).write_text(f'// {name}')
    return folder


def client_with(settings, folder):
    return TestClient(create_app(replace(settings, play_dir=folder)))


def address(page):
    return page.text.split('data-files="', 1)[1].split('"', 1)[0]


def test_no_play_page_without_the_program(client, settings, play_dir):
    (play_dir / 'grachtenracer.wasm').unlink()
    for c in (client, client_with(settings, play_dir)):
        assert c.get('/play').status_code == 404
        home = c.get('/').text
        assert '/play' not in home and 'href="/" data-key="1" aria-current="page"' in home


def test_play_page(settings, play_dir):
    c = client_with(settings, play_dir)
    page = c.get('/play')
    assert page.status_code == 200
    assert 'href="/play" data-key="1" aria-current="page"' in page.text
    assert 'href="https://status.retrodecomps.nl/" data-key="7"' in page.text
    assert "'wasm-unsafe-eval'" in page.headers['content-security-policy']
    home = c.get('/')
    assert 'class="button play" href="/play"' in home.text
    assert "'wasm-unsafe-eval'" not in home.headers['content-security-policy']


def test_play_files_are_kept_until_they_change(settings, play_dir):
    c = client_with(settings, play_dir)
    base = address(c.get('/play'))
    wasm = c.get(base + 'grachtenracer.wasm')
    assert wasm.status_code == 200
    assert wasm.headers['content-type'] == 'application/wasm'
    assert 'immutable' in wasm.headers['cache-control']
    (play_dir / 'game.js').write_text('// newer')
    assert address(client_with(settings, play_dir).get('/play')) != base
