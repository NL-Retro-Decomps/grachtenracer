"""The milestone celebrations' material (static/milestones.js): the cheering clips and the dancing GIFs.

  sounds()       the clips in static/sounds/solved/, as URLs; the page plays one at random (the grind machine's)
  dancers(n)     N dancing GIF URLs for /api/dancers: the picks of dancers.txt first (a random N when there are
                 more), the places left random GIFs of one of its `search:` lines (else "dance", rating g) when the
                 server has a GIPHY API key in $GIPHY_API_KEY. The search runs here, at most once per GIPHY_TTL
                 seconds per term, so the key never reaches the page. [] means the page's own stick figures."""
import logging
import random
import time
import urllib.parse
from pathlib import Path

import httpx

log = logging.getLogger(__name__)
HERE = Path(__file__).resolve().parent
SOLVED = HERE / 'static' / 'sounds' / 'solved'
AUDIO = ('.mp3', '.ogg', '.wav')
DANCERS_FILE = HERE / 'dancers.txt'
GIPHY_TTL = 600
_giphy = {}                     # search term -> (when, [gif urls])


def sounds() -> list:
    if not SOLVED.is_dir():
        return []
    return sorted(f'/static/sounds/solved/{p.name}' for p in SOLVED.iterdir() if p.suffix in AUDIO)


def gif_url(line):
    """The GIF of one dancers.txt line: a GIF's own https address as it is, a giphy.com page or a bare id as GIPHY's
    media address; None for anything else."""
    u = urllib.parse.urlparse(line)
    if u.scheme == 'https':
        if u.netloc.endswith('giphy.com') and u.path.lower().endswith(('.gif', '.webp')):
            return line
        if u.netloc.endswith('giphy.com'):
            parts = [x for x in u.path.split('/') if x]
            if parts and parts[0] in ('gifs', 'stickers', 'embed'):
                return gif_url(parts[-1].rsplit('-', 1)[-1])
        return None
    if line.isalnum():
        return f'https://media.giphy.com/media/{line}/giphy.gif'
    return None


def read_dancers():
    """(picked GIF urls, search terms) of dancers.txt"""
    picks, terms = [], []
    try:
        lines = DANCERS_FILE.read_text(encoding='utf-8').splitlines()
    except OSError:
        return picks, terms
    for line in (x.strip() for x in lines):
        if not line or line.startswith('#'):
            continue
        if line.lower().startswith('search:'):
            if line[7:].strip():
                terms.append(line[7:].strip())
        elif gif_url(line) and gif_url(line) not in picks:
            picks.append(gif_url(line))
    return picks, terms


def search(term, key, transport=None):
    """GIPHY's GIFs for TERM (rating g), cached; [] without a key or an answer"""
    if not key:
        return []
    at, urls = _giphy.get(term, (0, []))
    if time.time() - at > GIPHY_TTL or not urls:
        params = dict(api_key=key, q=term, limit=50, offset=random.randint(0, 100), rating='g')
        try:
            with httpx.Client(transport=transport, timeout=8) as http:
                data = http.get('https://api.giphy.com/v1/gifs/search', params=params).raise_for_status().json()['data']
        except (httpx.HTTPError, ValueError, KeyError) as e:
            log.warning('GIPHY did not answer: %s', type(e).__name__)
            return urls
        urls = [g['images']['fixed_height']['url'] for g in data
                if g.get('images', {}).get('fixed_height', {}).get('url', '').startswith('https://')]
        _giphy[term] = (time.time(), urls)
    return urls


def dancers(n, key='', transport=None):
    n = max(0, min(n, 12))
    picks, terms = read_dancers()
    out = random.sample(picks, min(n, len(picks)))
    if len(out) < n:
        found = [u for u in search(random.choice(terms or ['dance']), key, transport) if u not in out]
        out += random.sample(found, min(n - len(out), len(found)))
    random.shuffle(out)
    return out
