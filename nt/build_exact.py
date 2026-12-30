"""Build the byte-exact Lunatix 5.3F NT LUNATIX.DLL from C.

BCC32 5.0 compiles the three units of src/ with one set of flags; TLINK32
links them with the genuine startup object, runtime import library and the
Worldgroup SDK import libraries on a private Wine session clock, so the
linker itself stamps the archived PE time.  Nothing is patched after the link.
"""
import hashlib
import re
import shutil
import sys
import zipfile

from config import (ARCHIVE, BC, CFLAGS, HERE, LIBRARIES, LINK_BC, LINK_NAME,
                    OUTPUT, SRC, TARGET, TARGET_SHA256, UNITS)
import borland
import check_source
import verify_exact


def extract_reference():
    if not TARGET.exists():
        TARGET.parent.mkdir(exist_ok=True)
        with zipfile.ZipFile(ARCHIVE) as z:
            name = next(n for n in z.namelist() if n.upper().endswith('LUNATIX.DLL'))
            TARGET.write_bytes(z.read(name))
    assert hashlib.sha256(TARGET.read_bytes()).hexdigest() == TARGET_SHA256


def clean():
    shutil.rmtree(HERE / 'OBJ', ignore_errors=True)
    for name in (OUTPUT, LINK_NAME, 'LUNATIX.MAP', 'lunatix.MAP', 'LUNATIX.DEF',
                 'EXACT.RSP', 'EXACT.LOG', 'UNITS.LOG', 'exact-result.json'):
        (HERE / name).unlink(missing_ok=True)


def main(clock=True):
    extract_reference()
    clean()
    check_source.main()
    borland.bcc32([SRC / (u + '.C') for u in UNITS], HERE / 'OBJ', CFLAGS,
                  [SRC, BC / 'INCLUDE'], 'UNITS.LOG')
    names = (SRC / 'EXPORTS.TXT').read_text().split()
    (HERE / 'LUNATIX.DEF').write_text('LIBRARY LUNATIX\nEXPORTS\n' + ''.join(
        '    %s @%d\n' % (n, i) for i, n in enumerate(names, 1)))
    objects = [LINK_BC / 'LIB/c0d32.obj'] + [HERE / 'OBJ' / (u + '.obj') for u in UNITS]
    (HERE / 'EXACT.RSP').write_text(
        '-V3.10 -Tpd -ap -m -s -L' + borland.win(LINK_BC / 'LIB') + ' ' +
        '+'.join(map(borland.win, objects)) + ',' + borland.win(HERE / LINK_NAME) + ',' +
        borland.win(HERE / 'LUNATIX.MAP') + ',' +
        '+'.join(map(borland.win, LIBRARIES)) + ',' +
        borland.win(HERE / 'LUNATIX.DEF') + '\n')
    # the export directory records the output name given to TLINK32 (lunatix.DLL)
    borland.tlink32(HERE / 'EXACT.RSP', HERE / LINK_NAME, 'EXACT.LOG', clock)
    (HERE / LINK_NAME).rename(HERE / OUTPUT)
    return verify_exact.main()


if __name__ == '__main__':
    raise SystemExit(main('--no-clock' not in sys.argv))
