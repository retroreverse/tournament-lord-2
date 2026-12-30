# T-LORD 2 (Tournament LORD, game 2) 1.26 DOS: HANDOFF (2026-12-22)

**Status: complete. The linked `RTSLORD2.DLL` is byte-identical to the original.**

## Build and check

    cd reconstructions/games/tlord2-dos
    python3 -I build.py      # deletes work/, compiles, links, compares; exit 0 only if identical

`build.py` reads the reference DLL straight from the distribution archive (read-only) and runs `cmp -s`.

## Version

- Module version 1.26 (`V1.26`), build date text `07/05/97`; archive member dated 1997-07-05 21:53.
- Reference: `RTSLORD2.DLL` in `2 Modules/Games/T-LORD 2/T-LORD 2 1.26 DOS.zip`.
- Major BBS 6.25 / Worldgroup 1.x-2.x, 16-bit NE, Phar Lap protected mode.
- The file is named `RTSLORD2.DLL`, but its NE module name, description and export are still the first
  game's (`RTSLORD`, `RTSLORD.DLL`, `_INIT__RTSLORD`). `SRC/RTSLORD.DEF` keeps that.

## Toolchain (all genuine, mounted read-only from `research/wg200-patches/`)

| Part | Used |
|---|---|
| Compiler | Borland C++ 4.52 `BCC`, with the Worldgroup 2.00 SDK's own `MAKDLL.CFG` options |
| Linker | `TLINK` 7.00, `/Twd /s /n` |
| Start-up | Phar Lap 286 `BC4\LIB\C0PHDLL.OBJ` (stock; not the WG3 `C0WGDLL.OBJ`) |
| Libraries | Phar Lap `BC3\LIB\PHAPI.LIB`; Worldgroup 2.00 `GALIMP.LIB`, `GSBLIMP.LIB` |
| Host | headless `dosbox-staging` |

`build.py` drops the SDK's `-n` output path and adds `-g0`, which only lifts the SDK's stop-after-one-warning
limit. The 24 compiler warnings (6 + 16 + 2) are expected. TLINK prints none. There is no post-link step.

## Result

- `cmp -s` exit 0; 360,085 bytes; SHA-256 of original and built:
  `5c469930074c0e4288664317575b58339dde0610c90262d5a78824587d075f2b`
- Header and NE tables: 0 of 512 bytes differ.

| Seg | Object | Kind | Bytes | Data diff | Relocs | Reloc diff |
|---|---|---|---|---|---|---|
| 1 | C0PHDLL | code | 424 | 0 | 12 | 0 |
| 2 | RTSLORD | code | 62,906 | 0 | 2,815 | 0 |
| 3 | RTSLORD2 | code | 64,323 | 0 | 4,471 | 0 |
| 4 | RTSLORD3 | code | 45,060 | 0 | 3,170 | 0 |
| 5 | RTSLORD | data | 53,819 | 0 | 7 | 0 |
| 6 | RTSLORD2 | data | 25,093 | 0 | 0 | 0 |
| 7 | RTSLORD3 | data | 19,090 | 0 | 0 | 0 |
| 8 | C0PHDLL | data | 149 | 0 | 0 | 0 |
| 9 | C0PHDLL | stack | 0 | 0 | 0 | 0 |

## Where the source comes from

The source is the byte-exact T-LORD 1.26 (`reconstructions/forgejo-byte-exact/Tournament-Lord`, `SRC` with
its `build/whole-dll/names.py` renames applied). That tree was only read. The one code difference between the
two games is the game number, now `#define GAME_NO "2"` in `SRC/LORD.H` (the first game has `""`):

- It fills the `%s` in 92 file names and greetings (`"RTSLORD%s\\PLAYER.DAT"`, `"T-LORD%s ..."`): 57 in
  `RTSLORD.C`, 22 in `RTSLORD2.C`, 13 in `RTSLORD3.C`.
- `check_activation_code` tests `GAME_NO == ""`, a comparison of literal addresses. In game 1 the compiler
  merges the two literals and the test holds; here it is always false, so the second generator is never tried.
- Two `LOGNOW.TXT` paths and the `PLAYER.DAT` access error in `RTSLORD2.C`, and the `RTSLORD` name
  checks in `RTSLORD.C` say plain `RTSLORD`, without the number, in the original as well. They are kept.
  Side effect in the original: resetting game 2 writes the new log heading into the first game's
  `RTSLORD\LOGNOW.TXT`.

## Source rules checked

- No `asm`, `__emit__` or `#pragma` in `SRC`. No byte runs of 3 or more: the only hex escape is `\x1b` (ANSI ESC).
- No separate data units: variables are typed C in `RTSLORD.C`; literals are in the functions using them.
- Registration logic is ordinary C in `RTSLORD2.C`. No code is printed by the build or listed here.

## Notes

- Files: `SRC/` (3 C, 2 H, DEF), `build.py`, `tools/ne.py` (NE reader for the report), `RTSLORD2.DLL`,
  `RTSLORD2.MAP`, `work/` (regenerated each run; holds the extracted reference as `ORIG.DLL`).
- Not run on a live BBS. The NT edition was not built. Nothing committed.
