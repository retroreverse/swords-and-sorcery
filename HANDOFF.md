# Swords & Sorcery 1.24 DOS (LOGSAS.DLL): HANDOFF (2026-12-23)

**Status: byte-identical. `cmp -s LOGSAS.DLL ref/LOGSAS.DLL` exits 0.** It gets there with one
write after the link, the 17-byte stamp described below.

| | Size | SHA-256 |
|---|---|---|
| Reference (`ref/LOGSAS.DLL`, from the vendor's archive) | 224,405 | `f1b997a6670e1c200258b3f0f52757f5a2a7657a5534d52422702492bd8c8807` |
| Built here (`LOGSAS.DLL`: TLINK, then STAMP) | 224,405 | `f1b997a6670e1c200258b3f0f52757f5a2a7657a5534d52422702492bd8c8807` |
| TLINK's output before the stamp (`OBJ/LINKED.DLL`) | 224,405 | `e2195001d963440579b9c97fec3098db96906e5bd53c2ee84f58a3959e47ab40` |

TLINK's own output differs from the reference in 15 bytes, all in 0x6F..0x7F of the DOS stub. All
27 NE segments, their 6,502 relocations and the NE tables are identical before the stamp.

Reference: `Swords & Sorcery 1.24 DOS.zip` > `S&S.ZIP` > `LOGICOM.ZIP` > `LOGSAS.DLL`. The archive
is only read; `_Cracks/` was not used.

## Build

    python3 build.py [-w]   # deletes OBJ/, LOGSAS.DLL, LOGSAS.MAP; builds from SRC/ alone
    python3 compare.py      # extracts the reference afresh; NE diff; exits 0 only if identical

`build.py` runs the DOS tools in headless `dosbox-staging` and never opens the reference.

## Toolchain

Everything is in `research/mbbs-62-td/toolchain`:

- Borland C++ 3.1: BCC, TLIB, TLINK 5.1.
- Phar Lap 286: `C0PHDLL.OBJ`, `PHAPI.LIB`.
- Major BBS 6.21 developer's kit: headers, `GALIMP`, `MSGIMP`, `GSBLIMP`.

This is not a Worldgroup 3 / Borland C++ 5 build. No `C0WGDLL.OBJ` is involved.

Compiler flags (the kit's `MAKDLL.CFG`):

    -2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -O -Ob -Oe -Os -k- -Ol -Op
    -w-stv -wuse -wcln -wsig -wucp -g255

Link:

    c0phdll + SAS SASINTU SASCMDH SASCSUP SASUTIL SASSPEL SASNPCH SASNPCS SASITMS,
    LOGSAS.DLL, LOGSAS.MAP /m, phapi GALIMP MSGIMP GSBLIMP SASLIB /Twd /s /n, LOGSAS.DEF

`SASLIB` is made by TLIB from the twelve helper units (SPACES ... REGCHK).

## The stamp (a write after the link)

`SRC/STAMP.C` replaces "Microsoft Windows" at 0x6F in the linker's default DOS stub by
"Windows.\r\n$" and a six-byte record (kind of copy, edition, number), which `regcheck()` in
`REGCHK.C` reads back from the DLL. It stops if the 17 bytes are not the linker's own, and
`build.py` fails if anything outside them changed.

**This program is written here, not the vendor's.** That Logicom stamped its DLLs after linking is
inferred, from:

- the minimum-allocation word at 0x0A is still 0x000F, the default stub's; TLINK 5.1 stores 0 there
  when a DEF names a `STUB`;
- the tail of the longer default text is still at 0x80, behind the new text;
- the module itself reads the record from its own file.

BladeMaster 3.21, by the same vendor, has the same stamp; its evidence is written up in
`reconstructions/forgejo-byte-exact/BladeMaster/build/whole-dll/HANDOFF.md`. If the rule "no
post-link patching" is read to exclude this step, the result is the linker's output above, 15 bytes
short of identical.

## What decides the bytes

- **SASLIB comes last, after the import libraries.** Segment 1 of the release begins with 16 zero
  bytes. TLINK 5.1 writes them only when ordinary objects come from a library listed there.
- **No FPDMY and no MATHH.** With FPDMY on the line, conversion code from MATHH is linked in that
  the release does not have.
- **Tables with strings sit in the middle of the source.** Strings are pooled in the order they first
  appear, so `genbuttons`, `dirwords`, `arrows`, `digitnames`, `helptopics` and others must stay
  where they are.
- **The order of the `extern` lines in `SAS.H` matters.** Variables without an initialiser are laid
  out in the reverse of it.
- **Some odd-looking statements matter**, for example `(spell=spell-1)>=0`: `--spell>=0` compiles to
  different code.

## Certain and not certain

- Certain: the bytes, the toolchain that makes them, segment and relocation identity.
- Reconstructed: the names of variables, functions, structures and constants, and the comments. The
  file names come from the exported unit names in the DLL; `SASSPEL` and the helper units' names do
  not, because the DLL does not export them. The original source has not been seen, and other source
  can compile to the same bytes.
- The source has no inline assembly and no raw byte tables. The compiler gives 33 warnings, 25 of
  them for the kit's own functions declared without prototypes, and no errors.
- **Not run on a BBS.** Nothing was committed.

## Files

| Path | What it is |
|---|---|
| `SRC/` | 21 module units, `SAS.H`, `LOGSAS.H` (message numbers), `LOGSAS.DEF`, `STAMP.C` |
| `build.py`, `compare.py`, `ne.py` | build, comparison, NE reader |
| `LOGSAS.DLL`, `LOGSAS.MAP` | the result and TLINK's map |
| `OBJ/` | objects and tool logs of the last build; can be deleted |
| `ref/LOGSAS.DLL` | the reference, rewritten by `compare.py` |
