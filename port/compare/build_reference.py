#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
"""Build the original's side of the comparison (see README.md in this folder).

Usage: python3 -I port/compare/build_reference.py
Output: build/compare/GrachtenRacer.exe

Run tools/build/build.py first: this links its objects again, with racelog.cpp and
reference.cpp added and small changes in copies of two files. src/ and
build/GrachtenRacer.exe stay as they are. The program contains the resources of your
own orig/GrachtenRacer.exe: never commit or share it.
"""
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools' / 'build'))
import add_resources  # noqa: E402
import build  # noqa: E402

OUT = ROOT / 'build' / 'compare'
APP = [
    # What a race log has in the place of the first screen and of a frame.
    ('    OpenScreen(g_nextScreen);\n', '    ReferenceBegin();\n'),
    ('m_module->Update();\n            if (choice)', 'ReferenceUpdate(m_module);\n            if (choice)'),
    ('if (m_module && m_active) {', 'if (m_module) {'),  # also without the focus
    ('if (!IsCDPresent()) {', 'if (false) {'),
    # The settings of the port; no sound, as the game waits for sounds to end.
    ('    ChooseFirstProfile();\n\n', '    m_config.SetDefaults();\n    m_config.SetTextureDetail(2);\n'
                                      '    m_config.m_audio.m_driver = 0;\n    ChooseFirstProfile();\n\n'),
    ('#include <stdlib.h>\n', '#include <stdlib.h>\nvoid ReferenceBegin();\nint ReferenceUpdate(CModule* p_module);\n'),
]

CHANGES = {
    'game/grachtenapp.cpp': APP,
    'engine/meparticlesystem.cpp': [
        ('#include "engine/memath.h"\n', '#include "engine/memath.h"\nfloat RaceLogSpray(float p_max);\n#define MERandomFloat RaceLogSpray\n')],
}


def run(command):
    result = subprocess.run(command, capture_output=True, text=True)
    lines = [line for line in result.stdout.splitlines() + result.stderr.splitlines()
             if 'error' in line or 'fatal' in line]
    if lines or result.returncode:
        print('\n'.join(lines) or result.stdout)
    return result.returncode == 0


def main():
    OUT.mkdir(exist_ok=True)
    copies = []
    for name, changes in CHANGES.items():
        text = (build.SRC / name).read_text()
        for old, new in changes:
            if text.count(old) != 1:
                sys.exit(f'src/{name} changed, this is not in it once: {old.strip()}')
            text = text.replace(old, new)
        copies.append(OUT / Path(name).name)
        copies[-1].write_text(text)

    objects = []
    for source in (*copies, HERE / 'racelog.cpp', HERE / 'reference.cpp'):
        target = OUT / source.with_suffix('.obj').name
        if not run([str(build.MSVC), 'CL', '/c', *build.CFLAGS, *('/I' + build.winpath(p) for p in
                    (build.SRC / 'game', build.SRC / 'engine', build.SRC, build.BUILD / 'include')),
                    '/Fd' + build.winpath(target.with_suffix('.pdb')), '/Fo' + build.winpath(target),
                    build.winpath(source)]):
            sys.exit(1)
        objects.append(target)
    for source in sorted(build.SRC.rglob('*.cpp')):
        name = source.relative_to(build.SRC).with_suffix('.obj')
        if str(name.with_suffix('.cpp')) not in CHANGES:
            objects.append(build.BUILD / 'obj' / name)
    exe = OUT / 'linked.exe'
    exe.unlink(missing_ok=True)
    run([str(build.MSVC), 'LINK', '/SUBSYSTEM:WINDOWS', '/INCREMENTAL:NO', '/FORCE:UNRESOLVED',
         '/OUT:' + build.winpath(exe), *(build.winpath(o) for o in objects), *build.LIBS])
    if not exe.exists():
        sys.exit(1)
    add_resources.BUILT = exe
    sys.argv = ['add_resources.py', str(OUT / 'GrachtenRacer.exe')]
    add_resources.main()


if __name__ == '__main__':
    main()
