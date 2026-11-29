import os
import sqlite3
from pathlib import Path

import pytest

from grachtenweb import db, ingest

from .conftest import fn, payload, sha


def count(settings):
    c = db.connect(settings.db_path)
    try:
        return c.execute('SELECT COUNT(*) FROM ingests').fetchone()[0]
    finally:
        c.close()


def store(settings, n):
    c = db.connect(settings.db_path)
    try:
        ingest.store(c, payload([fn(0x401000, 10)], commit=sha(n)))
    finally:
        c.close()


def test_snapshot_and_restore_once(settings):
    db.init(settings)
    store(settings, 1)
    db.snapshot(settings)
    store(settings, 2)
    assert count(settings) == 2

    # No marker: the snapshot is only a backup, the live database stays.
    db.init(settings)
    assert count(settings) == 2

    # The restore script writes a marker: the snapshot replaces the database, once.
    (settings.backup_dir / db.RESTORE_MARKER).write_text('1795899500\n')
    db.init(settings)
    assert count(settings) == 1
    store(settings, 3)
    db.init(settings)
    assert count(settings) == 2

    # A newer restore applies again.
    (settings.backup_dir / db.RESTORE_MARKER).write_text('1795999999\n')
    db.init(settings)
    assert count(settings) == 1


def test_restore_into_an_empty_site(settings, tmp_path):
    db.init(settings)
    store(settings, 1)
    db.snapshot(settings)
    settings.db_path.unlink()
    (settings.backup_dir / db.RESTORE_MARKER).write_text('1\n')
    db.init(settings)
    assert count(settings) == 1


def test_snapshot_is_one_self_contained_file(settings):
    db.init(settings)
    store(settings, 1)
    snap = db.snapshot(settings)
    c = sqlite3.connect(snap)
    try:
        assert c.execute('PRAGMA journal_mode').fetchone()[0] == 'delete'
    finally:
        c.close()


def test_restore_from_a_wal_snapshot_in_a_read_only_directory(settings):
    # Backups made before the snapshot left WAL mode hold a WAL-mode copy, and in
    # production the backup directory belongs to root.
    db.init(settings)
    store(settings, 1)
    snap = db.snapshot(settings)
    c = sqlite3.connect(snap)
    c.execute('PRAGMA journal_mode = WAL')
    c.close()
    for suffix in ('-wal', '-shm'):
        Path(f'{snap}{suffix}').unlink(missing_ok=True)
    store(settings, 2)
    (settings.backup_dir / db.RESTORE_MARKER).write_text('1\n')
    settings.backup_dir.chmod(0o555)
    try:
        if os.access(settings.backup_dir, os.W_OK):
            pytest.skip('running as root: a read-only directory is still writable')
        db.init(settings)
    finally:
        settings.backup_dir.chmod(0o755)
    assert count(settings) == 1
