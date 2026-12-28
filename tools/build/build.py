# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Build the recompiled GrachtenRacer.exe (+ PDB) from src/ with VC6 SP4 under Wine.

Usage: python3 -I tools/build/build.py
Output: build/GrachtenRacer.exe, build/GrachtenRacer.pdb, build/reccmp-build.yml

Compiles in parallel (BUILD_JOBS, default: the number of CPUs) and only what
changed: a .cpp is recompiled when it or a header it includes from src/ is
newer than its object, and the link is skipped when no object changed.
"""
import argparse, os, re, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import stl_patch

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'src'
BUILD = ROOT / 'build'
MSVC = ROOT / 'tools' / 'build' / 'msvc.sh'
TOOLCHAIN = Path(os.environ.get('MSVC6_ROOT', ROOT / 'toolchain' / 'vs6sp4'))

# The VC6 CD keeps these STL headers under 8.3 names that its setup program renames
# on install. A toolchain copied from the CD has only the short names.
STL_LONG_NAMES = {'ALGRITHM': 'algorithm', 'FCTIONAL': 'functional', 'STDXCEPT': 'stdexcept',
                  'STREAMBF': 'streambuf', 'STRSTREM': 'strstream', 'XCEPTION': 'exception'}

CFLAGS = ['/O2', '/Ob2', '/GX', '/GR', '/MT', '/W3', '/Zi', '/DWIN32', '/DNDEBUG', '/D_WINDOWS', '/D_MBCS']
# The engine (ME* classes, src/engine/) was a separate project built without _MBCS:
# its CString comparisons inline strcmp instead of calling _mbscmp.
ENGINE_CFLAGS = [f for f in CFLAGS if f != '/D_MBCS']
LIBS = ['nafxcw.lib', 'libcmt.lib', 'kernel32.lib', 'user32.lib', 'gdi32.lib', 'winmm.lib', 'advapi32.lib']


def winpath(p):
    # Wine maps drive Z: to the Unix root, so this is what `winepath -w` prints,
    # without starting a Wine process for every path.
    return 'Z:' + str(Path(p).resolve()).replace('/', '\\')


HDRSTOP_RE = re.compile(r'^\s*#\s*pragma\s+hdrstop', re.M)
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)


def local_includes(path, seen):
    """The headers under src/ that `path` includes, directly or through other headers."""
    for name in INCLUDE_RE.findall(path.read_text(errors='replace')):
        for base in (path.parent, SRC):
            header = (base / name).resolve()
            if header.is_file():
                if header not in seen:
                    seen.add(header)
                    local_includes(header, seen)
                break
    return seen


def compile_one(cpp):
    rel = cpp.relative_to(SRC)
    obj = BUILD / 'obj' / rel.with_suffix('.obj')
    obj.parent.mkdir(parents=True, exist_ok=True)
    newest = max([cpp.stat().st_mtime] + [h.stat().st_mtime for h in local_includes(cpp, set())])
    if obj.exists() and obj.stat().st_mtime > newest:
        return obj, None, False
    flags = ENGINE_CFLAGS if rel.parts[0] == 'engine' else CFLAGS
    # Each object gets its own program database: VC6 locks a shared vc60.pdb,
    # which would force one compile at a time.
    cmd = [str(MSVC), 'CL', '/c', *flags, '/I' + winpath(SRC), '/I' + winpath(BUILD / 'include'),
           '/Fd' + winpath(obj.with_suffix('.pdb')), '/Fo' + winpath(obj), winpath(cpp)]
    pch = []
    if HDRSTOP_RE.search(cpp.read_text(errors='replace')):
        # The part up to `#pragma hdrstop` goes through a precompiled header:
        # /Yc writes it (that object is not linked), /Yu compiles the rest with it.
        # The globals after it then lie in reverse order, as in the exe
        # (docs/COMPILER.md, "Precompiled headers decide the order of a file's globals").
        pch = [obj.with_suffix('.pch'), obj.with_suffix('.pchobj')]
        fp = '/Fp' + winpath(pch[0])
        make = [*cmd[:-2], '/Fo' + winpath(pch[1]), '/Yc', fp, cmd[-1]]
        r = subprocess.run(make, capture_output=True, text=True)
        if r.returncode:
            return None, f'{rel} (precompiled header):\n{r.stdout}{r.stderr}', True
        cmd = [*cmd[:-1], '/Yu', fp, cmd[-1]]
    r = subprocess.run(cmd, capture_output=True, text=True)
    for f in pch:
        f.unlink(missing_ok=True)
    out = '\n'.join(l for l in (r.stdout + r.stderr).splitlines() if l.strip() and l.strip() != cpp.name)
    if r.returncode:
        return None, f'{rel}:\n{out}', True
    return obj, (f'{rel}:\n{out}' if out else None), True


def stl_long_names():
    inc = BUILD / 'include'
    inc.mkdir(exist_ok=True)
    for short, long in STL_LONG_NAMES.items():
        src = TOOLCHAIN / 'VC98' / 'INCLUDE' / short
        if src.exists() and not (TOOLCHAIN / 'VC98' / 'INCLUDE' / long).exists():
            shutil.copyfile(src, inc / long)
    # The game's <xtree> differs from VC6 SP4's (tools/build/stl_patch.py).
    stl_patch.make_xtree(TOOLCHAIN / 'VC98' / 'INCLUDE' / 'XTREE', inc / 'xtree')


def main():
    argparse.ArgumentParser(description=__doc__).parse_args()
    BUILD.mkdir(exist_ok=True)
    # Objects embed the absolute path of vc60.pdb, so a cache made in another
    # location (host vs container) or with other flags is unusable: start clean.
    stamp = BUILD / 'obj' / '.stamp'
    want = '\n'.join([str(ROOT), os.environ.get('MSVC6_ROOT', ''), ' '.join(CFLAGS), ' '.join(ENGINE_CFLAGS),
                      'one pdb per object', f'xtree {stl_patch.VERSION}'])
    if not stamp.exists() or stamp.read_text() != want:
        shutil.rmtree(BUILD / 'obj', ignore_errors=True)
        (BUILD / 'obj').mkdir(parents=True)
        stamp.write_text(want)
    stl_long_names()
    sources = sorted(SRC.rglob('*.cpp'))
    jobs = int(os.environ.get('BUILD_JOBS', 0)) or os.cpu_count() or 1
    # The first compile runs alone: in a fresh Wine prefix (as in the container)
    # parallel Wine processes race to create the prefix and start wineserver.
    results = [compile_one(sources[0])]
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        results += list(pool.map(compile_one, sources[1:]))
    failed = [msg for obj, msg, _ in results if obj is None]
    for obj, msg, _ in results:
        if msg:
            print(msg)
    if failed:
        sys.exit(1)
    objs = [obj for obj, _, _ in results]
    exe = BUILD / 'GrachtenRacer.exe'
    # Link only when an object was compiled or the set of objects changed.
    linked = BUILD / 'obj' / '.linked'
    objlist = '\n'.join(str(o) for o in objs)
    if (exe.exists() and (BUILD / 'reccmp-build.yml').exists() and not any(c for _, _, c in results)
            and linked.exists() and linked.read_text() == objlist):
        print(f'up to date: {exe}')
        return
    linked.unlink(missing_ok=True)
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
    linked.write_text(objlist)
    # Relative paths, so the same file works on the host and in the container.
    (BUILD / 'reccmp-build.yml').write_text(
        'project: ..\ntargets:\n  GRACHTEN:\n    path: GrachtenRacer.exe\n    pdb: GrachtenRacer.pdb\n')
    print(f'built {exe}')


if __name__ == '__main__':
    main()
