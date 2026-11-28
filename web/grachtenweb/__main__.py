"""python -m grachtenweb serve | snapshot"""
import argparse
import logging

from . import config, db


def main() -> None:
    ap = argparse.ArgumentParser(prog='grachtenweb')
    sub = ap.add_subparsers(dest='command', required=True)
    serve = sub.add_parser('serve', help='run the website')
    serve.add_argument('--host', default='0.0.0.0')
    serve.add_argument('--port', type=int, default=8000)
    sub.add_parser('snapshot', help='write a consistent copy of the database for the backup job')
    args = ap.parse_args()
    logging.basicConfig(level=logging.INFO, format='%(levelname)s %(name)s: %(message)s')

    if args.command == 'serve':
        import uvicorn
        from .app import create_app
        uvicorn.run(create_app(), host=args.host, port=args.port, proxy_headers=True,
                    forwarded_allow_ips='*', access_log=False)
    else:
        print(db.snapshot(config.from_env()))


if __name__ == '__main__':
    main()
