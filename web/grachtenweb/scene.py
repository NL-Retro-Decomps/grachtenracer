"""The canal scene along the top of every page (the site's motif).

Our own drawing in the look of the game's intro: a hazy back row of houses, a
front row of gabled canal houses in brick, stone and painted facades, and a
brick arch bridge with an iron railing over the water. No game art is used.
Plain SVG paths, generated once at import; colors come from site.css.
"""
W, H = 1600, 104
WATER = H  # houses and bridge stand on the bottom edge; the quay bar below is the water

BRIDGE_DECK = 72  # y of the deck top

# Front row: (kind, width, height, facade). A fixed street, the same on every page.
FRONT = [
    ('step', 44, 70, 1), ('neck', 36, 80, 2), ('bell', 40, 66, 3), ('spout', 30, 58, 4),
    # bridge gap
    ('step', 50, 76, 3), ('bell', 36, 62, 1), ('neck', 44, 84, 4), ('spout', 34, 64, 2),
    ('step', 40, 68, 1), ('bell', 48, 74, 2), ('neck', 36, 72, 3), ('step', 44, 82, 4),
    ('spout', 32, 60, 1), ('bell', 40, 70, 4), ('neck', 46, 78, 2), ('step', 38, 64, 3),
    ('bell', 44, 80, 1), ('spout', 36, 62, 2), ('neck', 40, 74, 4), ('step', 50, 76, 3),
    ('bell', 34, 60, 2), ('neck', 42, 82, 1), ('spout', 38, 66, 3), ('step', 44, 72, 2),
    ('bell', 40, 68, 4), ('neck', 36, 78, 1), ('step', 46, 70, 2), ('spout', 32, 62, 3),
    ('bell', 42, 76, 1), ('neck', 40, 80, 4), ('step', 44, 66, 2), ('bell', 38, 72, 3),
    ('spout', 34, 60, 1), ('neck', 44, 82, 2), ('step', 40, 70, 4), ('bell', 46, 74, 1),
]
GAP = 1
LEFT_OF_BRIDGE = 4  # houses before the bridge
BRIDGE_SPAN = 270
BRIDGE_MARGIN = 2  # the same gap between the bridge and the houses on either side

# The bridge stands near the left, so phones (which show the left part) see it.
BRIDGE_X0 = sum(w for _, w, _, _ in FRONT[:LEFT_OF_BRIDGE]) + GAP * (LEFT_OF_BRIDGE - 1) + BRIDGE_MARGIN
BRIDGE_X1 = BRIDGE_X0 + BRIDGE_SPAN


def _gable(kind, x, w, h, base=WATER):
    top = base - h
    shoulder = top + h * 0.3
    mid = x + w / 2
    if kind == 'step':
        steps, rise = 3, (shoulder - top) / 4
        pts = [(x, base), (x, shoulder)]
        for i in range(steps):
            sx = x + w * (i + 1) / 8
            pts += [(sx, shoulder - rise * i), (sx, shoulder - rise * (i + 1))]
        pts += [(x + w * 3 / 8, top), (x + w * 5 / 8, top)]
        for i in reversed(range(steps)):
            sx = x + w - w * (i + 1) / 8
            pts += [(sx, shoulder - rise * (i + 1)), (sx, shoulder - rise * i)]
        pts += [(x + w, shoulder), (x + w, base)]
        return 'M' + ' L'.join(f'{px:.1f},{py:.1f}' for px, py in pts) + ' Z'
    if kind == 'neck':
        neck = w * 0.22
        return (f'M{x:.1f},{base} L{x:.1f},{shoulder:.1f} L{mid - neck:.1f},{shoulder:.1f} '
                f'L{mid - neck:.1f},{top + 6:.1f} L{mid:.1f},{top:.1f} L{mid + neck:.1f},{top + 6:.1f} '
                f'L{mid + neck:.1f},{shoulder:.1f} L{x + w:.1f},{shoulder:.1f} L{x + w:.1f},{base} Z')
    if kind == 'bell':
        return (f'M{x:.1f},{base} L{x:.1f},{shoulder:.1f} '
                f'Q{x + w * 0.22:.1f},{shoulder:.1f} {x + w * 0.28:.1f},{top + 8:.1f} '
                f'Q{mid:.1f},{top - 4:.1f} {x + w * 0.72:.1f},{top + 8:.1f} '
                f'Q{x + w * 0.78:.1f},{shoulder:.1f} {x + w:.1f},{shoulder:.1f} L{x + w:.1f},{base} Z')
    return f'M{x:.1f},{base} L{x:.1f},{shoulder:.1f} L{mid:.1f},{top:.1f} L{x + w:.1f},{shoulder:.1f} L{x + w:.1f},{base} Z'


def _windows(x, w, h):
    """Tall canal-house windows in rows, stopping below the gable."""
    top = WATER - h
    cols = 2 if w < 40 else 3
    ww, wh = w * 0.15, 9
    out = []
    for r in range(6):
        wy = WATER - 14 - r * 14 - wh
        if wy < top + h * 0.34:
            break
        for c in range(cols):
            wx = x + w * (c + 1) / (cols + 1) - ww / 2
            out.append(f'M{wx:.1f},{wy:.1f} h{ww:.1f} v{wh} h{-ww:.1f} Z')
    return out


def _back_row():
    """A hazy row of taller houses further down the canal."""
    out, x, i = [], -10.0, 0
    kinds = ('neck', 'step', 'spout', 'step', 'neck', 'bell')
    while x < W:
        w = 30 + (i * 11) % 16
        h = 88 + (i * 7) % 12
        out.append(_gable(kinds[i % len(kinds)], x, w, h))
        x += w + 1
        i += 1
    return ' '.join(out)


def _deck_y(x):
    """Top of the humped deck: a gentle curve, highest mid-span."""
    x0, x1 = BRIDGE_X0, BRIDGE_X1
    t = (x - x0) / (x1 - x0)
    return BRIDGE_DECK + 8 - 16 * 4 * t * (1 - t)


def _bridge():
    x0, x1 = BRIDGE_X0, BRIDGE_X1
    span = x1 - x0
    mid = x0 + span / 2
    top = BRIDGE_DECK - 8  # control point height for the hump
    body = f'M{x0},{WATER} L{x0},{_deck_y(x0):.1f} Q{mid:.1f},{top - 8:.1f} {x1},{_deck_y(x1):.1f} L{x1},{WATER} Z'
    arches, rings = [], []
    for cx, r in ((x0 + span * 0.2, 24), (x0 + span * 0.5, 32), (x0 + span * 0.8, 24)):
        spring = WATER - r * 0.3
        rise = r * 0.95
        arch = (f'M{cx - r:.1f},{WATER} L{cx - r:.1f},{spring:.1f} '
                f'A{r},{rise:.1f} 0 0 1 {cx + r:.1f},{spring:.1f} L{cx + r:.1f},{WATER} Z')
        arches.append(arch)
        rings.append(f'M{cx - r - 3:.1f},{spring:.1f} A{r + 3},{rise + 3:.1f} 0 0 1 {cx + r + 3:.1f},{spring:.1f}')
    # Railing following the deck: top rail, lower rail, posts.
    xs = list(range(x0 + 3, x1 - 1, 15)) + [x1 - 3]
    rail_top = ' L'.join(f'{x},{_deck_y(x) - 13:.1f}' for x in range(x0, x1 + 1, 10))
    rail_low = ' L'.join(f'{x},{_deck_y(x) - 6:.1f}' for x in range(x0, x1 + 1, 10))
    posts = ' '.join(f'M{x},{_deck_y(x):.1f} L{x},{_deck_y(x) - 13:.1f}' for x in xs)
    railing = f'M{rail_top} M{rail_low} {posts}'
    lamp_y = _deck_y(mid)
    lamp = f'M{mid:.1f},{lamp_y:.1f} L{mid:.1f},{lamp_y - 26:.1f}'
    return {'body': body, 'under': ' '.join(arches), 'rings': ' '.join(rings),
            'railing': railing + ' ' + lamp,
            'lantern': f'M{mid - 3:.1f},{lamp_y - 32:.1f} h6 v7 h-6 Z'}


def build():
    facades = {1: [], 2: [], 3: [], 4: []}
    windows = []
    x = 0.0
    for i, (kind, w, h, facade) in enumerate(FRONT):
        if i == LEFT_OF_BRIDGE:
            x = BRIDGE_X1 + BRIDGE_MARGIN
        if x + w > W + 60:
            break
        facades[facade].append(_gable(kind, x, w, h))
        windows += _windows(x, w, h)
        x += w + GAP
    if x < W:  # fill the far right
        i = 0
        while x < W:
            kind, w, h, facade = FRONT[i % len(FRONT)]
            facades[facade].append(_gable(kind, x, w, h))
            windows += _windows(x, w, h)
            x += w + GAP
            i += 1
    return {
        'width': W, 'height': H,
        'back': _back_row(),
        'facades': {k: ' '.join(v) for k, v in facades.items()},
        'windows': ' '.join(windows),
        'bridge': _bridge(),
    }


SCENE = build()
