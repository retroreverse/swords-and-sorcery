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

## Known Original Bugs & DOS/NT Divergences (For Future Light-Patch Pass)

> Kept verbatim in this repository to preserve byte-exactness (`cmp -s` exit 0). Planned for cleanup in a future light-patch branch.

- **Upstream GitHub Release:** `main` is based directly on [`elwynor/logsas`](https://github.com/elwynor/logsas) with its official license preserved; byte-exact baseline is on branch `byte-exact` (tag `byte-exact-1.24`), and the diff is saved in `patches/elwynor-logsas.diff`.


## Upstream Fork & Byte-Exact Derivation Notes

- **GitHub Fork Base:** `main` descends directly from `upstream/main` (`elwynor/logsas` v1.24, AGPL-3.0).
- **Upstream Correspondence:** `elwynor/logsas` is Rick Hadsall's December 2026 13-file C port/restructuring (`LOGSAS.C`, `SASCHAR.C`, `SASCMD.C`, `SASFIGHT.C`, etc.), whereas the shipped 1993 `LOGSAS.DLL` 1.24 binary consists of 9 main units + 12 library objects (`SAS.C`, `SASINTU.C`, `SPACES.C`, `REGCHK.C`, etc.).
- **Byte-Exact Branch (`byte-exact` / tag `byte-exact-1.24`):** Branched directly from `upstream/main` for clean GitHub fork compatibility; holds the verified byte-exact 1993 `LOGSAS.DLL` 1.24 (BC++ 3.1) build.

## Release Notes (Patched / Dual-Platform)

See [`RELEASE_NOTES.md`](./RELEASE_NOTES.md) for the full sysop changelog, bug fixes, and DOS/NT design choices.
- **New Worldgroup 3.x NT Port:** Added Worldgroup 3.x NT build (`LOGSAS.DLL`, 118,784 B, 13 units) from official `elwynor/logsas` v1.24 (AGPL-3.0); 1993 DOS byte-exact preserved on `byte-exact` branch.
