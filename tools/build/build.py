"""Build the recompiled GrachtenRacer.exe (+ PDB) from src/ with VC6 SP4 under Wine.

Usage: python3 -I tools/build/build.py
Output: build/GrachtenRacer.exe, build/GrachtenRacer.pdb, build/reccmp-build.yml
"""
import argparse, os, shutil, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'src'
BUILD = ROOT / 'build'
MSVC = ROOT / 'tools' / 'build' / 'msvc.sh'
TOOLCHAIN = Path(os.environ.get('MSVC6_ROOT', ROOT / 'toolchain' / 'vs6sp4'))

# The VC6 CD keeps these STL headers under 8.3 names that its setup program renames
# on install. A toolchain copied from the CD has only the short names.
STL_LONG_NAMES = {'ALGRITHM': 'algorithm', 'FCTIONAL': 'functional', 'STDXCEPT': 'stdexcept',
                  'STREAMBF': 'streambuf', 'STRSTREM': 'strstream', 'XCEPTION': 'exception'}

CFLAGS = ['/O2', '/GX', '/GR', '/MT', '/W3', '/Zi', '/DWIN32', '/DNDEBUG', '/D_WINDOWS', '/D_MBCS']
# The engine (ME* classes, src/engine/) was a separate project built without _MBCS:
# its CString comparisons inline strcmp instead of calling _mbscmp.
ENGINE_CFLAGS = [f for f in CFLAGS if f != '/D_MBCS']
LIBS = ['nafxcw.lib', 'libcmt.lib', 'kernel32.lib', 'user32.lib', 'gdi32.lib', 'winmm.lib', 'advapi32.lib']


def winpath(p):
    return subprocess.check_output(['winepath', '-w', str(p)], text=True, stderr=subprocess.DEVNULL).strip()


def compile_one(cpp):
    rel = cpp.relative_to(SRC)
    obj = BUILD / 'obj' / rel.with_suffix('.obj')
    obj.parent.mkdir(parents=True, exist_ok=True)
    if obj.exists() and obj.stat().st_mtime > max(cpp.stat().st_mtime, newest_header):
        return obj, None
    flags = ENGINE_CFLAGS if rel.parts[0] == 'engine' else CFLAGS
    cmd = [str(MSVC), 'CL', '/c', *flags, '/I' + winpath(SRC), '/I' + winpath(BUILD / 'include'),
           '/Fd' + winpath(BUILD / 'obj' / 'vc60.pdb'), '/Fo' + winpath(obj), winpath(cpp)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    out = '\n'.join(l for l in (r.stdout + r.stderr).splitlines() if l.strip() and l.strip() != cpp.name)
    if r.returncode:
        return None, f'{rel}:\n{out}'
    return obj, (f'{rel}:\n{out}' if out else None)


def stl_long_names():
    inc = BUILD / 'include'
    inc.mkdir(exist_ok=True)
    for short, long in STL_LONG_NAMES.items():
        src = TOOLCHAIN / 'VC98' / 'INCLUDE' / short
        if src.exists() and not (TOOLCHAIN / 'VC98' / 'INCLUDE' / long).exists():
            shutil.copyfile(src, inc / long)


def main():
    global newest_header
    argparse.ArgumentParser(description=__doc__).parse_args()
    BUILD.mkdir(exist_ok=True)
    # Objects embed the absolute path of vc60.pdb, so a cache made in another
    # location (host vs container) or with other flags is unusable: start clean.
    stamp = BUILD / 'obj' / '.stamp'
    want = '\n'.join([str(ROOT), os.environ.get('MSVC6_ROOT', ''), ' '.join(CFLAGS), ' '.join(ENGINE_CFLAGS)])
    if not stamp.exists() or stamp.read_text() != want:
        shutil.rmtree(BUILD / 'obj', ignore_errors=True)
        (BUILD / 'obj').mkdir(parents=True)
        stamp.write_text(want)
    stl_long_names()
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
    # Relative paths, so the same file works on the host and in the container.
    (BUILD / 'reccmp-build.yml').write_text(
        'project: ..\ntargets:\n  GRACHTEN:\n    path: GrachtenRacer.exe\n    pdb: GrachtenRacer.pdb\n')
    print(f'built {exe}')


newest_header = 0
if __name__ == '__main__':
    main()
