"""Scoring rules.

- A function is worth its size in bytes. Functions under 8 bytes are worth 4
  points, so thunks and one-line getters don't count for nothing but can't be
  farmed either.
- The first PR that takes a function to 100% (matched) gets its full value.
- The first PR that makes it `effective` (same behaviour, different register
  allocation or order) gets half. The PR that later finishes it to 100% gets
  the other half.
- Points go to the PR author and co-authors, split equally. Bots get nothing.
- Points are never taken back when a function gets worse again.
"""

TINY_SIZE = 8
TINY_POINTS = 4

STATUSES = ('matched', 'effective', 'partial', 'stub', 'todo')
RANK = {'todo': 0, 'stub': 0, 'partial': 0, 'effective': 1, 'matched': 2}


def value(size: int) -> int:
    return TINY_POINTS if size < TINY_SIZE else size


def higher(a: str, b: str) -> str:
    """The higher of two statuses for best_status."""
    return a if RANK[a] >= RANK[b] else b


def awards_for(size: int, best_status: str, new_status: str) -> list:
    """Points earned when a function goes to new_status, given the best status it had before.

    Returns a list of (kind, points) for the people credited with the change.
    """
    before, after = RANK[best_status], RANK[new_status]
    if after <= before:
        return []
    v = value(size)
    if after == RANK['matched']:
        return [('matched', v / 2 if before == RANK['effective'] else v)]
    return [('effective', v / 2)]
