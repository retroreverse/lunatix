# Lunatix (`LUNATIX.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Lunatix |
| **DLL / Binary ID(s)** | `LUNATIX.DLL` |
| **Version(s)** | MBBS 6.x |
| **DOS Platform** | Yes (BC++ 4.52 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32) |
| **DOS Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **NT Byte-Exact** | Whole-DLL Exact (5.3F NT `LUNATIX.DLL`, `cmp -s` exit 0) |
| **Humanization** | Full (Paladine-polished) |
| **Source Unification** | Unified `src/` (`#ifdef GCWINNT`, 4 merged `LUNATIX*.C` files) + `dos-wg12/`, `dos-wg3/`, `nt-whole/` + `utils/lunopts/` |
| **Support Utilities** | `LUNOPTS.EXE` (byte-exact) |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Known Original Bugs & DOS/NT Divergences (For Future Light-Patch Pass)

> Kept verbatim in this repository to preserve byte-exactness (`cmp -s` exit 0). Planned for cleanup in a future light-patch branch.

- **Preserved original bugs / `(sic)` quirks:**
  - `LUNATIX.C`: /* (sic) Unused storage fixes the original global layout. */
  - `LUNATIX.C`: /* (sic) Unused storage fixes the original global layout. */
  - `LUNATIX.C`: /* (sic) Unused storage fixes the original global layout. */
  - `LUNATIX.C`: /* (sic) BCC shares this name-entry block; duplication changes emitted branches. */
  - `LUNATIX.C`: /* (sic) Explicit terminator preserves Borland string pooling. */
  - `LUNATIX.C`: /* (sic) Dead store preserves the original stack/code layout. */
- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Current verified totals:*
    - part01 and part03: symbol-coverage lines (externs used by the new functions) and one task line per new function were added to the verifiers. No comparison logic was removed or rela
    - part04: `build/part04/verify.py` is byte-identical to the pre-wave copy. `src/part04_map.json` gained the symbols, seven additional support helpers and the function entry. `STRING_
    - Same-segment call relaxation and local placement are modelled per shard; support/context helpers do not count as owned candidates. No TLINK run is part of any proof.
  - *Reference and baseline:*
    - `python3 -m unittest test_audit.py`: **5 tests PASS**. These cover macros versus game
    - Final SHA-256: `6eb0b8462b063cdfc3eccc9c23ce5842c0dc3877cf7cd5c07995d703813d6307`.
  - *Read this first:*
    - CodeBase 5.0 and CodeScreens**: `discmaster.textfiles.com`, `07.iso`, folders
    - LGCOMM**: `4 Source Code & Development/MajorBBS/MajorBBS 6.12 Dev Kit.zip`

## Version History (Git Tags)

- **`v1.2`:** Lunatix v1.2 (WG 1.x/2.0 DOS LUNATIX.DLL byte-exact)
- **`v3.0`:** Lunatix v3.0 (Unified DOS + NT #ifdef GCWINNT LUNATIX.DLL byte-exact)

## Preservation & Rights Disclaimer

I claim **no ownership, copyright, or rights of any kind** over this software or this reconstructed source code. All rights remain with the original author(s) and rights holder(s).

This full decompilation is shared solely for historical preservation, education, bug fixing, and keeping decades-old software running on modern systems where the original source code is no longer publicly available. With modern LLMs, anyone can already decompile legacy binaries like this on their own—by sharing the finished reconstruction, I hope to save others from repeating the exact same compute-heavy experiments, wasting time, money, and electricity, and driving up power and GPU prices for everyone else.

- **If you are the original rights holder and lost your source code:** You are completely free to take this reconstruction and make it your own.
- **If you are the original rights holder and do not want this code hosted here:** Please contact me and I will gladly remove the reconstructed source code right away. If removed, I will replace it with a deterministic decompiler and script pipeline so that anyone who already owns an original binary can regenerate the code locally without needing an LLM—avoiding the wasted power, money, time, and hardware/energy cost of repeating the work.
