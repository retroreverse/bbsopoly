# BBSopoly, 1994-09-19 (The Major BBS 6 DOS) / bbsopoly-dos: HANDOFF (2026-12-23)

**Status: byte-identical.** `TTIPOL.DLL` is TLINK's own output, 79,514 bytes, `cmp -s` exit 0. No post-link step.
SHA-256, built and released: `49b73b40338e2169d46f32c6e1d1b7905e22d477034bf4088dd91f7ecdef668c`.

    python3 build.py        # deletes obj/, ref/ and the DLL, rebuilds everything, compares; exit 0 = identical
    python3 compare.py      # whole file against a fresh extraction, then segment by segment

- Archive (only read): `2 Modules/Games/BBSopoly/BBSopoly - TTIPOL unknown (1994-09-19) DOS.zip`. Its files are Shrunk
  (method 1), which Python cannot unpack; `prepare.py` calls `unzip`.

## Files

- `SRC/TTIPOL.C`, `SRC/BBSOPOLY.H`, `SRC/TTIPOL.DEF`: the game, in C, no inline assembly.
- `SRC/LICENSE.H`: the activation check, included by `TTIPOL.C`. **Do not publish or commit it.** The same goes for
  `TTIPOL.DLL`, `ref/` and `obj/` (vendor files).
- `prepare.py` (staging), `dos.py` (DOSBox runner), `ne.py` (NE reader). `obj/` holds the last build and the link map.

The message numbers (`TTIPOL.H`) come from the release's `TTIPOL.MSG`, through the SDK's `BBSMSX`.

## Toolchain

All vendor tools, run in DOSBox Staging from the read-only kit `research/point-patches-fromtag/work/td/build/drive`.

| | |
|---|---|
| Compiler | Borland C++ 3.1 `BCC.EXE` (`87c6dfbad817`), options of the SDK's `MAKDLL.CFG` (`prepare.py`, `CFG`) |
| Linker | TLINK 5.1 (`ab8b8b96c1bd`), `/Twd /s /n` |
| Start-up objects | Phar Lap 286 `C0PHDLL.OBJ` (`6a22aed8ab93`) and `FPDMY.OBJ` (`a06d4598b309`) |
| Libraries | Phar Lap `PHAPI.LIB` (`9a3858381611`); Borland `MATHH.LIB` (`fae02b7eb7b9`); Major BBS 6.2 `GALIMP.LIB` (`f2dbdf67b221`), `GSBLIMP.LIB` (`b2d1d7eba42b`) |
| SDK | The Major BBS 6.2 headers and `BBSMSX.EXE` (`dec916da1c16`) |

Flags: `-2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -Ob -Oe -Os -k- -Ol -Op`, plus warning switches and `-g255`.
`FPDMY` and `MATHH` are needed: without them segments 1, 4 and 5 differ. Other Borland versions were not tried.

## What is certain and what is not

The match proves code and data, not names, comments, layout or the split into files. Some spellings only follow the
compiler, for example the order of `x, y, place` in `draw_piece()` and one test per line in `none_mortgaged()`.

## Found in the original, and kept (marked "Original:" in the source)

- `none_mortgaged` tests spaces 7 and 8 instead of 8 and 9; `clear_group` counts space 8 twice and never 9.
- A Get Out Of Jail card of the Community Chest goes back into the Chance deck.
- A bankrupt player's houses: `clear_group` gets the player and an index instead of the space and the player.
- `offer_trade` compares the user's game with itself, so a player in another game is not refused.
- `charge` uses a player's number as a channel number.
- One command lets player number 9 through its range check; a Chance card's log line names the wrong space; `HELP SCAN
  ALL` is never reached; the RIP "sell all" button does not pass the name of the space.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, apart from scratch files. Nothing committed.
