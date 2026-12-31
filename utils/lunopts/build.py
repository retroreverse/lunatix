#!/usr/bin/env python3
"""Clean rebuild of BMEDIT, DARKAD, INFCTMAP and LUNOPTS from source.

Every target is compiled in a new temporary directory, then compared (cmp -s
and SHA-256) with a copy freshly extracted from the reference archive.  The
reference is only ever read after the build; no byte of it is an input.

  build.py [bmedit] [darkad] [infctmap] [lunopts] [--keep DIR]

Exit status is 0 only if every requested target is identical.
Needs python3, dosbox-staging, 7z, cmp, and (DARKAD only) as, ld, nm.
ARCHIVES overrides the folder that holds the reference archives.
"""
import argparse, hashlib, os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE/'tools'))
sys.dont_write_bytecode = True
BC31, QB45 = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'reconstructions/games/rpg-editors/toolchain/bc31', Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'reconstructions/games/rpg-editors/toolchain/qb45'
ARCHIVES = Path(os.environ.get('ARCHIVES',
    os.path.join(os.environ.get('RETRO_WORKSPACE', '.'), 'software/MAJORBBS-WORLDGROUP/2 Modules/Games')))

# target: archive, member, size, SHA-256
REF = {
    'bmedit': ('BladeMaster/BladeMaster - LOGBM 3.21 DOS.zip', 'bmedit.exe', 68286,
               '122d6ebafb7052bfd1b89a0fd181899ca16964fb829bb2febe18d47c53e88ea3'),
    'darkad': ('BladeMaster/BladeMaster unknown (1996-03-15) DOS [BMASTER0].zip', 'DARKAD.EXE', 37900,
               'da02c0b9022293c4bb422c2dfd305d55eab56c7448841a70ddebf90fc7e293c1'),
    'infctmap': ('Cybertank/Cybertank 1.0 DOS [7999a8].zip', 'INFCTMAP.EXE', 217184,
                 '3e85b5322e93e61bd473789054a9a601beffb3eda04b3d5c6709842558d63c8f'),
    'lunopts': ('Lunatix/Lunatix 5.3F DOS [ce160f].zip', 'LUNOPTS.EXE', 39804,
                '0a7bd025123773dcf5ff6b00c9381dfac33c93caaefcdc0f5f059ff689e304fc'),
}
CONF = """[sdl]
output=texture
[dosbox]
memsize=32
startup_verbosity=quiet
[cpu]
core=dynamic
cputype=pentium
cpu_cycles=max
[mixer]
nosound=true
[autoexec]
"""


def dos(work, tc, cmds, timeout=600):
    """Run commands in DOS: C: is the work directory, T: the toolchain (read-only)."""
    (work/'RUN.BAT').write_text('\r\n'.join(['@echo off', *cmds])+'\r\n', newline='')
    (work/'dosbox.conf').write_text(CONF)
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy', XDG_CONFIG_HOME=str(work/'xdg'))
    env.pop('DISPLAY', None); env.pop('WAYLAND_DISPLAY', None)
    with (work/'dosbox.log').open('w') as log:
        subprocess.run(['timeout', str(timeout), 'dosbox-staging', '--noprimaryconf', '--nolocalconf',
                        '--conf', str(work/'dosbox.conf'), '-c', f'mount t "{tc}" -ro', '-c', f'mount c "{work}"',
                        '-c', 'c:', '-c', 'call RUN.BAT', '-c', 'exit'],
                       env=env, stdout=log, stderr=subprocess.STDOUT)


def need(work, *names):
    missing = [n for n in names if not (work/n).is_file()]
    if missing:
        logs = ''.join(p.read_text(errors='replace')[-1500:] for p in sorted(work.glob('*.TXT')))
        raise RuntimeError(f'not produced: {", ".join(missing)}\n{logs}')


def put(src, dst):
    """Copy a C source with DOS line ends."""
    t = src.read_bytes().replace(b'\r\n', b'\n').replace(b'\n', b'\r\n')
    dst.write_bytes(t)


def cl_128(work):
    """CL.LIB with Borland's FILES.C and FILES2.C recompiled for 128 streams."""
    shutil.copyfile(BC31/'LIB/CL.LIB', work/'CL.LIB')
    return [f'T:\\BIN\\BCC -c -ml -D___NFILE_H=1 -D_NFILE_=128 -IT:\\INCLUDE T:\\CLIBSRC\\{n}.C >> CL.TXT'
            for n in ('FILES', 'FILES2')] + ['T:\\BIN\\TLIB CL.LIB -+FILES -+FILES2 >> CL.TXT']


def bmedit(w):
    mods = ['BMEDIT', 'BMDATE', 'BMBTR']
    for m in mods: put(HERE/f'blademaster/bmedit/{m}.C', w/f'{m}.C')
    dos(w, BC31, [f'T:\\BIN\\BCC -c -ml -1 -O -Z -d -K -w- -IT:\\INCLUDE {m}.C >> CC.TXT' for m in mods]
        + cl_128(w)
        + [f'T:\\BIN\\TLINK /m /s /c T:\\LIB\\C0L {" ".join(mods)},BMEDIT.EXE,BMEDIT.MAP,CL >> LINK.TXT'])
    need(w, *(m+'.OBJ' for m in mods), 'FILES.OBJ', 'FILES2.OBJ', 'BMEDIT.EXE')
    return w/'BMEDIT.EXE'


def compile_many(w, src, flags, mods, jobs=8):
    """Compile vendor modules, a few DOS sessions at a time; OBJs land in w."""
    def one(k):
        part = mods[k::jobs]
        if not part: return
        d = w/f'{src.name[:5]}{k}'; (d/'SYS').mkdir(parents=True)
        for h in src.glob('*.H'): shutil.copyfile(h, d/h.name)
        for h in ('STAT.H', 'TYPES.H', 'TIMEB.H'): shutil.copyfile(BC31/'INCLUDE'/h, d/'SYS'/h)
        for m in part: shutil.copyfile(src/f'{m}.C', d/f'{m}.C')
        dos(d, BC31, [f'T:\\BIN\\BCC {flags} -I. -IT:\\INCLUDE {m}.C >> CC.TXT' for m in part])
        need(d, *(m+'.OBJ' for m in part))
        for m in part: shutil.move(d/f'{m}.OBJ', w/f'{m}.OBJ')
    with ThreadPoolExecutor(jobs) as ex: list(ex.map(one, range(jobs)))


def rsp(path, lines): path.write_text('\r\n'.join(lines)+'\r\n', newline='')


def infctmap(w):
    ct = HERE/'cybertank'; base, scrn = ct/'codebase50', ct/'codescreens'
    # Sequiter CodeBase 5.0: module order of the vendor's C4LIB.BAT, except that
    # F4FILE was replaced later and therefore sits last.
    order = [m for m in re.findall(r'\+(\w+)\.OBJ', (base/'C4LIB.BAT').read_text(encoding='latin1'))
             if (base/f'{m}.C').is_file() and m != 'F4FILE'] + ['F4FILE']
    if set(order) != {p.stem for p in base.glob('*.C')}: raise RuntimeError('C4LIB.BAT does not cover codebase50/')
    compile_many(w, base, '-c -w- -mh -1 -O -K -Oe -Op -Ob -Ol -d -k-', order)
    # Sequiter CodeScreens: flags of the vendor's B4SCRN.BAT.  W4ASM ships as an OBJ.
    sm = ['C4_F', 'G4', 'G4CHAR', 'G4MENU', 'H4', 'N4', 'N4MESSAG', 'P4MISC', 'U4ERROR', 'W4']
    compile_many(w, scrn, '-c -w- -DTURBO -ml -G -O -Z', sm, 2)
    shutil.copyfile(scrn/'W4ASM.OBJ', w/'W4ASM.OBJ')
    rsp(w/'C4.RSP', [f'+{m} &' for m in order[:-1]]+['+'+order[-1]])
    rsp(w/'W4.RSP', [f'+{m} &' for m in sm]+['+W4ASM'])
    # Galacticomm library without its replacement stdio modules
    shutil.copyfile(ct/'galacticomm/LGCOMM.LIB', w/'LGCOMM.LIB')
    put(ct/'INFCTMAP.C', w/'INFCTMAP.C')
    shutil.copyfile(ct/'galacticomm/BTVSTF.H', w/'BTVSTF.H'); shutil.copyfile(scrn/'W4.H', w/'W4.H')
    rsp(w/'LINK.RSP', ['/m /s T:\\LIB\\C0L INFCTMAP', 'INFCTMAP.EXE', 'INFCTMAP.MAP',
                       'LGCOMM CL W4BC C4BASE T:\\LIB\\MATHL T:\\LIB\\EMU'])
    dos(w, BC31, ['T:\\BIN\\BCC -c -ml -O -Z -G -w- -I. -IT:\\INCLUDE INFCTMAP.C >> CC.TXT',
                  'T:\\BIN\\TLIB C4BASE.LIB /C @C4.RSP >> LIB.TXT',
                  'T:\\BIN\\TLIB W4BC.LIB /C @W4.RSP >> LIB.TXT',
                  'T:\\BIN\\TLIB LGCOMM.LIB -FOPEN -CLOSEALL -FCLOSE -FFLUSH -FREAD -FSEEK -GETC -PUTC'
                  ' -FILES -FILES2 >> LIB.TXT']
        + cl_128(w) + ['T:\\BIN\\TLINK @LINK.RSP >> LINK.TXT'])
    need(w, 'INFCTMAP.OBJ', 'C4BASE.LIB', 'W4BC.LIB', 'FILES.OBJ', 'FILES2.OBJ', 'INFCTMAP.EXE')
    return w/'INFCTMAP.EXE'


def qb(w, name, src, flags, pad=0):
    """BC leaves filler that depends on the size of the DOS environment, so that is fixed too."""
    shutil.copyfile(src, w/f'{name}.BAS')
    dos(w, QB45, ['SET BLASTER=', 'SET PATH=C:\\', *(['SET X='+'a'*pad] if pad else []),
                  f'T:\\BC {name}.BAS {flags}; > CC.TXT', *(['SET X='] if pad else []), 'SET LIB=T:\\',
                  f'T:\\LINK /EX {name},,{name},BCOM45.LIB; > LINK.TXT'])
    need(w, name+'.OBJ', name+'.EXE')
    return w/f'{name}.EXE'


def lunopts(w): return qb(w, 'LUNOPTS', HERE/'lunatix/LUNOPTS.BAS', '/X/O/T/C:512 ')


def darkad(w):
    inner = qb(w, 'DARKAD', HERE/'blademaster/darkad/DARKAD.BAS', '/O/T/C:512', 64)
    from protect import protect
    (w/'out').mkdir()
    (w/'out/DARKAD.EXE').write_bytes(protect(inner.read_bytes(), HERE/'blademaster/darkad/PROTECT.S'))
    return w/'out/DARKAD.EXE'


BUILD = dict(bmedit=bmedit, darkad=darkad, infctmap=infctmap, lunopts=lunopts)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('target', nargs='*', help='default: all four')
    ap.add_argument('--keep', type=Path, metavar='DIR', help='copy the rebuilt EXEs here')
    a = ap.parse_args(); bad = 0
    names = [t.lower() for t in a.target] or list(BUILD)
    if set(names)-set(BUILD): ap.error('unknown target')
    for n in names:
        arc, member, size, sha = REF[n]; exe = member.upper()
        with tempfile.TemporaryDirectory(prefix='rpged-') as t:
            w, r = Path(t)/'b', Path(t)/'ref'; w.mkdir(); r.mkdir()
            try: out = BUILD[n](w)
            except Exception as e:
                print(f'{exe}: BUILD FAILED: {e}'); bad += 1; continue
            subprocess.run(['7z', 'e', '-y', f'-o{r}', str(ARCHIVES/arc), member], check=True, stdout=subprocess.DEVNULL)
            ref = r/member; h = [hashlib.sha256(p.read_bytes()).hexdigest() for p in (out, ref)]
            rc = subprocess.run(['cmp', '-s', str(out), str(ref)]).returncode
            ok = rc == 0 and h[0] == h[1] == sha and out.stat().st_size == ref.stat().st_size == size
            print(f'{exe}: {out.stat().st_size} bytes  cmp -s exit {rc}  {"IDENTICAL" if ok else "DIFFERENT"}\n'
                  f'  built     {h[0]}\n  reference {h[1]}', flush=True)
            bad += not ok
            if a.keep: a.keep.mkdir(parents=True, exist_ok=True); shutil.copyfile(out, a.keep/exe)
    print(f'{len(names)-bad} of {len(names)} identical')
    return bool(bad)


if __name__ == '__main__': sys.exit(main())
