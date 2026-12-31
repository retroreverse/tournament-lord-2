"""Build RTSLORD2.DLL (T-LORD 2 1.26, DOS) from SRC/ and check it against the original.

    python3 -I build.py            clean rebuild, then byte comparison
    python3 -I build.py --no-check clean rebuild only

The three C files are compiled with Borland C++ 4.52 BCC and the Worldgroup 2 SDK's own
MAKDLL.CFG options and linked by TLINK 7.00 after the stock Phar Lap C0PHDLL.OBJ, all inside
a headless dosbox-staging.  RTSLORD2.DLL is exactly what TLINK wrote.  Exit 0 only if every
tool succeeded and (unless --no-check) the DLL is identical to the archive's.
"""
import os, shutil, subprocess, sys, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / 'tools'))      # python3 -I leaves it out
sys.dont_write_bytecode = True
from ne import NE

SRC, WORK = HERE.parent / 'src', HERE / 'work'
KIT = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research/wg200-patches'
ORIG_ZIP = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/'
                'T-LORD 2/T-LORD 2 1.26 DOS.zip')
MOUNTS = {
    'b': KIT / 'toolchain/BC45',        # Borland C++ 4.52: BCC, TLINK 7.00
    'p': KIT / 'toolchain/PHAR312',     # Phar Lap 286|DOS-Extender SDK
    's': KIT / 'work/base200/src',      # Worldgroup 2.00 SDK headers, MAKDLL.CFG
    'l': KIT / 'toolchain/WG20DLIB',    # Worldgroup 2.00 SDK import libraries
    'w': WORK,
}
UNITS = ['RTSLORD', 'RTSLORD2', 'RTSLORD3']  # the original's segment order
INPUTS = [u + '.C' for u in UNITS] + ['LORD.H', 'RTSLORD.H', 'RTSLORD.DEF']
OUTPUTS = ['RTSLORD2.DLL', 'RTSLORD2.MAP']


def put(name, lines):
    (WORK / name).write_text('\r\n'.join(lines) + '\r\n', newline='')


def build():
    if WORK.exists(): shutil.rmtree(WORK)
    (WORK / 'OBJ').mkdir(parents=True)
    for n in OUTPUTS: (HERE / n).unlink(missing_ok=True)
    for n in INPUTS: shutil.copyfile(SRC / n, WORK / n)

    # The SDK's options, minus its -n output directory.  -g0 lifts the SDK's -g1 "stop after
    # one warning" limit; it only counts diagnostics and does not affect the generated code.
    cfg = (MOUNTS['s'] / 'makdll.cfg').read_text('latin1').replace('\x1a', ' ').split()
    put('COMPILE.CFG', [t for t in cfg if not t.startswith('-n')]
        + [r'-IW:\;S:\;B:\INCLUDE;P:\INC', r'-nW:\OBJ', '-g0'])
    # Empty per-directory defaults, so the ones beside BCC and TLINK are not used.
    put('TURBOC.CFG', []); put('TLINK.CFG', [])
    put('BUILD.LNK', [r'P:\BC4\LIB\C0PHDLL +'] + [f'OBJ\\{u} +' for u in UNITS[:-1]]
        + [f'OBJ\\{UNITS[-1]}', 'RTSLORD2', 'RTSLORD2 /m',
           r'P:\BC3\LIB\PHAPI L:\GALIMP L:\GSBLIMP /Twd /s /n', 'RTSLORD'])
    bat = ['@echo off', r'set PATH=B:\BIN']
    for u in UNITS:
        bat += [f'BCC @COMPILE.CFG {u}.C > {u}.LOG', 'if errorlevel 1 goto end']
    bat += ['TLINK @BUILD.LNK > LINK.LOG', 'if errorlevel 1 goto end', 'echo ok > LINK.OK', ':end']
    put('RUN.BAT', bat)

    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
    args = ['timeout', '900', 'dosbox-staging', '--noprimaryconf', '--nolocalconf']
    for s in ('output=surface', 'nosound=true', 'cpu_cycles=max', 'memsize=32'): args += ['-set', s]
    for d, p in MOUNTS.items(): args += ['-c', f'mount {d} {p}' + (' -ro' if d != 'w' else '')]
    args += ['-c', 'w:', '-c', 'call RUN.BAT', '-c', 'exit']
    with (WORK / 'dosbox.log').open('w') as f:
        rc = subprocess.run(args, env=env, stdout=f, stderr=subprocess.STDOUT).returncode

    ok = rc == 0 and (WORK / 'LINK.OK').exists()
    for n in UNITS + ['LINK']:
        p = WORK / (n + '.LOG')
        if not p.exists(): print(f'{n}: not run'); ok = False; continue
        t = p.read_text('cp437').splitlines()
        bad = [l for l in t if l.startswith(('Error', 'Fatal', 'Undefined'))]
        print(f'{n}: {len(bad)} errors, {sum(l.startswith("Warning") for l in t)} warnings')
        if bad: print('\n'.join('    ' + l for l in bad[:30]))
        ok = ok and not bad
    ok = ok and all((WORK / n).exists() for n in OUTPUTS)
    if ok:
        for n in OUTPUTS: shutil.copyfile(WORK / n, HERE / n)
    print(f'dosbox exit {rc}; build {"ok" if ok else "FAILED"}')
    return ok


def diff(x, y): return sum(p != q for p, q in zip(x, y)) + abs(len(x) - len(y))


def relocs(ne, s):
    p = s['start'] + s['size']
    return ne.b[p:p + 2 + 8 * s['nrel']] if s['nrel'] else b''


def check():
    orig = WORK / 'ORIG.DLL'
    with zipfile.ZipFile(ORIG_ZIP) as z: orig.write_bytes(z.read('RTSLORD2.DLL'))
    a, b = NE(orig), NE(HERE / 'RTSLORD2.DLL')
    for tag, n in (('original', a), ('built', b)):
        print(f'{tag:8} {len(n.b)} bytes  sha256 {sha256(n.b).hexdigest()}')
    hdr = min(s['start'] for s in a.segs if s['size'])
    print(f'header and NE tables: {diff(a.b[:hdr], b.b[:hdr])} of {hdr} bytes differ')
    for s, t in zip(a.segs, b.segs):
        print(f'seg {s["n"]} {"code" if s["code"] else "data"} {s["size"]:6}/{t["size"]:<6} '
              f'data diff {diff(s["data"], t["data"])}  relocs {s["nrel"]}/{t["nrel"]} '
              f'diff {diff(relocs(a, s), relocs(b, t))}')
    rc = subprocess.run(['cmp', '-s', orig, HERE / 'RTSLORD2.DLL']).returncode
    print(f'cmp -s exit {rc}')
    return rc == 0


if __name__ == '__main__':
    good = build()
    if good and '--no-check' not in sys.argv: good = check()
    sys.exit(0 if good else 1)
