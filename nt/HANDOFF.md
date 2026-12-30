# Lunatix 5.3F NT (LUNATIX.DLL) — handoff

Status: **complete, byte-identical** (checked 2026-12-22).

## Build

```
cd reconstructions/lunatix-decomp/build/whole-dll-nt
python3 -B build_exact.py             # clean, compile, link with the faketime clock, verify
python3 -B build_exact.py --no-clock  # same without the clock; the PE time stamp will differ
python3 -B verify_exact.py            # compare the existing LUNATIX.DLL only
```

## Result

| | |
|---|---|
| Reference | `LUNATIX.DLL` in `Lunatix 5.3F NT [17433a].zip`, extracted to `reference/` |
| Built | `LUNATIX.DLL`, 188,416 bytes |
| SHA-256 (both) | `cf48e29ad792e20ed0ce9a79820da33ba97c8e65dd3c142ec5443b29c89d9be4` |
| `cmp -s` | exit 0 after a full clean rebuild with a new Wine prefix |
| Regions | header, CODE, DATA, .idata, .edata, .reloc: 0 differences each |

## Tools

- BCC32 "Borland C++ 5.0 for Win32", `research/nt-gsbl/toolchain/BC5`:
  `-c -3 -Od -a4 -K -d -k- -w-`, the same flags for all three units.
- TLINK32 1.6.72.0 from the same folder, with its `c0d32.obj`, `cw32mti.lib`, `import32.lib`, then
  `wgserver.lib`, `galgsbl.lib` from the Worldgroup NT SDK: `-V3.10 -Tpd -ap -m -s`.
  The BC50 folder's startup object is a different size and does not match.
- `libfaketime` starts the private Wine session at 1998-01-11 18:29:22, the time decoded from the
  reference header, so TLINK32 writes the stamp itself. `WINEPREFIX` is `faketime-prefix/` here; every
  `wineserver -k` is scoped to it. `winemenubuilder.exe` is disabled.
- The link output is named `lunatix.DLL`, because the export directory stores that spelling, and is then
  renamed to `LUNATIX.DLL`. No byte is changed after the link.
- BCC32 under Wine prints one "Unhandled division by zero" line in `UNITS.LOG`; it exits 0 with no
  compiler errors, and the objects are the ones that link to the exact file.

## Files

| File | Contents |
|---|---|
| `src/LUNATIX.C` | all global data, start-up, log-on, game rooms, combat, special screens |
| `src/LUNATIX2.C` | status, editor, configuration, IGM scripts, mail, text helpers |
| `src/LUNATIX3.C` | actions, weapon and armour names, maintenance, registration code |
| `src/lunatix.h`, `src/host.h` | game structures and prototypes; the Worldgroup declarations used |
| `src/EXPORTS.TXT` | the 144 exports in ordinal order; `LUNATIX.DEF` is generated from it |
| `config.py`, `borland.py`, `check_source.py`, `verify_exact.py` | paths, tool runner, source rules, comparison |

`check_source.py` stops the build on any assembly token, `\x` runs, or hex byte initialisers. All data is
typed C. Some game texts repeat a CP437 glyph (hearts, blocks) and write it as octal character escapes, for
example `\376\376\376`, as the DOS build does.

Global and field names were chosen from how the code uses them; they are not the author's names.

## Placeholder names

A renaming pass on 2026-12-22 replaced the placeholders. Counts are references in `src/`; only identifiers changed.

| Placeholder | Before | After |
|---|---|---|
| `loc_N` locals (62 declarations, all in `LUNATIX.C`) | 389 | 0 |
| `unk_*`, `var_*`, `sub_*` | 0 | 0 |
| Numbered locals (`s0`-`s18`, `f0`-`f9`, `n0`-`n7`, `c1`, `c2`, `stat4`, `name1`, `len1` and similar) | 189 | 0 |
| `struct player` fields `word1`-`word4`, `phrase` | 55 | 0 |

The five fields are the answers that describe a player's room. They are now `room_shape`, `room_color`, `ceiling_thing`,
`room_adjective` and `pictured_person`, after the player editor's own help texts. `text1`-`text3` keep their names: they are
shared scratch buffers with no single use. `unused_*` marks members and variables that nothing uses but the layout needs.

## Differences from 5.3F DOS

- Three units instead of the DOS module set, 32-bit `int`. Many DOS `int` fields, parameters and return
  values are `short` in NT; `struct player` is 0x204 bytes and `struct script` 0x154.
- Host data comes from `WGSERVER.EXE` through `__import`; `GALGSBL.dll` supplies the `btu` calls.
- `user[n].flags |= INJOIP` became `target_user = usroff(n); target_user->flags |= INJOIP`.
- A third message file, `cwdtitle.mcv`: `showtitle` picks a random title from it, `lunsd` closes it.
- The parameters of the two registration checks changed: (3,2,10) and (4,3,20) became (2,4,15) and (3,5,17).
- `newcode` makes four random `0`/`1` characters in a local buffer.
- `saystuff` has an extra block that shows speech to an online holder of the sysop key.
- `reload` also seeks the scan position; `addonline` uses `stzcpy` and `spr`; `movmem` became `memmove`.

## What the exact match depends on

- **Register choice.** BCC32 weighs each address and local by nesting depth, and stops placing locals in
  registers after a number of candidates. `if/else` against early return, `goto` against `else`, and a
  dead initialiser all change the code. Keep the control flow as written. `(void)room;` in `direct` exists
  for this reason only.
- **String pool.** `-d` merges strings. `"\0"` and `""` are pooled differently, so both spellings matter,
  as do the explicit trailing `\0` in `"Mr. Nobody\0"`, ``"%s`7`h\n\0"`` and `"%s\0"`.
- **Order.** The order of the globals in `LUNATIX.C` is the DATA/BSS layout. `unused_count`,
  `unused_text` and `unused_file` are never referenced but must stay.

## Not done

- The DLL was not loaded in a Worldgroup server; the check is the byte comparison.
- The Tier-3 pass modified only this tree and the WG3 build tree; nothing was committed or pushed.

## Tier-3 Paladine polish (2026-12-22)

- Placeholders: **0** in game C and headers. The exported `pad` function is the real text-padding helper; `text1`-`text3` and documented `unused_*` storage remain intentional.
- `goto`: **55 -> 45**, with **45** inline `(sic)` explanations. Player/mail maintenance, color-tail trimming and the IGM command loop now use structured `do`/`while` loops. Every retained replacement matches the OMF code, data, fixup and symbol records, and the final linked DLL matches the reference in full. `polish-trials.json` records the tested alternatives. Borland's OMF dependency COMENT records contain file modification times, so raw object-file comparison alone incorrectly rejects equivalent source edits; code, data, fixups and symbols must be compared separately. The final DLL comparison excludes nothing.
- BCC32's `for (;;)` loop forms and duplicated prompt/return tails changed emitted code. The accepted `do` forms preserve the original entry/back-edge layout and register choices. Remaining shared epilogues and state-entry jumps are explained inline. WG3 accepts different structured forms; the source control flow must remain platform-specific.
- All **149/149** functions have a purpose comment ending in their original absolute address. `original_addresses.json` preserves the addresses from the original exact link map (preferred image base plus CODE RVA plus map offset), independently of regenerated build output.
- All **86** members of the five game structs have hex offset comments. `layout_expected.json` records them; `layout_check.c` checks every offset and all five sizes with BCC32 5.0 under `-a4`. NT sizes: player **0x204**, script **0x154**, letter **0x076**, onrec **0x078**, sortrec **0x008**. These are not the byte-packed DOS layouts.
- Explicit string terminators, unused layout storage, dead stores and the register-weighting cast carry `(sic)` explanations. No registration tables or private codes were added to documentation.

### Verification gap closed

The earlier source guard covered assembly and raw byte representations only. It did not reject placeholder regressions, undocumented functions, incorrect member annotations or unexplained jumps. `check_source.py` now runs the token-aware `audit_polish.check()` on every build. The audit covers one-line functions, ignores identifiers inside strings/comments, checks addresses against the preserved ledger and checks member coverage in both directions. Five regression tests include deliberate mutations of each audit class. Full verification additionally checks all addresses against the rebuilt link map, compiles the layout assertions, and checks the exact output size and SHA-256.

```
python3 -B -m unittest test_audit_polish.py
python3 -B audit_polish.py --full
```

Clean rebuild, `verify_exact.py`, `cmp -s`, source audit, all five regression tests and compiler layout assertions: **PASS**. Output: **188,416 bytes**, SHA-256 **cf48e29ad792e20ed0ce9a79820da33ba97c8e65dd3c142ec5443b29c89d9be4**. The final verification transcript is `polish-final.log`.

No pre-existing stale backup files were found. Temporary experiment sources, logs, baseline snapshots and the OMF probe output created by the polish pass were removed; the build tools, references and permanent audit inputs remain. No commits or pushes were made.
