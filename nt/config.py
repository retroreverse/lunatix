"""Paths shared by the whole-DLL build and its verifier."""
import os
from pathlib import Path

HERE = Path(__file__).resolve().parent
DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
BC = DEDOS / 'research/nt-gsbl/toolchain/BC5'
LINK_BC = BC                                   # startup object, runtime library and linker
BCC32 = BC / 'BIN/BCC32.EXE'
SDK = DEDOS / 'research/elwynor-rebuilds/ezeglobs/build/nt-sdk'
VENDOR = DEDOS / 'reconstructions/lord-nt-decomp/vendor'
FAKETIME_LIB = DEDOS / 'research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1'
ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/'
               'Games/Lunatix/Lunatix 5.3F NT [17433a].zip')
TARGET = HERE / 'reference/LUNATIX.DLL'      # extracted from ARCHIVE by build_exact.py
TARGET_SHA256 = 'cf48e29ad792e20ed0ce9a79820da33ba97c8e65dd3c142ec5443b29c89d9be4'
LINK_NAME = 'lunatix.DLL'                    # name given to TLINK32
OUTPUT = 'LUNATIX.DLL'
SRC = HERE / 'src'
CFLAGS = ['-c', '-3', '-Od', '-a4', '-K', '-d', '-k-', '-w-']
UNITS = ['LUNATIX', 'LUNATIX2', 'LUNATIX3']
LIBRARIES = [LINK_BC / 'LIB/cw32mti.lib', LINK_BC / 'LIB/import32.lib',
             SDK / 'wgserver.lib', SDK / 'galgsbl.lib']
