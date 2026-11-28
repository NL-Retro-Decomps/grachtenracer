"""Server-side SVG for the progress-over-time chart.

One series (matched share of game bytes), so no legend: the title names it.
Marks follow the dataviz specs: 2px line, 10% area wash, end dot with a 2px
surface ring, hairline gridlines, labels in text colors.
"""
import json
import math

from . import clock

W, H = 720, 260
LEFT, RIGHT, TOP, BOTTOM = 76, 80, 18, 34


def nice_max(value: float) -> float:
    """A clean axis maximum just above value (in percent)."""
    if value <= 0:
        return 1.0
    exp = 10 ** math.floor(math.log10(value))
    for step in (1, 2, 2.5, 5, 10):
        if value <= step * exp:
            return step * exp
    return 10 * exp


def pct_label(v: float) -> str:
    if v == 0:
        return '0%'
    digits = 3 if v < 1 else 1 if v < 10 else 0
    return f'{v:.{digits}f}%'


def tick_label(v: float) -> str:
    text = f'{v:.4f}'.rstrip('0').rstrip('.')
    return f'{text}%'


def progress_chart(points: list) -> dict | None:
    """points: history rows (oldest first). Returns {'svg_parts', 'data'} or None below two points."""
    if len(points) < 2:
        return None
    times = [clock.parse(p['received_at']).timestamp() for p in points]
    values = [100 * p['matched_bytes'] / p['game_bytes'] if p['game_bytes'] else 0.0 for p in points]
    t0, t1 = times[0], times[-1]
    span = (t1 - t0) or 1.0
    ymax = nice_max(max(values) * 1.1)
    pw, ph = W - LEFT - RIGHT, H - TOP - BOTTOM

    def x(t):
        return LEFT + pw * (t - t0) / span

    def y(v):
        return TOP + ph * (1 - v / ymax)

    coords = [(round(x(t), 1), round(y(v), 1)) for t, v in zip(times, values)]
    line = ' '.join(f'{cx},{cy}' for cx, cy in coords)
    base = round(y(0), 1)
    area = f'{coords[0][0]},{base} {line} {coords[-1][0]},{base}'
    ticks = [ymax * i / 4 for i in range(5)]
    grid = [{'y': round(y(v), 1), 'label': tick_label(v)} for v in ticks]
    first, last = clock.parse(points[0]['received_at']), clock.parse(points[-1]['received_at'])
    xlabels = [{'x': LEFT, 'label': first.strftime('%-d %b %Y'), 'anchor': 'start'},
               {'x': W - RIGHT, 'label': last.strftime('%-d %b %Y'), 'anchor': 'end'}]
    data = [{'x': cx, 'y': cy, 'value': pct_label(v),
             'date': clock.parse(p['received_at']).strftime('%-d %b %Y %H:%M'),
             'pr': p['pr_number'], 'functions': p['matched_functions']}
            for (cx, cy), v, p in zip(coords, values, points)]
    return {
        'width': W, 'height': H, 'left': LEFT, 'right': W - RIGHT, 'top': TOP, 'bottom': base,
        'line': line, 'area': area, 'grid': grid, 'xlabels': xlabels,
        'end': {'x': coords[-1][0], 'y': coords[-1][1], 'label': pct_label(values[-1])},
        'data_json': json.dumps(data, separators=(',', ':')),
        'rows': list(reversed(data)),
    }
