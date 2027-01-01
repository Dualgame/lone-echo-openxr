#!/usr/bin/env python3
"""Checks that need no compiler: only text files and the pictures of the README in the repository, and a configuration that fits the sources."""
from __future__ import annotations

import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TEXT = {'.cpp', '.h', '.inl', '.hlsl', '.S', '.py', '.sh', '.md', '.json', '.yml', '.sha256', '.txt', '.xml', '.patch'}
NAMES = {'LICENSE', '.gitignore', '.gitattributes'}
PRIVATE = re.compile(r'[A-Za-z]:[\\/]+Users[\\/]+\w|/home/\w+/|/Users/\w+/|/mnt/[a-z]/|\b192\.168\.\d+\.\d+\b|BEGIN [A-Z ]*PRIVATE KEY|\bgh[pousr]_\w{20,}')
STAND_IN = 'src/engine/libs/os/csysmodule_android.cpp'           # answers for pnsovr.dll, which a headset cannot load


def problems() -> list[str]:
    out = []
    files = subprocess.run(['git', 'ls-files', '-z'], cwd=ROOT, capture_output=True, text=True, check=True).stdout.split('\0')[:-1]
    for name in files:
        data = (ROOT / name).read_bytes()
        if re.fullmatch(r'docs/[\w-]+\.jpg', name):
            if data[:3] != b'\xff\xd8\xff' or len(data) > 400_000 or re.search(rb'Exif\0|http://ns\.adobe|Photoshop', data):
                out.append(f'{name}: not a small JPEG without metadata')
            continue
        if Path(name).suffix not in TEXT and Path(name).name not in NAMES:
            out.append(f'{name}: this kind of file does not belong here')
        if b'\0' in data:
            out.append(f'{name}: binary data')
        if b'\r' in data:
            out.append(f'{name}: line ends have to be LF')
        for m in PRIVATE.finditer(data.decode('utf-8', 'replace')):
            out.append(f'{name}: private text: {m[0]}')
    known = set(files)
    third = json.loads((ROOT / 'config/third_party.json').read_text())
    written = {f['out'] for f in third['files']}
    out += [f'{x}: third-party file in the repository' for x in sorted(written & known)]
    patches = {f['patch'] for f in third['files'] if 'patch' in f}
    out += [f'{x}: patch without an entry, or entry without a patch' for x in sorted(patches ^ {f for f in known if f.startswith('patches/') and f.endswith('.json')})]
    units = set(json.loads((ROOT / 'config/compile.json').read_text())['units'])
    out += [f'{x}: in compile.json, but not there' for x in sorted(units - known - written)]
    out += [f'{x}: a file for Android in the PC program' for x in sorted(units) if x.endswith('_android.cpp') or x == STAND_IN or x.startswith('port/android/')]
    included = {m.rsplit('/', 1)[-1] for f in units & known for m in re.findall(r'#include "([^"]+\.cpp)"', (ROOT / f).read_text())}
    out += [f'{x}: neither in compile.json nor included, and not for Android' for x in sorted(f for f in known if f.startswith('src/') and f.endswith('.cpp')) if x not in units and Path(x).name not in included and not x.endswith('_android.cpp')]
    return out


if __name__ == '__main__':
    found = problems()
    print('\n'.join(found[:50]) or 'all checks passed')
    sys.exit(1 if found else 0)
