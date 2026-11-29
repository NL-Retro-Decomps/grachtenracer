"""Claims: "I'm working on this function", so two people don't do the same work.

Claims are advisory. They don't block anyone's pull request or change scoring.
A claim lasts 7 days and can be extended; a person has at most 20 open claims.
A claim ends when it expires, when its owner (or an admin) releases it, or when
the function is matched.
"""
import sqlite3
from datetime import timedelta

from . import clock, db

CLAIM_DAYS = 7
MAX_OPEN = 20


class ClaimError(Exception):
    pass


def expire(conn) -> None:
    conn.execute("UPDATE claims SET released_at = expires_at, release_reason = 'expired'"
                 ' WHERE released_at IS NULL AND expires_at <= ?', (clock.iso(clock.now()),))


def open_for(conn, login) -> list:
    return conn.execute('SELECT c.*, f.size, f.name, f.status FROM claims c'
                        ' LEFT JOIN functions f ON f.address = c.address'
                        ' WHERE c.login = ? AND c.released_at IS NULL ORDER BY c.expires_at',
                        (login,)).fetchall()


def claim(conn, login, address) -> int:
    now = clock.now()
    with db.transaction(conn):
        expire(conn)
        f = conn.execute('SELECT status FROM functions WHERE address = ?', (address,)).fetchone()
        if f is None:
            raise ClaimError('This function is not in the inventory.')
        if f['status'] == 'matched':
            raise ClaimError('This function already matches, so there is nothing left to claim.')
        holder = conn.execute('SELECT login FROM claims WHERE address = ? AND released_at IS NULL',
                              (address,)).fetchone()
        if holder:
            if holder['login'].lower() == login.lower():
                raise ClaimError('You already claimed this function.')
            raise ClaimError(f'{holder["login"]} is already working on this function.')
        count = conn.execute('SELECT COUNT(*) FROM claims WHERE login = ? AND released_at IS NULL',
                             (login,)).fetchone()[0]
        if count >= MAX_OPEN:
            raise ClaimError(f'You already have {MAX_OPEN} open claims. Release or finish one first.')
        try:
            cur = conn.execute('INSERT INTO claims (address, login, created_at, expires_at) VALUES (?, ?, ?, ?)',
                               (address, login, clock.iso(now), clock.iso(now + timedelta(days=CLAIM_DAYS))))
        except sqlite3.IntegrityError:
            raise ClaimError('Someone claimed this function a moment ago.') from None
        return cur.lastrowid


def _owned(conn, claim_id, login, is_admin):
    c = conn.execute('SELECT * FROM claims WHERE id = ? AND released_at IS NULL', (claim_id,)).fetchone()
    if c is None:
        raise ClaimError('This claim has already ended.')
    if c['login'].lower() != login.lower() and not is_admin:
        raise ClaimError('This is not your claim.')
    return c


def release(conn, claim_id, login, is_admin=False) -> int:
    with db.transaction(conn):
        expire(conn)
        c = _owned(conn, claim_id, login, is_admin)
        reason = 'released' if c['login'].lower() == login.lower() else f'released by admin {login}'
        conn.execute('UPDATE claims SET released_at = ?, release_reason = ? WHERE id = ?',
                     (clock.iso(clock.now()), reason, claim_id))
        return c['address']


def extend(conn, claim_id, login) -> int:
    with db.transaction(conn):
        expire(conn)
        c = _owned(conn, claim_id, login, is_admin=False)
        conn.execute('UPDATE claims SET expires_at = ? WHERE id = ?',
                     (clock.iso(clock.now() + timedelta(days=CLAIM_DAYS)), claim_id))
        return c['address']
