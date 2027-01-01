#!/usr/bin/env python3
"""Make the files the port needs out of your own copy of Lone Echo. The copy is only read.

    python tools/convert.py --game DIR check                 is DIR the final release, and whole?
    python tools/convert.py --game DIR shaders [--out DIR]   shaders.leqspv, for the Vulkan renderer (PC and Quest)
    python tools/convert.py --game DIR quest [--out DIR]     the packages in the format of the Quest build, about 20 GB

Needs Visual Studio 2022 (Build Tools are enough) with C++ and CMake. Output goes to build/data/.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import third_party  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / 'build'


def check(game: Path) -> None:
    want = json.loads((ROOT / 'config/game.json').read_text())
    wrong = []
    for name, digest in want['files'].items():
        path = game / name
        if not path.exists():
            wrong.append(f'missing: {name}')
        elif hashlib.sha256(path.read_bytes()).hexdigest() != digest:
            wrong.append(f'another version: {name}')
    data = [p.stat().st_size for p in (game / want['data']['folder']).rglob('*') if p.is_file()]
    if len(data) != want['data']['files'] or sum(data) != want['data']['bytes']:
        wrong.append(f"{want['data']['folder']}: {len(data)} files with {sum(data):,} bytes, not {want['data']['files']} with {want['data']['bytes']:,}")
    if wrong:
        raise SystemExit('\n'.join(['  ' + w for w in wrong] + [f'{game} is not a complete copy of the final release of Lone Echo.',
                                                               'Install or repair your own copy in the Meta Horizon Link app. This project contains no game files.']))
    print(f'{game}: the final release, {len(data)} data files')


def cmake() -> str:
    """cmake.exe of Visual Studio, or the one on the PATH"""
    where = Path(os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)'), 'Microsoft Visual Studio/Installer/vswhere.exe')
    if where.exists():
        r = subprocess.run([str(where), '-latest', '-products', '*', '-find', r'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'], capture_output=True, text=True)
        if r.stdout.strip():
            return r.stdout.splitlines()[0]
    return 'cmake'


def tool(name: str) -> str:
    third_party.fetch(ROOT, BUILD / 'downloads')
    out, exe = BUILD / 'convert', cmake()
    subprocess.run([exe, '-S', str(ROOT / 'tools/convert'), '-B', str(out), '-A', 'x64'], check=True, stdout=subprocess.DEVNULL)
    subprocess.run([exe, '--build', str(out), '--config', 'Release', '--target', name, '--parallel'], check=True)
    return str(out / 'Release' / (name + '.exe'))


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--game', type=Path, help='folder of the installed game: the one with _data and bin')
    p.add_argument('--out', type=Path, default=BUILD / 'data')
    p.add_argument('step', choices=['check', 'shaders', 'quest', 'tools'])
    a = p.parse_args()
    if a.step == 'tools':                                       # only build the converters
        print(tool('shaders'), tool('questpack'), sep='\n')
        return 0
    if not a.game:
        p.error('--game is missing')
    check(a.game)
    if a.step == 'check':
        return 0
    a.out.mkdir(parents=True, exist_ok=True)
    return subprocess.run([tool('shaders' if a.step == 'shaders' else 'questpack'), str(a.game.resolve()), str(a.out.resolve())]).returncode


if __name__ == '__main__':
    sys.exit(main())
