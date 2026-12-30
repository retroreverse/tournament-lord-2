# T-LORD 2 (`RTSLORD2.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | T-LORD 2 |
| **DLL / Binary ID(s)** | `RTSLORD2.DLL` |
| **Version(s)** | 1.26 (DOS & NT) |
| **DOS Platform** | Yes (BC++ 4.52 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32) |
| **DOS Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **NT Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **Humanization** | Full |
| **Source Unification** | Unified `src/` with `#ifdef GCWINNT` (5 merged files, 0 DOS-only, 0 NT-only) |
| **Support Utilities** | None |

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

- **Corrupted string literals (lazy search-and-replace of `long`/`short`):**
  - `RTSLORD2.C`: `"\n  `2You talk so LONG the press gets bored and"`
  - `RTSLORD2.C`: `"  head, as LONG as I have a breath in me"`
- **Preserved original bugs / `(sic)` quirks:**
  - `RTSLORD.C`: /* (sic) counts records copied, never read; written volatile only so the compiler keeps the counter the original code increments */
  - `RTSLORD.C`: /* (sic) BCC32 exits nested scopes to this shared tail; an inner break cannot reach it without extra control flow (repair). */
  - `RTSLORD.C`: /* records copied; never read (sic) */
  - `RTSLORD.C`: /* Tests whether a file exists by opening it for reading. Returns 1 when it can be opened, 0 when it cannot. (sic) The file pointer is close
  - `RTSLORD.C`: /* Tests whether a file exists by opening it for reading. Returns 1 when it can be opened, 0 when it cannot. (sic) The file pointer is close
  - `RTSLORD.C`: /* Formats a number with a comma between each group of three digits (1234567 becomes 1,234,567). The digits are taken from the end of the de
- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Build and check:*
    - No separate data units: variables are typed C in `RTSLORD.C`; literals are in the functions using them.
    - Registration logic is ordinary C in `RTSLORD2.C`. No code is printed by the build or listed here.


## Release Notes (Patched / Dual-Platform)

See [`RELEASE_NOTES.md`](./RELEASE_NOTES.md) for the full sysop changelog, bug fixes, and DOS/NT design choices.
- **Uppercase `SHORT`/`LONG` String-Literal Corruptions:** Fixed `"SHORT Sword"` → `"Short Sword"`, `"LONG Sword"` → `"Long Sword"`, and dialogue strings across 4 files.
- **Remaining `SHORT` Straggler:** Fixed `"her hair is too SHORT."` → `"her hair is too short."` in `RTSLORD3.C`.
- **Uppercase `DOUBLE` Weapon String (`S13`):** Fixed `"DOUBLE Bladed Sword"` → `"Double Bladed Sword"` in `src/RTSLORD2.C`.
