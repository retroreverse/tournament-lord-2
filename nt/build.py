#!/usr/bin/env python3
"""Clean rebuild of T-LORD 2 1.26 NT (RTSLORD2.DLL) from C, then compare.

BCC32 5.0 compiles src/, TLINK32 links with Borland's own start-up object and
import libraries under a Wine session whose clock libfaketime holds at the
original link time.  The linked file is never modified.
"""
import os
import re
import shutil
import subprocess
import time

import compare
from config import (BC5, BUILD, CFLAGS, FAKETIME_LIB, HERE, LFLAGS, LINK_CLOCK,
                    LINKED, NT_SDK_INC, NT_SDK_LIB, OUTPUT, PREFIX, SRC, UNITS)

ENV = dict(os.environ, WINEPREFIX=str(PREFIX), WINEDEBUG='-all', DISPLAY='',
           TZ='UTC', WINEDLLOVERRIDES='winemenubuilder.exe=d;winedbg.exe=d')


def win(path):
    return 'Z:' + str(path).replace('/', '\\')


def run(args, env, timeout=300):
    return subprocess.run(args, cwd=BUILD, env=env, text=True, errors='replace',
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          timeout=timeout)


def stop_wine(env=ENV):
    """End the Wine session of this directory's prefix only."""
    assert env['WINEPREFIX'] == str(HERE / '.wine')
    run(['wineserver', '-k'], env, 30)


def check_sources():
    for path in sorted(SRC.iterdir()):
        text = re.sub(r'/\*.*?\*/', ' ', path.read_text(), flags=re.S)  # code only
        assert not re.search(r'\b_{0,2}(?:asm|emit)_{0,2}\b', text), (path, 'assembly')
        assert not re.search(r'(?:\\x[0-9A-Fa-f]{2}){3,}', text), (path, 'hex string')
        assert not re.search(r'(?:\b0[xX][0-9A-Fa-f]{1,2}\s*,\s*){2,}0[xX]', text), (path, 'hex bytes')
        found = re.search(r'\b(?:unk|bss|loc|sub|pad)_[0-9A-Fa-fx]+\b', text)
        assert not found, (path, 'placeholder', found)
    print('sources: no assembly, raw byte runs or placeholder names')


def compile_units():
    include = ';'.join(map(win, (SRC, NT_SDK_INC, BC5 / 'INCLUDE')))
    env = dict(ENV, TMP=win(BUILD), TEMP=win(BUILD))
    for unit in UNITS:
        result = run(['wine', str(BC5 / 'BIN/BCC32.EXE'), *CFLAGS, '-I' + include,
                      '-o' + win(BUILD / (unit + '.OBJ')),
                      win(SRC / (unit + '.C'))], env)
        (BUILD / (unit + '.LOG')).write_text(result.stdout)
        if result.returncode:
            raise SystemExit(f'BCC32 {unit} failed:\n{result.stdout}')
        print('BCC32', unit + '.C ok')


def link():
    objects = [BC5 / 'LIB/C0D32.OBJ'] + [BUILD / (u + '.OBJ') for u in UNITS]
    libraries = [BC5 / 'LIB/CW32MTI.LIB', BC5 / 'LIB/IMPORT32.LIB',
                 NT_SDK_LIB / 'wgserver.lib', NT_SDK_LIB / 'galgsbl.lib']
    response = BUILD / 'LINK.RSP'
    response.write_text(' '.join(LFLAGS) + ' -L' + win(BC5 / 'LIB') + ' ' + ','.join([
        '+'.join(map(win, objects)), win(LINKED), win(LINKED.with_suffix('.MAP')),
        '+'.join(map(win, libraries)), win(SRC / 'RTSLORD2.DEF')]) + '\n')
    stop_wine()
    env = dict(ENV, LD_PRELOAD=str(FAKETIME_LIB), FAKETIME=LINK_CLOCK,
               FAKETIME_DONT_FAKE_MONOTONIC='1')
    subprocess.Popen(['wineserver', '-p'], cwd=BUILD, env=env, start_new_session=True,
                     stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    time.sleep(1)
    try:
        result = run(['wine', str(BC5 / 'BIN/TLINK32.EXE'), '@' + win(response)], env)
    finally:
        stop_wine(env)
    (BUILD / 'LINK.LOG').write_text(result.stdout)
    if result.returncode or 'Error:' in result.stdout or not LINKED.exists():
        raise SystemExit(f'TLINK32 failed ({result.returncode}):\n{result.stdout}')
    print('TLINK32 ok, warnings:', result.stdout.count('Warning:'))
    shutil.copyfile(LINKED, OUTPUT)


def main():
    for path in (BC5, NT_SDK_INC, NT_SDK_LIB, FAKETIME_LIB):
        if not path.exists():
            raise SystemExit(f'missing input: {path} (see config.py)')
    shutil.rmtree(BUILD, ignore_errors=True)
    BUILD.mkdir()
    check_sources()
    if not (PREFIX / 'system.reg').exists():
        result = run(['wineboot', '-u'], ENV)
        if result.returncode:
            raise SystemExit(result.stdout)
    compile_units()
    link()
    return compare.main()


if __name__ == '__main__':
    raise SystemExit(main())
