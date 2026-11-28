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
