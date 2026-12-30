# BMEDIT, DARKAD, INFCTMAP, LUNOPTS: byte-exact source reconstruction

All four programs rebuild from source, byte for byte.

| File | Size | SHA-256 (rebuilt = reference) | `cmp -s` |
|---|---:|---|---|
| `BMEDIT.EXE` | 68,286 | `122d6ebafb7052bfd1b89a0fd181899ca16964fb829bb2febe18d47c53e88ea3` | exit 0 |
| `DARKAD.EXE` | 37,900 | `da02c0b9022293c4bb422c2dfd305d55eab56c7448841a70ddebf90fc7e293c1` | exit 0 |
| `INFCTMAP.EXE` | 217,184 | `3e85b5322e93e61bd473789054a9a601beffb3eda04b3d5c6709842558d63c8f` | exit 0 |
| `LUNOPTS.EXE` | 39,804 | `0a7bd025123773dcf5ff6b00c9381dfac33c93caaefcdc0f5f059ff689e304fc` | exit 0 |

Checked on 2026-12-24 with `build.py`, against fresh `7z` extractions. The build
also passes from a copy of this directory in another location, and it exits 1
when one letter of a source string is changed.

> **Do not publish or commit this directory.** It holds commercial compilers and
> vendor libraries. `reconstructions/` is git-ignored. Nothing was committed or
> pushed, and the reference archives were only read.

## Read this first

1. **DARKAD is not vendor code.** It is an advert for a pirate BBS that someone
   added to one repack of BladeMaster (`[BMASTER0]`). It is in no other BladeMaster
   archive I looked at. It was rebuilt because the brief names it, but the
   brief also says "original-vendor non-cracked archives only", and this file
   exists only in a repack.
2. **LUNOPTS and DARKAD are written in BASIC**, not C, Pascal or ASM. They are
   QuickBASIC 4.5 programs, so BASIC is their genuine source language.
3. **DARKAD has a step after linking.** The original was run through an EXE
   protector. `tools/protect.py` does the same job: it compresses and encrypts the
   whole linked EXE and adds the loader assembled from `PROTECT.S`. It does not
   patch bytes and never reads the reference. If your "no post-link" rule covers
   packers too, DARKAD does not meet it. Without this step it cannot match.
4. **Some libraries are linked as the vendor's binaries**, as the original
   developers did: the Borland and QuickBASIC run-times, Galacticomm's
   `LGCOMM.LIB`, and Sequiter's `W4ASM.OBJ` (169 bytes of code; no source found).

## Rebuild

    python3 build.py                    # all four; exit 0 only if all are identical
    python3 build.py infctmap lunopts   # some of them
    python3 build.py --keep DIR         # also keep the rebuilt EXEs

It takes about 35 seconds. It needs `python3`, `dosbox-staging` (0.83.1 here), `7z`,
`cmp`, and for DARKAD `as`, `ld` and `nm`. The compilers are in `toolchain/`. Set
`ARCHIVES` if the reference folder moves.

## Reference archives

Under `~/Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/`:

| Target | Archive | Archive SHA-256 |
|---|---|---|
| BMEDIT | `BladeMaster/BladeMaster - LOGBM 3.21 DOS.zip` | `2f44a288ee641f4b1cf979daeb0a5a50cc242ca11c3b0bef3382d631ca78394c` |
| DARKAD | `BladeMaster/BladeMaster unknown (1996-03-15) DOS [BMASTER0].zip` | `ca89a7f83f6c55b8bb1cc99456a4ea1e6189a5d4f673abf03a14226255311db3` |
| INFCTMAP | `Cybertank/Cybertank 1.0 DOS [7999a8].zip` | `7999a8e435c1a67d09e0a5db8a7cf609ddc021f586c88daa13f3d585c8bf24d4` |
| LUNOPTS | `Lunatix/Lunatix 5.3F DOS [ce160f].zip` | `ce160fb46258d03a7abe9bca905413077fc52fd6314f745efdb31dcc8007d211` |

Other versions of BMEDIT (90,380 bytes), LUNOPTS (39,770) and INFCTMAP (69,632)
exist in those folders. They are different builds and were not attempted.

## Compilers and flags

| Target | Compile | Link |
|---|---|---|
| BMEDIT | BC++ 3.1 `-c -ml -1 -O -Z -d -K -w-` | TLINK 5.1 `/m /s /c`: `C0L BMEDIT BMDATE BMBTR`, `CL` |
| INFCTMAP | BC++ 3.1 `-c -ml -O -Z -G -w-` | TLINK 5.1 `/m /s`: `C0L INFCTMAP`, `LGCOMM CL W4BC C4BASE MATHL EMU` |
| - CodeBase | `-c -w- -mh -1 -O -K -Oe -Op -Ob -Ol -d -k-` | TLIB 3.02 into `C4BASE.LIB` |
| - CodeScreens | `-c -w- -DTURBO -ml -G -O -Z` | TLIB into `W4BC.LIB` |
| LUNOPTS | BC 4.50 `/X/O/T/C:512` | LINK `/EX`, `BCOM45.LIB` |
| DARKAD | BC 4.50 `/O/T/C:512` | LINK `/EX`, `BCOM45.LIB`, then `protect.py` |

- **Library order matters** for INFCTMAP, and it is linked without `/c`, because
  `LGCOMM.LIB` exports some names in upper case only.
- **`CL.LIB` is rebuilt for 128 open files** in BMEDIT and INFCTMAP. Borland's own
  `FILES.C` and `FILES2.C` are recompiled with `_NFILE_`=128 and put back with
  `TLIB -+FILES -+FILES2`.
- **BC 4.50 leaves filler bytes that depend on the DOS environment size**, so
  `build.py` sets the environment exactly (`BLASTER`, `PATH`, and `X` for DARKAD).

## Sources

| Path | What it is |
|---|---|
| `blademaster/bmedit/*.C` | BMEDIT, reconstructed C (3 modules) |
| `blademaster/darkad/DARKAD.BAS`, `PROTECT.S` | the program; the protector's loader in assembler |
| `cybertank/INFCTMAP.C` | the map editor itself, reconstructed C (25 functions, 7,831 bytes of code) |
| `cybertank/codebase50/` | Sequiter CodeBase 5.0, vendor source with the edits below |
| `cybertank/codescreens/` | Sequiter CodeScreens, vendor source with one edit |
| `cybertank/galacticomm/` | `LGCOMM.LIB` and `BTVSTF.H` from the MajorBBS 6.12 Dev Kit |
| `lunatix/LUNOPTS.BAS` | the program |

**The `.BAS` files are in QuickBASIC's own binary save format**, written by the
QB 4.5 editor. The `.TXT` beside each is the readable copy. Compiled as text,
DARKAD differs in one filler byte. LUNOPTS gives the same code and strings, but its
data sits 4 bytes lower, so the build uses the binary files. In `LUNOPTS.BAS` two `DECLARE`
lines were moved to the top of the file after saving.
`tools/authoring/` records how this was done. Those scripts rely on helpers that
are not included, and the build does not use them.

There are no `db`, `__emit__` or inline-assembler blobs in the C sources.
`PROTECT.S` has five single `.byte` junk values that the original never executes,
one zero terminator, and its text messages.

### Vendor source edits

The binary shows that the original developer changed the vendor code. These are the
only differences from the vendor files:

| File | Change |
|---|---|
| `codebase50/D4ALL.H` | `S4DEBUG`, `S4ERROR_HOOK` and `S4SINGLE` switched on |
| `codebase50/E4ERROR.C` | `e4hook()` calls Galacticomm's `catastro()` |
| `codebase50/F4FILE.C` | a leftover `e4severe( e4parm, "after read" )` in `file4read_all` |
| `codescreens/U4ERROR.C` | `write( 1, ...` instead of `write( 0, ...` (may be a different vendor release instead) |

`F4FILE` is also last in the library rather than in alphabetical order, as if it had been
replaced later.

## What is inferred

- Names, comments and layout in the reconstructed sources are mine. The binaries
  have no symbols. Matching bytes prove the code, not the original wording.
  Many local variables in `BMEDIT.C` still have placeholder names (`v_8`, `r3`).
- `INFCTMAP.C` declares `unused` (2 bytes) and `spare` (8 bytes). The space is in
  the binary, but nothing refers to it, so the real names and types are unknown.
- The build removes ten stdio modules (`FOPEN` to `FILES2`) from the 6.12
  `LGCOMM.LIB`. The original link did not use them. The developer probably had
  another edition of that library, which I did not find.

## Tool and library hashes

| File | SHA-256 |
|---|---|
| `toolchain/bc31/BIN/BCC.EXE` | `87c6dfbad817eeca31c069043f08063f7122663e51932ad089e6d1c563450d3b` |
| `toolchain/bc31/BIN/TLINK.EXE` | `ab8b8b96c1bde5ff6f56c8be2c3b928d21ead7430e72b01e3b22f1fa179ad006` |
| `toolchain/bc31/BIN/TLIB.EXE` | `619d266dd61294cc030b3d5e2a5765480394deee37bbc3f42d3739bd449c264c` |
| `toolchain/bc31/LIB/C0L.OBJ` | `1004f6318f4c0854fc84a02b1c954517dbde408d0d3cad76887764b0336a591a` |
| `toolchain/bc31/LIB/CL.LIB` | `57a3103f5df4d6965c0cb809f0b7cf209a1b8f63a13db87d2f4aadcacddd8124` |
| `toolchain/bc31/LIB/MATHL.LIB` | `e03133e8e79146d7249e41f67d695e230a9eae7e707e5af79ea110e3a703303c` |
| `toolchain/bc31/LIB/EMU.LIB` | `d5c8b31685c30fb351d23da2d3b22f6c7036e97889858bf86df9433385104ecc` |
| `toolchain/qb45/BC.EXE` | `de21556c94b588bfca06388a45f6e22362a7c9e153571f5a27c4f95b6740f5fa` |
| `toolchain/qb45/LINK.EXE` | `16732026983dcd5ec5fa5b17d55772190ada853dfb45f9b792e8c5f3417fdea6` |
| `toolchain/qb45/BCOM45.LIB` | `5b1c7a6fbb102e3e47acaa38349efa9bf1dae674e57f4d86d170e920086c8996` |
| `cybertank/galacticomm/LGCOMM.LIB` | `af13eb12570123581b16f49e59edba9482dd99955956108e771aa2592c30ea8e` |
| `cybertank/codescreens/W4ASM.OBJ` | `e632284d8d11b3a489509cf82e2dfe8c694bc7181c544ba2d1875e1fa21a7fc3` |

Where they came from:

- **BC++ 3.1**: the files needed, copied from `reconstructions/wg-cs-client/toolchain/bc31`.
- **QuickBASIC 4.5**: archive.org item `microsoft_quickbasic_4.5`.
- **CodeBase 5.0 and CodeScreens**: `discmaster.textfiles.com`, `07.iso`, folders
  `c/c162_2` and `c/c163`.
- **LGCOMM**: `4 Source Code & Development/MajorBBS/MajorBBS 6.12 Dev Kit.zip`
  in the local collection.
