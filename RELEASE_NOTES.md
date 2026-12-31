# BBSopoly (1994-09-19) — Worldgroup 3.x NT Port Release Notes

## Overview

This release provides a native 32-bit **Worldgroup 3.x NT** port of **BBSopoly** (`TTIPOL.DLL`, Tessier Technologies, 1994-09-19), built from the unified DOS + NT source tree using Borland C++ 5.0 (`BCC32` / `TLINK32`) against the Worldgroup 3.x NT SDK, while keeping the original MajorBBS 6 DOS target 100% byte-exact (`cmp -s` exit 0).

- **Reference DOS Archive:** `BBSopoly - TTIPOL unknown (1994-09-19) DOS.zip`
- **Reference Archive SHA-256:** `3bf3dc87d0ac3b33a1ac4dbe0728636801b0bb7fdf0127184f7c5f3c9d0acc94`

## Changelog (Worldgroup 3.x NT Port)

- **32-bit PE32 DLL Build (`nt/`):** Added `nt/build.py`, `nt/BUILD.BAT`, `nt/TTIPOL.DEF` (exporting `_init__ttipol @1`), `nt/wg3_compat.c`, and the `WGSMSX.EXE`-generated message header `nt/TTIPOL.H`.
- **Module Init Export (`_init__ttipol`):** Exported `init__ttipol` under `#ifdef GCWINNT` to match `DLLs: TTIPOL` in `TTIPOL.MDF` (while preserving `init__inimon` on DOS for byte-exactness).
- **Exact Packed Btrieve Record Compatibility:** Preserved 16-bit packed on-disk record and key layouts under `#ifdef GCWINNT` (`#pragma option -a1` + 16-bit `btv_int` typedef) with compile-time size assertions verifying `sizeof(struct player) == 150`, `sizeof(struct game) == 1500` (`TTIPOLGM.DAT`), `sizeof(struct highscore) == 100` (`TTIPOLHI.DAT`), `sizeof(struct move) == 100` (`TTIPOLAU.DAT`), and `sizeof(struct movekey) == 4`.
- **256-Line Worldgroup Safety:** Replaced all 4 direct `user[i].state` accesses in `SRC/TTIPOL.C` with `user_state(i)` (`usroff(i)->state` on NT, `user[i].state` on DOS).
- **NT Message Catalog Handle:** Switched `messages` from `FILE *` to `HMCVFILE` under `#ifdef GCWINNT`.
- **NULL-Safe DFA Btrieve Layer (`nt/wg3_compat.c`):** Mapped legacy MajorBBS Btrieve calls (`qrybtv`, `qnpbtv`, `gabbtv`, `dinsbtv`, `opnbtv`, etc.) to Worldgroup 3.x `dfa*` APIs with an internal scratch buffer when callers pass `NULL` (as in `save_game()` and `delete_moves()`).
- **Compiled NT Message Catalog (`TTIPOL.MCV`):** Freshly compiled `TTIPOL.MCV` from `TTIPOL.MSG` using `WGSMSX.EXE`.

## Built-vs-Copied Asset Manifest

| File | Origin | Size (bytes) | SHA-256 |
|---|---|---:|---|
| `TTIPOL.DLL` | **Built** (NT PE32 via `BCC32 5.0` + `TLINK32`, exports `_init__ttipol`) | 69,632 | `951538868906d4fb57a35d961728c2f844405190734d24ecf1bfce1341837f79` |
| `TTIPOL.MCV` | **Built** (compiled from `TTIPOL.MSG` via `WGSMSX.EXE`) | 53,520 | `2cdfe6faf857fa9e9f6f9ce1951e6efe3754c3733b3afe31bf50037efc6f0a51` |
| `TTIPOL.MSG` | **Copied** (original DOS release archive) | 62,566 | `c7a06ff13ecc3055c85554235f53c8273af997d507a57eb3c8e27a35487b88f3` |
| `TTIPOL.MDF` | **Copied** (original DOS release archive) | 318 | `4b376d9cdbb8980465820f330b35657c7b70b96207e38fae29733bb3e472cf32` |
| `TTIPOLGM.DAT` | **Copied** (original DOS release archive) | 8,192 | `c0fc78213cc27648315276a240b3a9678dacd6d12154621fcdde98ca5fd9bc9e` |
| `TTIPOLHI.DAT` | **Copied** (original DOS release archive) | 2,560 | `634c5ee98cca90785f18b7907c3e63253764df5841e49998b38f3f056d42e9b7` |
| `TTIPOLAU.DAT` | **Copied** (original DOS release archive) | 2,048 | `b31228dfeecea4144f07b02efd8294cce6db38bf328d080b58aa0ed97ce0fb14` |
| `TTIPOL.DOC` | **Copied** (original DOS release archive) | 7,818 | `496d719e1b1dfbc598373c2862d7123ac9be3371c30fbbfc8b7fe8d5a2e28eb9` |
| `TTIPOL.USR` | **Copied** (original DOS release archive) | 495 | `6121443ec0b5faa63ca7b41eaf8c94c8a86cc25e0ebdf863e44e0b4db1b1653c` |
| `POLICONS.ZIP` | **Copied** (original DOS release archive; RIP graphics icons) | 49,099 | `eedec2f4a92ee7e853013d508e81e3d67f932ac0ae21c478b9a5558e8a66bb8a` |
| `RELEASE_NOTES.md` | **Built** (release documentation) | — | — |

## Installation (Worldgroup 3.x NT)

1. Extract all files into your Worldgroup 3.x NT server directory (e.g. `C:\WGSERV\`).
2. Add `TTIPOL` to your Worldgroup module configuration (`TTIPOL.MDF`).
3. Restart Worldgroup Server (`WGSERVER.EXE`).
