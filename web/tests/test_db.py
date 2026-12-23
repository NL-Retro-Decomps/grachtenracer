from concurrent.futures import ThreadPoolExecutor

from grachtenweb import db


def test_a_connection_can_move_to_another_thread(settings):
    """The server opens, uses and closes a request's connection in whichever worker threads are free."""
    db.init(settings)
    conn = db.connect(settings.db_path)
    with ThreadPoolExecutor(1) as other:
        assert other.submit(lambda: conn.execute('SELECT 1').fetchone()[0]).result() == 1
        other.submit(conn.close).result()
