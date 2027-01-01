#!/usr/bin/env python3
"""Build the PC program of the port, build/bin/win7/lone_echo_openxr.exe.

    python tools/build.py            everything: check, fetch, compile, link
    python tools/build.py check      are compiler, SDKs and libraries there?
    python tools/build.py fetch      download and patch the open-source dependencies
    python tools/build.py compile    compile what changed
    python tools/build.py link       link, fill in the name hashes

Runs on 64-bit Windows with Python 3.10 or later, standard library only. Where the compiler and the
SDKs are expected: README.md. Output goes to build/.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import finish  # noqa: E402
import implib  # noqa: E402
import tables  # noqa: E402
import third_party  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / 'build'


# ---------------------------------------------------------------- what the builder supplies

def places(sdk: Path) -> dict:
    return dict(msvc=sdk / 'msvc-14.0.24215', msvc_u1=sdk / 'msvc-14.0.23506', winsdk=sdk / 'winsdk-10.0.14393', winsdk81=sdk / 'winsdk-8.1',
                ucrt10240=sdk / 'ucrt-10.0.10240', wwise=sdk / 'wwise-2015.1.5', lib=sdk / 'lib')


def check(sdk: Path) -> None:
    """Compare the supplied files with config/inputs.sha256."""
    lines = (ROOT / 'config/inputs.sha256').read_text().splitlines()
    missing, other = [], []
    for line in lines:
        digest, name = line.split(' *', 1)
        path = sdk / name
        if not path.exists():
            missing.append(name)
        elif hashlib.sha256(path.read_bytes()).hexdigest() != digest:
            other.append(name)
    for title, names in (('missing', missing), ('another version', other)):
        for name in names[:20]:
            print(f'  {title}: {name}')
        if len(names) > 20:
            print(f'  ... and {len(names) - 20} more')
    if missing or other:
        raise SystemExit(f'{sdk}: {len(missing)} files missing, {len(other)} files of another version. See README.md, "What you need".')
    if subprocess.run([str(sdk / 'msvc-14.0.24215/bin/amd64/cl.exe')], capture_output=True).returncode == 0xC0000135:
        raise SystemExit('cl.exe does not start: install the Visual C++ 2015-2022 Redistributable (x64), https://aka.ms/vs/17/release/vc_redist.x64.exe')
    print(f'compiler, SDKs and libraries: {len(lines)} files, all as expected')


# ---------------------------------------------------------------- compile

def environment(tools: Path, include=(), lib=()) -> dict:
    env = {k: v for k, v in os.environ.items() if k.upper() not in ('CL', '_CL_', 'LINK', '_LINK_', 'LIBPATH', 'INCLUDE', 'LIB')}
    env.update(PATH=os.pathsep.join([str(tools / 'bin/amd64'), os.path.join(os.environ.get('SYSTEMROOT', r'C:\Windows'), 'System32')]),
               INCLUDE=os.pathsep.join(map(str, include)), LIB=os.pathsep.join(map(str, lib)), VSLANG='1033')
    return env


def response(path: Path, lines) -> str:
    path.write_text('\n'.join(f'"{x}"' if ' ' in x else x for x in lines) + '\n')
    return '@' + str(path)


TEST_SOCKET = False                                      # --test-socket


def jobs_of(where: dict) -> list:
    """One job per object file: dict(source, object, flags, env, first, pch)"""
    spec, out = json.loads((ROOT / 'config/compile.json').read_text()), []
    root = ROOT.as_posix()

    def expand(flag, source=''):
        for key, value in dict(root=root, tables=(BUILD / 'tables').as_posix(), wwise=where['wwise'].as_posix(), dir=f'{root}/{os.path.dirname(source)}').items():
            flag = flag.replace('{%s}' % key, value)
        return flag
    sdk = where['winsdk'] / 'Include'
    env = environment(where['msvc'], [where['msvc'] / 'include', *(sdk / d for d in ('ucrt', 'shared', 'um', 'winrt'))])
    old = [where['ucrt10240'] / 'ucrt', *(where['winsdk81'] / 'Include' / d for d in ('um', 'shared', 'winrt'))]
    replaced = {source for lib in spec['libraries'] if lib.get('replaces_units') for source, _ in lib['files']}
    for source, number in spec['units'].items():
        if source not in replaced:
            stem = Path(source).with_suffix('')
            out.append(dict(source=source, object=BUILD / 'obj' / stem.parent / (stem.name + '.obj'), env=env,
                            flags=[*(expand(f, source) for f in spec['flag_sets'][number]), *(['/DLEQ_TEST_SOCKET'] if TEST_SOCKET and source == 'port/src/leq_test.cpp' else [])]))
    for lib in spec['libraries']:
        env2 = environment(where[lib['compiler']], [where[lib['compiler']] / 'include', *old])
        folder = BUILD / 'lib' / lib['library']
        for source, name in lib['files']:
            o = BUILD / 'obj' / Path(source).with_suffix('.obj') if lib.get('replaces_units') else folder / name
            flags = [*map(expand, lib['flags']), '/Z7']
            pch, first = lib['pch'], False
            if pch:                                             # one file makes the precompiled header, so it is compiled first
                first = source == pch['made_by']
                flags += [('/Yc' if first else '/Yu') + pch['header'], f"/Fp{folder / 'x.pch'}"]
            out.append(dict(source=source, object=o, env=env2, flags=flags, first=first, pch=pch['made_by'] if pch and not first else None))
    return out


def compile_all(where: dict, workers: int) -> None:
    jobs, seen, t0 = jobs_of(where), {}, time.time()
    root = str(ROOT).lower() + '\\'

    def digest(job, files):
        h = hashlib.sha256('\n'.join(job['flags']).encode())
        if job.get('pch'):                                      # its headers count for every file that uses it
            h.update(job['pch'].encode())
            files = [*files, *json.loads(maker[job['pch']]['object'].with_suffix('.json').read_text())['files']]
        for f in files:
            if f not in seen:
                p = ROOT / f
                seen[f] = hashlib.sha256(p.read_bytes()).hexdigest() if p.exists() else ''
            h.update(f'{f} {seen[f]}\n'.encode())
        return h.hexdigest()

    maker = {job['source']: job for job in jobs if job.get('first')}

    def fresh(job):
        note = job['object'].with_suffix('.json')
        if not (note.exists() and job['object'].exists()) or job.get('pch') and not fresh(maker[job['pch']]):
            return False
        d = json.loads(note.read_text())
        return d['digest'] == digest(job, d['files'])

    def one(job):
        o, t = job['object'], time.time()
        o.parent.mkdir(parents=True, exist_ok=True)
        for old in (o, o.with_suffix('.json'), *([o.parent / 'x.pch'] if job.get('first') else [])):       # cl /Yc keeps a header that is there
            old.unlink(missing_ok=True)
        flags = ['/c', '/nologo', '/showIncludes', *job['flags']]
        if '/Zi' in job['flags']:
            flags.append(f"/Fd{o.with_suffix('.pdb')}")
        # forward slashes: cl makes the names of lambdas from the last parts of this path as it is written
        flags += [f'/Fo{o}', f"{ROOT.as_posix()}/{job['source']}"]
        cl = Path(job['env']['PATH'].split(os.pathsep)[0]) / 'cl.exe'
        r = subprocess.run([str(cl), response(o.with_suffix('.rsp'), flags)], cwd=o.parent, env=dict(job['env'], TMP=str(o.parent), TEMP=str(o.parent)),
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        text = r.stdout.decode('mbcs', 'replace')
        o.with_suffix('.pdb').unlink(missing_ok=True)
        if r.returncode:
            return job, time.time() - t, [x for x in text.splitlines() if re.search(r'error [A-Z]+\d', x)][:5] or [f'cl.exe ended with {r.returncode:#x}', text[-300:]]
        used = {os.path.normpath(x.strip()) for x in re.findall(r'(?m)^Note: including file:(.*)$', text)}
        files = sorted({x.lower()[len(root):] for x in used if x.lower().startswith(root)} | {job['source'].replace('/', '\\').lower()})
        o.with_suffix('.json').write_text(json.dumps(dict(digest=digest(job, files), files=files)))
        return job, time.time() - t, []

    todo = [j for j in jobs if not fresh(j)]
    print(f'compile: {len(jobs)} files, {len(todo)} to do, {workers} at a time', flush=True)
    bad = []
    with concurrent.futures.ThreadPoolExecutor(workers) as pool:
        for group in ([j for j in todo if j.get('first')], sorted((j for j in todo if not j.get('first')), key=lambda j: -(ROOT / j['source']).stat().st_size)):
            for n, f in enumerate(concurrent.futures.as_completed([pool.submit(one, j) for j in group]), 1):
                job, seconds, errors = f.result()
                if errors:
                    bad.append(job['source'])
                    print(f"  {job['source']}\n    " + '\n    '.join(errors), flush=True)
                elif n % 100 == 0:
                    print(f'  {n} of {len(group)}, {time.time() - t0:.0f} s', flush=True)
    if bad:
        raise SystemExit(f'{len(bad)} files do not compile')
    print(f'compile: done in {time.time() - t0:.0f} s')


# ---------------------------------------------------------------- link

def link(where: dict) -> Path:
    """An ordinary link: all objects, then the libraries. What nobody uses is left out by link.exe."""
    t0, spec, config = time.time(), json.loads((ROOT / 'config/compile.json').read_text()), json.loads((ROOT / 'config/link.json').read_text())
    out, exe = BUILD / 'link', BUILD / 'link/lone_echo.exe'
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    env = environment(where['msvc'], lib=[where['lib'], where['wwise'] / 'lib', where['msvc'] / 'lib/amd64', *(where['winsdk'] / 'Lib' / d / 'x64' for d in ('ucrt', 'um')), ROOT / 'third_party/openxr/x64', out])
    env.update(TMP=str(out), TEMP=str(out))
    tool = str(where['msvc'] / 'bin/amd64/link.exe')

    def run(name: str, lines: list, *first: str) -> None:
        r = subprocess.run([tool, *first, response(out / (name + '.rsp'), lines)], cwd=out, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        log = r.stdout.decode('mbcs', 'replace')
        (out / (name + '.log')).write_text(log, encoding='utf-8')
        if r.returncode:
            errors = [x for x in log.splitlines() if re.search(r'error [A-Z]+\d', x)]
            raise SystemExit(f'link.exe ended with {r.returncode}\n' + '\n'.join(errors[:40] or [log[-1500:]]))

    for name, dll in config['import_libraries'].items():
        (out / name).write_bytes(implib.make(dict(dll, stamp=0)))
    objects = [job['object'] for job in jobs_of(where)]
    libraries = []
    for lib in spec['libraries']:
        if not lib.get('replaces_units'):
            libraries.append(f"built_{lib['library']}.lib")
            run(libraries[-1][:-4], ['/nologo', '/MACHINE:X64', '/OUT:' + libraries[-1], *(str(BUILD / 'lib' / lib['library'] / name) for _, name in lib['files'])], '/LIB')
    mine = [o for o in objects if BUILD / 'lib' not in o.parents]
    run('link', [*config['flags'], '/OUT:' + str(exe), '/MAP:lone_echo.map', '/PDB:lone_echo.pdb', *map(str, mine), *libraries, *config['import_libraries'], *config['libraries'],
                 *(f'/ALTERNATENAME:{name}=LeqNoSource' for name in config['no_source'])])
    # link.exe drops code that nobody uses. If LeqNoSource is still there, living code calls a function without source.
    if re.search(r'(?m)^ \S+ +LeqNoSource ', (out / 'lone_echo.map').read_text(errors='replace')):
        raise SystemExit('a function without source is in use: see LeqNoSource in build/link/lone_echo.map')
    image, slots = finish.fill_hashes(exe.read_bytes())
    path = BUILD / 'bin/win7/lone_echo_openxr.exe'
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(image)
    shutil.copyfile(ROOT / 'third_party/openxr/x64/openxr_loader.dll', path.with_name('openxr_loader.dll'))
    print(f'link: {len(mine)} objects, {len(image):,} bytes, {slots} name hashes filled in, {time.time() - t0:.0f} s')
    return path


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('step', nargs='?', default='all', choices=['all', 'check', 'fetch', 'compile', 'link'])
    p.add_argument('--sdk', type=Path, default=Path(os.environ.get('LE_SDK') or ROOT / 'sdk'), help='folder with compiler, SDKs and libraries (default: sdk/, or the variable LE_SDK)')
    p.add_argument('--jobs', type=int, default=os.cpu_count(), help='compiler processes at a time')
    p.add_argument('--test-socket', action='store_true', help='for tests: the game takes commands on 127.0.0.1:9740')
    a = p.parse_args()
    global TEST_SOCKET
    TEST_SOCKET = a.test_socket
    where, every = places(a.sdk.resolve()), a.step == 'all'
    if every or a.step == 'check':
        check(a.sdk)
    if every or a.step == 'fetch':
        third_party.fetch(ROOT, BUILD / 'downloads')
        tables.make(BUILD / 'tables', *third_party.table_inputs(ROOT, BUILD / 'downloads'))
    if every or a.step == 'compile':
        compile_all(where, a.jobs)
    if every or a.step == 'link':
        print(link(where))
    return 0


if __name__ == '__main__':
    sys.exit(main())
