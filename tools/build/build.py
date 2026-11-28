"""Build the recompiled GrachtenRacer.exe (+ PDB) from src/ with VC6 SP4 under Wine.

Usage: python3 -I tools/build/build.py
Output: build/GrachtenRacer.exe, build/GrachtenRacer.pdb, build/reccmp-build.yml
"""
import argparse, os, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'src'
BUILD = ROOT / 'build'
MSVC = ROOT / 'tools' / 'build' / 'msvc.sh'

CFLAGS = ['/O2', '/GX', '/GR', '/MT', '/W3', '/Zi', '/DWIN32', '/DNDEBUG', '/D_WINDOWS', '/D_MBCS']
LIBS = ['nafxcw.lib', 'libcmt.lib', 'kernel32.lib', 'user32.lib', 'gdi32.lib', 'winmm.lib', 'advapi32.lib']


def winpath(p):
    return subprocess.check_output(['winepath', '-w', str(p)], text=True, stderr=subprocess.DEVNULL).strip()


def compile_one(cpp):
    rel = cpp.relative_to(SRC)
    obj = BUILD / 'obj' / rel.with_suffix('.obj')
    obj.parent.mkdir(parents=True, exist_ok=True)
    if obj.exists() and obj.stat().st_mtime > max(cpp.stat().st_mtime, newest_header):
        return obj, None
    cmd = [str(MSVC), 'CL', '/c', *CFLAGS, '/I' + winpath(SRC),
           '/Fd' + winpath(BUILD / 'obj' / 'vc60.pdb'), '/Fo' + winpath(obj), winpath(cpp)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    out = '\n'.join(l for l in (r.stdout + r.stderr).splitlines() if l.strip() and l.strip() != cpp.name)
    if r.returncode:
        return None, f'{rel}:\n{out}'
    return obj, (f'{rel}:\n{out}' if out else None)


def main():
    global newest_header
    argparse.ArgumentParser(description=__doc__).parse_args()
    BUILD.mkdir(exist_ok=True)
    sources = sorted(SRC.rglob('*.cpp'))
    newest_header = max((h.stat().st_mtime for h in SRC.rglob('*.h')), default=0)
    # All objects share build/obj/vc60.pdb and VC6 locks it, so compile one file at a time.
    results = [compile_one(cpp) for cpp in sources]
    failed = [msg for obj, msg in results if obj is None]
    for obj, msg in results:
        if msg:
            print(msg)
    if failed:
        sys.exit(1)
    objs = [obj for obj, _ in results]
    exe = BUILD / 'GrachtenRacer.exe'
    cmd = [str(MSVC), 'LINK', '/SUBSYSTEM:WINDOWS', '/DEBUG', '/DEBUGTYPE:CV', '/INCREMENTAL:NO',
           '/FORCE:UNRESOLVED', '/PDB:' + winpath(BUILD / 'GrachtenRacer.pdb'),
           '/OUT:' + winpath(exe), *[winpath(o) for o in objs], *LIBS]
    r = subprocess.run(cmd, capture_output=True, text=True)
    lines = (r.stdout + r.stderr).splitlines()
    unresolved = [l for l in lines if 'LNK2001' in l or 'LNK2019' in l]
    other = [l for l in lines if l.strip() and l not in unresolved and 'LNK4088' not in l]
    print('\n'.join(other))
    print(f'link: {len(unresolved)} unresolved externals (allowed with /FORCE:UNRESOLVED)')
    if not exe.exists():
        sys.exit(1)
    (BUILD / 'reccmp-build.yml').write_text(
        f'project: {ROOT}\ntargets:\n  GRACHTEN:\n    path: {exe}\n    pdb: {BUILD / "GrachtenRacer.pdb"}\n')
    print(f'built {exe}')


newest_header = 0
if __name__ == '__main__':
    main()
