# SFABLX.DLL — Blox 1.00 for DOS (Soft Arts)

The three DOS releases are rebuilt byte for byte from one set of C sources (`SRC/`).

| target | archive | size | SHA-256 | `cmp -s` |
|---|---|---|---|---|
| `wg3` (Worldgroup 3 DOS) | `Blox - SFABLX 1.00 DOS [497810].zip` | 35,332 | `3e0b3d5bea9570532be8af5a6f8b0e2c4676b120e846cc269bcceed714f8f249` | 0 |
| `wg12` (Worldgroup 1/2 DOS) | `Blox - SFABLX 1.00 DOS [aebe96].zip` | 34,586 | `6a59c33ae23270d82d59e769715d02569cf77f5ca202d8f17f1e97dcae4c7487` | 0 |
| `mbbs` (The Major BBS 6.25) | `Blox - SFABLX 1.00 DOS [6a9cdd].zip` | 34,458 | `487234dfa9da57ce594c845ead826c46e3aba0de94437279cefcef2c3a6794af` | 0 |

    python3 build.py [wg3] [wg12] [mbbs]     clean rebuild + cmp (default: all; exit 0 = all identical)
    python3 compare.py [wg3] [wg12] [mbbs]   sizes, hashes, and every segment and relocation
    python3 tools/fdiff.py wg3 [_NAME]       differing instructions per function (none when identical)

`build.py` deletes `build/<target>/work` and the old DLL first and takes the reference DLL out of the vendor's
archive (`SFABLX.ZIP` inside it) for every build. Output: `build/<target>/SFABLX.DLL` and `.MAP`. The DLL is what
TLINK wrote; nothing is patched afterwards. The builds were only compared, not run on a BBS.

## Toolchain

| | wg3 | wg12 | mbbs |
|---|---|---|---|
| compiler | Borland C++ 5.0 | Borland C++ 4.52 | Borland C++ 3.1 |
| linker | TLINK 7.1 | TLINK 7.00 (writes 6.1) | TLINK 5.1 |
| extender | Phar Lap 286 SDK 3.1: FPDMY, PHAPI | the same + its C0PHDLL.OBJ | the same + its C0PHDLL.OBJ (BC3) |
| host SDK | Worldgroup 3.00: headers, .DEF through IMPLIB | Worldgroup 1/2: headers, GALIMP, GSBLIMP | Major BBS 6.2: headers, GALIMP, GSBLIMP |
| start-up | **reconstructed `C0WGDLL.OBJ`** (TASM 4.0) | as shipped | as shipped |

Compiler options (all, from the SDKs): `-2 -P-c -d -mh! -h -Tt -K -c -Ob -Oe -Os -k- -Ol -Op`, warnings (mbbs also
`-O`). wg3 adds `-DGCDOS -DGCDOSP -DPACSOFT -DTSC_C`; the others `-DTSC_C -DPHARLAP`; mbbs also `-DMBBS6` (ours).
Linker: `/m /n /s /Twd`.

**Start-up object.** The start-up object that Galacticomm shipped for BC 5 (`bc5\lib\c0phdll.obj`) has not been
found. The wg3 build uses the reconstruction made for other WG 3.00 DOS modules,
`dedos/research/dos-gsbl-wg3/src96/c0wgdll.asm`. It is assembly, but it stands in for a file of the SDK; it is not
game code, and it fills only code segment 1, 0000-0146, and start-up data. `build.py` checks the hash of its source,
adds an empty FARORDER segment and the public name BCC286_EXE to a staged copy, and checks the hash of the object.
wg12 and mbbs need none of this.

**Library.** The vendor's common units are put in a library (`SFALIB.LIB`, by TLIB) that is linked last. In mbbs
this is visible: the data of MATHH (segment 5) lies between the data of SFABLX.C and that of the common units.

## Sources

`SFABLX.C` is the whole game. The other units are the vendor's library, in the order of `LIBRARY` in `build.py`,
which is the order in the DLL; most are shared with `sea-battle-dos` and `video-poker-dos`, NEWFILE and AUDLINE are
new here. `HOST.H` has the host interface: the sources use the WG3 names and it maps them to the Btrieve routines of
the older hosts. Other differences:

- `SFABLX.H`: the names of the colors, see below
- `NEWFILE.C`: the size of the file comes from `fndfile()` in WG3, from `filelength()` in the others
- `REGCHECK.C`: WG3 works on a copy of the registration number; the Major BBS version does not look up the version
  text in the .MDF file
- `HOST.H`: the host name that is part of the registration text

The names of functions, variables and fields that the DLL does not export are ours. No assembly, `__emit__` or
pragmas and no byte tables in the C code.

One construct is a guess: in `blx_stsrou()` the CYCLE case has its own `dfsthn(); return;`. Borland C++ 3.1 leaves an
extra jump there that a plain `break` does not give; a `default:` with the same two statements gives it too.

Worth knowing about the released DLLs (all kept):

- The WG3 version shows other colors. Its table was compiled with the names of `<conio.h>`, where red is 4 and blue
  1, but the numbers are sent as ANSI colors, where it is the other way round.
- `color_text()` stores the background into the field of the foreground color, so the check for "color already set"
  does not work as meant.
- The version text in the DLL is 1.01, not 1.00 as the archives are named.
- `new_data_file()` leaves the .VIR file open when it succeeds.

Registration codes and the values of `.MSG` options are not in the sources or in this file. `SRC/REGCHECK.C` holds
the vendor's check itself, as the DLL does.
