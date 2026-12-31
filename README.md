# BBSopoly (`TTIPOL.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | BBSopoly |
| **DLL / Binary ID(s)** | `TTIPOL.DLL` |
| **Version(s)** | 1994-09-19 (MBBS 6) |
| **DOS Platform** | Yes (BC++ 3.1 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32, clean port) |
| **DOS Byte-Exact** | Tier 1 — Whole-DLL Exact (`cmp -s` exit 0) |
| **NT Byte-Exact** | N/A (new Worldgroup 3.x NT port) |
| **Humanization** | Full (terse comments) |
| **Source Unification** | Unified DOS + NT (single `SRC/` with `#ifdef GCWINNT`) |
| **Support Utilities** | None |

## Build & Verification

```bash
RETRO_WORKSPACE=/path/to/workspace python3 build.py               # build & verify all targets (DOS + NT)
RETRO_WORKSPACE=/path/to/workspace python3 build.py --target dos  # DOS only (or BUILD_TARGET=dos)
RETRO_WORKSPACE=/path/to/workspace python3 build.py --target nt   # NT only  (or BUILD_TARGET=nt)
```

For native Windows builds of the NT target, see `nt/BUILD.BAT` (Borland C++ 5.0 + Worldgroup 3.x NT SDK). See `RELEASE_NOTES.md` for the Worldgroup 3.x NT port changelog and drop-in sysop release manifest.

Original per-target handoff and recovery notes are preserved in `HANDOFF.md`.

## Worldgroup 3.x NT Port Notes (`#ifdef GCWINNT`)

- On-disk Btrieve records (`struct player` = 150 bytes, `struct game` = 1500 bytes, `struct highscore` = 100 bytes, `struct move` = 100 bytes, `struct movekey` = 4 bytes) are 1-byte packed (`#pragma option -a1`) with 16-bit `btv_int` fields for full binary compatibility with `TTIPOLGM.DAT`, `TTIPOLHI.DAT`, and `TTIPOLAU.DAT`.
- Direct `user[i].state` accesses use `usroff(i)->state` on NT for 256-line safety.
- The NT DLL exports `_init__ttipol` (matching `DLLs: TTIPOL` in `TTIPOL.MDF`), uses `HMCVFILE` for `messages`, and routes legacy Btrieve calls through NULL-safe DFA wrappers in `nt/wg3_compat.c`.

## Preservation & Rights Disclaimer

I claim **no ownership, copyright, or rights of any kind** over this software or this reconstructed source code. All rights remain with the original author(s) and rights holder(s).

This full decompilation is shared solely for historical preservation, education, bug fixing, and keeping decades-old software running on modern systems where the original source code is no longer publicly available. With modern LLMs, anyone can already decompile legacy binaries like this on their own—by sharing the finished reconstruction, I hope to save others from repeating the exact same compute-heavy experiments, wasting time, money, and electricity, and driving up power and GPU prices for everyone else.

- **If you are the original rights holder and lost your source code:** You are completely free to take this reconstruction and make it your own.
- **If you are the original rights holder and do not want this code hosted here:** Please contact me and I will gladly remove the reconstructed source code right away. If removed, I will replace it with a deterministic decompiler and script pipeline so that anyone who already owns an original binary can regenerate the code locally without needing an LLM—avoiding the wasted power, money, time, and hardware/energy cost of repeating the work.
