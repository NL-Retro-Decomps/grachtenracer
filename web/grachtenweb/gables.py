"""The row of canal-house gables along the top of every page (the site's motif).

Drawn as plain SVG paths: step, neck, bell and spout gables of different widths
and heights, standing on the water line. Generated once at import.
"""
BASE = 64  # y of the water line
# (kind, width, height): a fixed street so the skyline is the same on every page.
STREET = [
    ('step', 46, 52), ('neck', 38, 60), ('bell', 42, 50), ('spout', 30, 42), ('step', 52, 58),
    ('bell', 36, 46), ('neck', 44, 62), ('spout', 34, 48), ('step', 40, 50), ('bell', 48, 56),
    ('neck', 36, 54), ('step', 44, 61), ('spout', 32, 44), ('bell', 40, 52), ('neck', 46, 58),
    ('step', 38, 48), ('bell', 44, 60), ('spout', 36, 46), ('neck', 40, 55), ('step', 50, 57),
    ('bell', 34, 45), ('neck', 42, 61), ('spout', 38, 49), ('step', 44, 53),
]
GAP = 2
# Twice the street, the second time in reverse order, so wide screens don't need scaling.
STREET = STREET + STREET[::-1]


def _house(kind, x, w, h):
    top = BASE - h
    shoulder = top + h * 0.34
    mid = x + w / 2
    if kind == 'step':
        steps, rise = 3, (shoulder - top) / 4
        pts = [(x, BASE), (x, shoulder)]
        for i in range(steps):
            sx = x + w * (i + 1) / 8
            pts += [(sx, shoulder - rise * i), (sx, shoulder - rise * (i + 1))]
        pts += [(x + w * 3 / 8, top), (x + w * 5 / 8, top)]
        for i in reversed(range(steps)):
            sx = x + w - w * (i + 1) / 8
            pts += [(sx, shoulder - rise * (i + 1)), (sx, shoulder - rise * i)]
        pts += [(x + w, shoulder), (x + w, BASE)]
        return 'M' + ' L'.join(f'{px:.1f},{py:.1f}' for px, py in pts) + ' Z'
    if kind == 'neck':
        neck = w * 0.22
        return (f'M{x:.1f},{BASE} L{x:.1f},{shoulder:.1f} L{mid - neck:.1f},{shoulder:.1f} '
                f'L{mid - neck:.1f},{top + 6:.1f} L{mid:.1f},{top:.1f} L{mid + neck:.1f},{top + 6:.1f} '
                f'L{mid + neck:.1f},{shoulder:.1f} L{x + w:.1f},{shoulder:.1f} L{x + w:.1f},{BASE} Z')
    if kind == 'bell':
        return (f'M{x:.1f},{BASE} L{x:.1f},{shoulder:.1f} '
                f'Q{x + w * 0.22:.1f},{shoulder:.1f} {x + w * 0.28:.1f},{top + 8:.1f} '
                f'Q{mid:.1f},{top - 4:.1f} {x + w * 0.72:.1f},{top + 8:.1f} '
                f'Q{x + w * 0.78:.1f},{shoulder:.1f} {x + w:.1f},{shoulder:.1f} L{x + w:.1f},{BASE} Z')
    # spout: a plain pointed gable
    return f'M{x:.1f},{BASE} L{x:.1f},{shoulder:.1f} L{mid:.1f},{top:.1f} L{x + w:.1f},{shoulder:.1f} L{x + w:.1f},{BASE} Z'


def _windows(x, w, h):
    top = BASE - h
    rows = max(2, int((h * 0.66) // 13))
    cols = 2 if w < 42 else 3
    ww, wh = w * 0.14, 7
    out = []
    for r in range(rows):
        wy = BASE - 10 - r * 12 - wh
        if wy < top + h * 0.38:
            break
        for c in range(cols):
            wx = x + w * (c + 1) / (cols + 1) - ww / 2
            out.append(f'M{wx:.1f},{wy:.1f} h{ww:.1f} v{wh} h{-ww:.1f} Z')
    return out


def build():
    houses, windows, x = [], [], 0.0
    for kind, w, h in STREET:
        houses.append(_house(kind, x, w, h))
        windows += _windows(x, w, h)
        x += w + GAP
    return {'width': round(x - GAP), 'height': BASE, 'houses': ' '.join(houses), 'windows': ' '.join(windows)}


SKYLINE = build()
