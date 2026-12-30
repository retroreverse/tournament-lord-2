# Release Notes — Tournament LORD II v1.0-fixed (DOS + NT)

## What's Fixed / New in This Release

- **Remaining `SHORT` Straggler:** Fixed `"her hair is too SHORT."` → `"her hair is too short."` in `RTSLORD3.C`.
- **Uppercase `SHORT`/`LONG` String-Literal Corruptions:** Fixed `"SHORT Sword"` → `"Short Sword"`, `"LONG Sword"` → `"Long Sword"`, and dialogue strings across 4 files.

## DOS vs NT Behavioral & Compatibility Choices

- Unified DOS and NT sources into shared `src/` with `#ifdef GCWINNT`; frozen `byte-exact` tag preserves the original binaries.

## Sysop Installation

1. Back up your existing module `.DLL`, `.MSG`/`.MCV`, and `.DAT` files.
2. Unzip the matching release package (`*-dos.zip` for MajorBBS 6.2 / Worldgroup 2 DOS, or `*-nt.zip` for Worldgroup 3.x NT) into your BBS server directory.
3. Run `CNF` / Worldgroup Configuration to verify module options and restart the BBS.
4. To reproduce the original unmodified shipping binary, check out the frozen `byte-exact` tag/branch in this Git repository.
- **Uppercase `DOUBLE` Weapon String (`S13`):** Fixed `"DOUBLE Bladed Sword"` → `"Double Bladed Sword"` in `src/RTSLORD2.C`.
