"""Paths, flags and pinned hashes shared by build.py and compare.py."""
import os
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC = HERE.parent / 'src'
BUILD = HERE / 'build'
PREFIX = HERE / '.wine'
DEDOS = Path(os.environ.get('DEDOS', Path.home().joinpath('agent/dedos')))

# Read-only inputs (override with the environment variables of the same name).
BC5 = Path(os.environ.get('BC5', DEDOS / 'research/nt-gsbl/toolchain/BC5'))
NT_SDK_LIB = Path(os.environ.get(
    'NT_SDK_LIB', DEDOS / 'research/elwynor-rebuilds/ezeglobs/build/nt-sdk'))
NT_SDK_INC = Path(os.environ.get(
    'NT_SDK_INC', DEDOS / 'reconstructions/lord-nt-decomp/vendor/inc'))
FAKETIME_LIB = Path(os.environ.get(
    'FAKETIME_LIB',
    DEDOS / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'))
ARCHIVE = Path(os.environ.get(
    'TLORD2_ZIP',
    '/home/retroreverse/Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/'
    'Games/T-LORD 2/T-LORD 2 1.26 NT.zip'))

MEMBER = 'RTSLORD2.DLL'
TARGET_SHA256 = 'dacd5f25fef680f123686248cfcccec5bddff10f89e2762247dfc188c855d32c'

UNITS = ['RTSLORD', 'RTSLORD2', 'RTSLORD3']
CFLAGS = ['-c', '-P-', '-w-', '-DGCWINNT', '-DSTATIC=',
          '-3', '-Od', '-k-', '-a4', '-d', '-K']
LFLAGS = ['-V3.10', '-Tpd', '-ap', '-m']

# TLINK32 records its output file name as the DLL's internal name.  The
# author linked "rtslord.DLL" and shipped the file as RTSLORD2.DLL.
LINKED = BUILD / 'rtslord.DLL'
OUTPUT = BUILD / MEMBER

# TLINK32 stamps the PE header with the clock at link time (local, no zone).
LINK_CLOCK = '1997-02-23 16:36:16'
