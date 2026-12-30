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
| **Source Unification** | Single-platform clean repository |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.
