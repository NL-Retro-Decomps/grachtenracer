"""The milestone celebrations' cheering clips (static/milestones.js): the grind machine's solved clips in
static/sounds/solved/, as URLs; the page plays one at random."""
from pathlib import Path

HERE = Path(__file__).resolve().parent
SOLVED = HERE / 'static' / 'sounds' / 'solved'
AUDIO = ('.mp3', '.ogg', '.wav')


def sounds() -> list:
    if not SOLVED.is_dir():
        return []
    return sorted(f'/static/sounds/solved/{p.name}' for p in SOLVED.iterdir() if p.suffix in AUDIO)
