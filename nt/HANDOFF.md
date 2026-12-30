# games/blox-nt: HANDOFF (2026-12-23)

Blox, SFABLX 1.00 for Worldgroup NT (`SFABLX.DLL`, Soft Arts).

**Status: byte-identical.** `out/SFABLX.DLL` is TLINK32's own output, 32,768 bytes, `cmp -s` exit 0.
SHA-256, built and released: `63efe854e64ab1c44ecce9b719e169da138e721fa9d95c5283f843727c382e78`.

    python3 build.py             # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py -r        # whole file against a fresh extraction, then section by section
    python3 -B tools/fdiff.py    # function by function, addresses masked

The reference is in `SFABLX.Z` (InstallShield 3) of `Blox - SFABLX 1.00 NT.zip`; `tools/iszextract.py` unpacks it.

## Files

- `src/SFABLX.C`: the whole game. The other 19 units are the vendor's library.
- `SFABLXM.H` (message numbers) is generated in `obj/` from the archive's `SFABLX.MSG`.
- `vendor/`: Worldgroup headers and import libraries, the same as in `../video-poker-nt`.
- **Do not publish** `REGCHECK.C` (it has the vendor's hash constant), `ref/`, `obj/` or `out/`.

## Toolchain

Borland C++ 5.0, files of February 1996, under Wine, as for Video Poker NT. `build.py` checks the hashes.

- `BCC32 -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT`, and `-d` for the library only.
- `TLIB /C` makes `SFALIB.LIB`.
- `TLINK32 1.6.71 -V3.10 -Tpd -ap -m`: `C0D32 SFABLX`, then `CW32MTI SFALIB IMPORT32 wgserver galgsbl`, with `SFABLX.DEF`.
- libfaketime holds 1999-04-02 11:53:36 (UTC), also the time of the DLL in `SFABLX.Z`. TimeDateStamp `5eb22682` is
  Borland's: DOS date in the low word, DOS time in the high word. Tools that read it as Unix time show 2020.
- Wine: prefix `.wine/` here, `winemenubuilder.exe=d`; `wineserver -k` runs only with that prefix.

## Differences from the DOS source (`../blox-dos/SRC`)

The rules, texts, keys and message numbers are the same. What differs:

- Version text `1.00` (DOS: `1.01`). Host name in the registration text: `WG3NT` (DOS: `WG3D`, `WG12`, `MBBS`).
- **The clock.** DOS hangs `blx_timer()` on the host's `rtihdlr()`. NT has a thread of its own: `start_thread()` makes
  it, `timer_thread()` calls `blx_timer()` and sleeps 55 ms, `blx_finrou()` ends it with `TerminateThread()`. There is no
  lock between it and the server's thread, though both use `game`, `gamechan` and `sequence`.
- **Trace left in.** `blx_timer()` calls `log_line("blxrti(): !","BLOX.LOG","",1)` at every tick. By the code this is
  meant to append a line to `BLOX.LOG` 18 times a second, for as long as the server runs, unless `fndfile()` finds a file
  for the empty name. Not tested on a server.
- New lines in the audit trail: `MODULE HANDLE`, `THREAD STARTED`, `THEAD STOPPED` (sic).
- `new_data_file()` takes the empty file from `GCVIRDAT\SFABLX.VIR`, not from the current directory.
- `int` is 32 bits and structures are aligned: a channel takes 316 bytes, a shape 12. The dates and times of the high
  scores and the bits of shapes stayed 16 bits. The high score record is 504 bytes (DOS: 506).
- After "clear the high scores" the Sysop's menu prompt is always shown.
- Colors: as in the WG3 DOS version, red and blue are exchanged (names of `<conio.h>`).
- Library: `DATETIME.C` and `LOGLINE.C` are new, `AUDLINE.C` has an audit file of its own (never opened), `KEYS.C` has
  `check_key()`. `short` instead of `int` in `ROTATE.C`, `SHA.C`, `VSPR2.C` and `readline()`; `char saved` in `ansirstrxf()`.
- Same logic, other form, because BCC32 compiles the forms differently: `move_scores()`, `shift_row()`, `go_to_cell()`,
  `show_next()`, `draw_shape()`, `erase_shape()`, `send_color()`, the order of the cases in `blx_sttrou()`.

## Limits

- The match proves code and data, not names, comments or layout. Names are ours, except the exported one.
- The DLL was not run on a BBS.
- `src/` has no assembler and no `#pragma`. The only row of hex numbers is the published SHA-1 start values.
- Nothing outside this directory was changed; nothing was committed.
