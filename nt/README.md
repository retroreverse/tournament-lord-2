# T-LORD 2 1.26 for Worldgroup NT (RTSLORD2.DLL): whole-DLL rebuild

C source that rebuilds the shipped `RTSLORD2.DLL` (229,376 bytes) byte for byte:
SHA-256 `dacd5f25fef680f123686248cfcccec5bddff10f89e2762247dfc188c855d32c`.

    python3 -B build.py      # clean rebuild, then compare (exit 0 = identical)
    python3 -B compare.py    # compare only, against a fresh extraction of the zip

`build.py` deletes `build/` first. The result is `build/RTSLORD2.DLL`.

## Toolchain

- Borland C++ 5.0 `BCC32`: `-c -P- -w- -DGCWINNT -DSTATIC= -3 -Od -k- -a4 -d -K`
- `TLINK32` 1.6.72: `-V3.10 -Tpd -ap -m`; `C0D32.OBJ`, the three objects, then
  `CW32MTI.LIB`, `IMPORT32.LIB`, `wgserver.lib`, `galgsbl.lib`
- Wine with its own prefix, `.wine/`. libfaketime holds the clock at
  1997-02-23 16:36:16 for the link, so TLINK32 itself writes the original PE time.
  Nothing is changed after the link.
- Toolchain, SDK and archive locations are in `config.py`; each can be overridden
  with an environment variable.

TLINK32 records its output name inside the DLL. The original says `rtslord.DLL`, so
the author linked under the first game's name and renamed the file; the build links
`build/rtslord.DLL` and copies it unchanged to `RTSLORD2.DLL`.

`build/LINK.LOG` contains a Wine "division by zero" line. It also appears in the first
game's build log; the link returns 0 and its output is identical to the original.

## Differences from T-LORD 1.26 NT (RTSLORD.DLL)

The source came from `reconstructions/lord-nt-decomp/build/whole-dll`. Code changes:

1. `LORD_INSTANCE` (`LORD.H`) is `"2"` instead of `""`. It fills the `%s` of 96
   file names and greetings: `RTSLORD2\...`, `RTSLORD2.MDF`, `rtslord2.mcv`, `T-LORD2`.
2. The exported start-up routine is `_init__rtslord2` instead of `_init__rtslord`.
3. `check_activation_code` no longer tries the 4-node license code.
4. `intro_menu_command` no longer shows the "04 NODE" status. The block is still in
   the DLL behind an unconditional jump (`FOUR_NODE_LICENSE` is 0).

The link time also differs (1997-02-23 16:36:16). Everything else in the two DLLs that
differs is an address or literal offset moved by these changes. Two texts still name
`RTSLORD\` without the suffix, as in the original: the daily log restart in
`RTSLORD2.C` writes to the first game's `RTSLORD\LOGNOW.TXT`, and one error message.

The function names, field names and comments are the reconstruction's, not the author's.
`pad_colored_text` and `pad_text_to_width` are named for what they do (pad text).
Offsets such as `ds5:...` in comments refer to the DOS edition.
