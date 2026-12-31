<pre>
      ____                   __      ____      ____
     / __/    _____  _______/ /__   / __/___  / __/__  ___________ ______ __
    _\ \| |/|/ / _ \/ __/ _  (_-<   > _/_ _/ _\ \/ _ \/ __/ __/ -_) __/ // /
   /___/|__,__/\___/_/  \_,_/___/  |_____/  /___/\___/_/  \__/\__/_/  \_, /
                                                                     /___/

                                 version 1.24
                            By: Logicom (Don Arnel)
                    Copyright (c) 2026 Elwynor Technologies
</pre>

## WHAT IS SWORDS & SORCERY?

 Swords & Sorcery is a real-time, multi-player fantasy adventure for The Major
 BBS and Worldgroup.  Players see the Chasm of Chaos as a colour map that
 changes as others, townspeople and monsters move about in it.

## GAMEPLAY

 Choose a race and a class (fighter, mage, cleric or thief), then explore,
 fight, cast spells, buy and sell, and gain levels.  Arrow keys walk.  Type ?
 or HELP in the game for help.

## COMMANDS

 ATTACK BELT CAST CLIMB CLOSE COLOR DIVE DRAG DRAW DRINK DROP EAT END EXIT
 FIGHT GET GO HELP HIDE LOOK MOVE NOCK OPEN PLACE PUT QUIT READ READY REDRAW
 REMOVE REST SEARCH SHEATHE SHOOT SHOW STEAL SWAP SWIM TAKE THROW TURN VERBOSE
 WEAR X

 The Sysop has further commands, listed in LOGSAS.DOC.

## MAP EDITOR

 Dist/MapEditor.html edits the world map, SAS.MAP.  Open it in a web browser;
 nothing is installed.  See Dist/MAPEDIT.md.

## INSTALLATION AND CONFIGURATION

 Unzip the archive to your BBS server directory, add the module to your menu,
 set up the MSG file to your liking and start the BBS.  See LOGSAS.DOC.

## MODULE HISTORY

 Swords & Sorcery was written by Don Arnel of Logicom in 1992 and 1993, for
 The Major BBS.  Logicom's last release was version 1.24.

 Elwynor Technologies converted it in December 2026 for Worldgroup 2 DOS,
 Worldgroup 3.2 and The Major BBS v10, with no activation codes, and released
 it as open source.

## LICENSE

 This project is licensed under the AGPL v3. Please see the LICENSE file for
 more details.

## CONTRIBUTING

 We welcome contributions from the community. By contributing, you agree to the
 terms outlined in the CONTRIBUTING file.

## COMPILATION

 This is a Worldgroup 3.2 / Major BBS v10 module. It's compiled using Borland
 C/C++ 5.0 for Worldgroup 3.2. If you have a working Worldgroup 3.2 development
 kit, a simple "make -f LOGSAS" should do it! For Major BBS v10, import this
 project folder in the isv/ subtree of Visual Studio 2026, right click the
 project name and choose build! When ready to build for "release", ensure you
 are building for release.

 This module also supports cross-compilation to the DOS-based Worldgroup 2
 platform using Borland C/C++ 4.52 for DOS. Use the mkv2p.bat file in the
 dev kit to do this: mkv2p LOGSAS.

## PACKING UP

 The Dist folder includes the items to be packaged in each release ZIP, along
 with the DLL built for that system. When unzipped in the BBS server directory,
 it "installs" the module.

---

## RetroReverse Fork Notes & Changes

# Swords & Sorcery (`LOGSAS.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Swords & Sorcery |
| **DLL / Binary ID(s)** | `LOGSAS.DLL` |
| **Version(s)** | 1.24 |
| **DOS Platform** | Yes (BC++ 3.1 NE16) |
| **NT Platform** | No |
| **DOS Byte-Exact** | Whole-DLL Exact (17-byte post-link stamp) |
| **NT Byte-Exact** | N/A |
| **Humanization** | Full (terse comments) |
| **Source Unification** | `main` based directly on official [`elwynor/logsas`](https://github.com/elwynor/logsas) (`src/`); byte-exact reconstruction preserved on branch `byte-exact` (tag `byte-exact-1.24`) |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Historical Bugs & DOS/NT Notes

> Original quirks are preserved on the `byte-exact` tag; all applied fixes are listed under **Release Notes** below.

- **Upstream GitHub Release:** `main` is based directly on [`elwynor/logsas`](https://github.com/elwynor/logsas) with its official license preserved; byte-exact baseline is on branch `byte-exact` (tag `byte-exact-1.24`), and the diff is saved in `patches/elwynor-logsas.diff`.

## Upstream Fork & Byte-Exact Derivation Notes

- **GitHub Fork Base:** `main` descends directly from `upstream/main` (`elwynor/logsas` v1.24, AGPL-3.0).
- **Upstream Correspondence:** `elwynor/logsas` is Rick Hadsall's December 2026 13-file C port/restructuring (`LOGSAS.C`, `SASCHAR.C`, `SASCMD.C`, `SASFIGHT.C`, etc.), whereas the shipped 1993 `LOGSAS.DLL` 1.24 binary consists of 9 main units + 12 library objects (`SAS.C`, `SASINTU.C`, `SPACES.C`, `REGCHK.C`, etc.).
- **Byte-Exact Branch (`byte-exact` / tag `byte-exact-1.24`):** Branched directly from `upstream/main` for clean GitHub fork compatibility; holds the verified byte-exact 1993 `LOGSAS.DLL` 1.24 (BC++ 3.1) build.

## Release Notes (Patched / Dual-Platform)

See [`RELEASE_NOTES.md`](./RELEASE_NOTES.md) for the full sysop changelog, bug fixes, and DOS/NT design choices.
- **New Worldgroup 3.x NT Port:** Added Worldgroup 3.x NT build (`LOGSAS.DLL`, 118,784 B, 13 units) from official `elwynor/logsas` v1.24 (AGPL-3.0); 1993 DOS byte-exact preserved on `byte-exact` branch.
