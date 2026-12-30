"""Compare the built LOGSAS.DLL with the released one, segment by segment.

    python3 compare.py [CANDIDATE]

The reference is extracted from the vendor's archive on every run (the archive is only read), its
SHA-256 is checked, and it is written to ref/LOGSAS.DLL.  For every NE segment: sizes, differing
bytes as stored, differing bytes with the relocated fields blanked in both files, and the sets of
relocations (place, type, target).  Exits 0 only when the two files are byte-identical.
"""
import io, sys, zipfile
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE)); sys.dont_write_bytecode = True
from ne import NE

ARCHIVE = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/'
               'Swords & Sorcery/Swords & Sorcery 1.24 DOS.zip')
INSIDE = ['S&S.ZIP', 'LOGICOM.ZIP', 'LOGSAS.DLL']         # a ZIP in a ZIP in the archive
SHA = 'f1b997a6670e1c200258b3f0f52757f5a2a7657a5534d52422702492bd8c8807'
REF = HERE / 'ref' / 'LOGSAS.DLL'


def extract():
    data = ARCHIVE.read_bytes()
    for name in INSIDE:
        with zipfile.ZipFile(io.BytesIO(data)) as z:
            data = z.read(next(n for n in z.namelist() if n.replace('\\', '/').split('/')[-1].upper() == name))
    assert sha256(data).hexdigest() == SHA, 'the DLL in the archive is not the known one'
    REF.parent.mkdir(exist_ok=True); REF.write_bytes(data)
    return data


def relocations(ne, n):
    return {(r['off'], r['type'], r['add'], r['target']) for r in ne.rels if r['seg'] == n}


def blanked(ne, seg):
    d = bytearray(seg['data'])
    for r in ne.rels:
        if r['seg'] == seg['n']:
            for i in range(r['off'], min(r['off'] + NE.WIDTH[r['type']], len(d))): d[i] = 0
    return bytes(d)


def differing(x, y): return sum(p != q for p, q in zip(x, y)) + abs(len(x) - len(y))


def main():
    built = Path(sys.argv[1]) if sys.argv[1:] else HERE / 'LOGSAS.DLL'
    a, b = extract(), built.read_bytes()
    A, B = NE(REF), NE(built)
    print(f'reference {len(a):7} bytes  sha256 {sha256(a).hexdigest()}')
    print(f'built     {len(b):7} bytes  sha256 {sha256(b).hexdigest()}')
    head = min(A.segs[0]['start'], B.segs[0]['start'])
    print(f'headers and tables (first {head} bytes): {differing(a[:head], b[:head])} differing; names equal {A.names == B.names}; '
          f'modules equal {A.mods == B.mods}; entries equal {A.entries == B.entries}')
    print(f'segments: reference {len(A.segs)}, built {len(B.segs)}')
    print('seg kind  size ref/built    raw  blanked  relocations ref/built  sets')
    for sa, sb in zip(A.segs, B.segs):
        ra, rb = relocations(A, sa['n']), relocations(B, sb['n'])
        print(f"{sa['n']:3} {'code' if sa['code'] else 'data'} {sa['size']:7}/{sb['size']:<7} {differing(sa['data'], sb['data']):6} "
              f"{differing(blanked(A, sa), blanked(B, sb)):8}   {sa['nrel']:7}/{sb['nrel']:<8} "
              f"{'equal' if ra == rb else f'-{len(ra - rb)} +{len(rb - ra)}'}")
    print('IDENTICAL' if a == b else 'DIFFERENT')
    return 0 if a == b else 1


if __name__ == '__main__':
    sys.exit(main())
