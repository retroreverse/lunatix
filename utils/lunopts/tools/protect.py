"""The protector's own packing step: linked EXE + PROTECT.S -> protected EXE.

Nothing here looks at the reference file.  The body is compressed, enciphered,
and followed by the assembled stub, whose layers are the inverse of the
decoders written out in PROTECT.S (the keys are read from its symbol table).

  usage: protect.py IN.EXE PROTECT.S OUT.EXE
"""
import struct, subprocess, sys, tempfile
from pathlib import Path

M = 0xffff
# Bytes the original tool left undefined; the loader and the stub ignore them.
HEADER_PAD = bytes.fromhex('c2a13108')      # after the 1Ch-byte MZ header
BODY_PAD = bytes.fromhex('b802')            # packed body up to a paragraph


def compress(img, maxd=254):
    """Walk the image from its last byte down.  FF is the escape: FF FF is a
    literal FF, FF e n copies n bytes from FF-e higher up.  Greedy, longest
    non-overlapping match of 3 or more, the farthest one on a tie."""
    r = bytes(img[::-1]); n = len(r); o = bytearray(); p = 0
    while p < n:
        bl = bd = 0
        for d in range(min(maxd, p), 3, -1):
            l = 0
            while l < d-1 and l < 255 and p+l < n and r[p+l] == r[p+l-d]: l += 1
            if l > bl: bl, bd = l, d
        if bl >= 3: o += bytes((255, 255-bd, bl)); p += bl
        else:
            o.append(r[p])
            if r[p] == 255: o.append(255)
            p += 1
    return bytes(o[::-1])


def assemble(src, sym):
    with tempfile.TemporaryDirectory() as t:
        d = [x for k, v in sym.items() for x in ('--defsym', '%s=%d' % (k, v))]
        subprocess.run(['as', '--32', '-mx86-used-note=no', *d, '-o', t+'/s.o', str(src)], check=True)
        subprocess.run(['ld', '-m', 'elf_i386', '-Ttext', '0', '-e', 'entry', '--oformat', 'binary',
                        '-o', t+'/s.bin', t+'/s.o'], check=True)
        nm = subprocess.run(['nm', t+'/s.o'], check=True, capture_output=True, text=True).stdout
        return bytearray(Path(t+'/s.bin').read_bytes()), {l.split()[2]: int(l.split()[0], 16) for l in nm.splitlines() if len(l.split()) == 3}


def protect(exe, src):
    h = struct.unpack_from('<14H', exe, 0)
    img = exe[h[4]*16:(h[2]-bool(h[1]))*512+h[1]]
    assert h[3] == 0, 'fix-ups are not needed for this program and not implemented'
    body = compress(img); last = len(body)-1
    body += BODY_PAD[:-len(body) % 16]
    paras = len(body)//16; ilast = len(img)-1
    sym = dict(ORIG_SS=h[7], ORIG_SP=h[8], ORIG_IP=h[10], ORIG_CS=h[11], PACKED_PARAS=last >> 4, PACKED_LAST=last & 15,
               IMAGE_TOP=(ilast >> 4) - 16, IMAGE_LAST=0x100+(ilast & 15), L3_CHECK=0)
    stub, S = assemble(src, sym)
    # stage 3: word cipher over the body
    inv = pow(S['L3_MUL'], -1, 0x10000); k = S['L3_KEY']; chk = S['L3_SUM']; enc = bytearray()
    for (w,) in struct.iter_unpack('<H', body):
        chk = (((chk >> 1) | (chk << 15)) + w) & M
        enc += struct.pack('<H', (w*inv - k) & M); k = (k + S['L3_STEP']) & M
    sym['L3_CHECK'] = (chk+1) & M
    stub, S = assemble(src, sym)
    # stage 2: from the end of the module down to stage3
    inv = pow(S['L2_MUL'], -1, 256); a = S['L2_ADD']
    for i in range(S['module_end']-1, S['stage3']-1, -1):
        stub[i] = (stub[i]*inv - a) & 255; a = (a + S['L2_STEP']) & 255
    # stage 1: pairs of words over the whole module
    i = S['stub_end']-4
    for _ in range(S['L1_COUNT']):
        lo, hi = struct.unpack_from('<HH', stub, i)
        struct.pack_into('<HH', stub, i, ((hi ^ S['L1_XOR']) - 1) & M, (lo - S['L1_ADD'] + S['L1_SUB'] + S['L1_SUB2']) & M)
        i -= 4
    size = 32 + len(enc) + len(stub)
    ss = paras + S['COPY_PARAS']; sp = (len(stub) + 0x400) & ~3
    hdr = struct.pack('<14H', 0x5a4d, size % 512, (size+511)//512, 0, 2, h[5], h[6], ss, sp, 0, 0, paras, 0, 0) + HEADER_PAD
    return hdr + bytes(enc) + bytes(stub)


if __name__ == '__main__':
    Path(sys.argv[3]).write_bytes(protect(Path(sys.argv[1]).read_bytes(), sys.argv[2]))
