"""Download the open-source dependencies and apply the changes the game's build had.

config/third_party.json names every file: where it comes from, its patch in patches/ (if any) and the
SHA-256 of the result. A patch is a list: [offset, length] copies from the upstream file, "text" is new.
"""
from __future__ import annotations

import hashlib
import json
import os
import subprocess
import tarfile
import zipfile
from pathlib import Path

SYSTEM = Path(os.environ.get('SYSTEMROOT', r'C:\Windows'), 'System32')
CURL, TAR = (str(SYSTEM / 'curl'), str(SYSTEM / 'tar')) if os.name == 'nt' else ('curl', 'bsdtar')      # one archive is .rar, which GNU tar cannot read


def lf(data: bytes) -> bytes:
    data = data.replace(b'\r\n', b'\n')
    return data if data.endswith(b'\n') else data + b'\n'


def patched(base: bytes, patch: bytes) -> bytes:
    return b''.join(x.encode('latin-1') if isinstance(x, str) else base[x[0]:x[0] + x[1]] for x in json.loads(patch))


def download(url: str, cache: Path) -> Path:
    path = cache / (hashlib.sha256(url.encode()).hexdigest()[:12] + '-' + url.rsplit('/', 1)[1])
    if not path.exists():
        print('  download', url, flush=True)
        cache.mkdir(parents=True, exist_ok=True)
        part = path.with_name(path.name + '.part')
        # curl comes with Windows and uses its certificates; Python finds none of them on a new installation
        subprocess.run([CURL, '-fsSL', '--retry', '3', '-A', 'Mozilla/5.0', '-o', str(part), url], check=True)
        part.replace(path)
    return path


def reader(path: Path, folder: str):
    """-> function: member name -> contents"""
    prefix = folder + '/' if folder else ''
    if path.name.endswith('.zip'):
        z = zipfile.ZipFile(path)
        return lambda name: z.read(prefix + name)
    if path.name.endswith('.tar.gz'):
        t = tarfile.open(path)
        return lambda name: t.extractfile(prefix + name).read()
    return lambda name: path.read_bytes()


def fetch(root: Path, cache: Path) -> None:
    spec = json.loads((root / 'config/third_party.json').read_text())
    todo = []
    for f in spec['files']:
        out = root / f['out']
        if not out.exists() or hashlib.sha256(out.read_bytes()).hexdigest() != f['sha256']:
            todo.append(f)
    readers = {}
    for f in todo:
        source = spec['sources'][f['source']]
        if f['source'] not in readers:
            readers[f['source']] = reader(download(source['url'], cache), source['folder'])
        data = readers[f['source']](f['member'])
        if not f.get('binary'):
            data = lf(data)
        if 'patch' in f:
            data = patched(data, (root / f['patch']).read_bytes())
        if hashlib.sha256(data).hexdigest() != f['sha256']:
            raise SystemExit(f"{f['out']}: the result has another SHA-256. Delete {cache} and try again.")
        out = root / f['out']
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(data)
    print(f"third-party sources: {len(spec['files'])} files, {len(todo)} written")


def table_inputs(root: Path, cache: Path) -> tuple[Path, Path]:
    """-> (hygdata_v3.csv, poly_coeffs.h), the public data behind two of the number tables"""
    sources = json.loads((root / 'config/third_party.json').read_text())['sources']
    stars, sky = download(sources['hyg']['url'], cache), cache / 'poly_coeffs.h'
    if not sky.exists():
        archive = download(sources['habel']['url'], cache)
        names = subprocess.run([TAR, '-tf', archive.name], cwd=cache, capture_output=True, text=True, check=True).stdout.splitlines()
        member = next(n for n in names if n.replace('\\', '/').endswith('poly_coeffs.h'))
        sky.write_bytes(subprocess.run([TAR, '-xOf', archive.name, member], cwd=cache, capture_output=True, check=True).stdout)
    return stars, sky
