#!/usr/bin/env python3
"""Compare build/RTSLORD2.DLL with the DLL extracted afresh from the archive."""
import hashlib
import struct
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

from config import ARCHIVE, MEMBER, OUTPUT, TARGET_SHA256


def regions(data):
    """PE header and raw section extents as (name, start, end)."""
    pe = struct.unpack_from('<I', data, 0x3c)[0]
    count, opt = struct.unpack_from('<H12xH', data, pe + 6)
    table = [struct.unpack_from('<8s4I', data, pe + 24 + opt + 40 * i)
             for i in range(count)]
    sections = [(name.rstrip(b'\0').decode(), raw, raw + size)
                for name, _, _, size, raw in table]
    return [('PE header', 0, min(s[1] for s in sections))] + sections


def main():
    with zipfile.ZipFile(ARCHIVE) as archive:
        reference = archive.read(MEMBER)
    built = Path(OUTPUT).read_bytes()
    digests = [hashlib.sha256(d).hexdigest() for d in (reference, built)]
    assert digests[0] == TARGET_SHA256, 'unexpected reference DLL'
    print(f'reference {len(reference)} bytes  sha256 {digests[0]}')
    print(f'built     {len(built)} bytes  sha256 {digests[1]}')
    for name, start, end in regions(reference):
        a, b = reference[start:end], built[start:end]
        diff = sum(x != y for x, y in zip(a, b)) + abs(len(a) - len(b))
        print(f'  {name:10} {end - start:7} bytes  {diff} differ')
    with tempfile.NamedTemporaryFile() as extracted:
        extracted.write(reference)
        extracted.flush()
        status = subprocess.run(['cmp', '-s', extracted.name, str(OUTPUT)]).returncode
    print('cmp -s exit', status)
    return status


if __name__ == '__main__':
    sys.exit(main())
