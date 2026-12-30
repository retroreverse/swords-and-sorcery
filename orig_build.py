"""Build LOGSAS.DLL from SRC/ alone, headless (DOSBox Staging; Borland C++ 3.1, TLINK 5.1).

    python3 build.py [-w]        -w also lists the compiler's warnings

Deletes every earlier output, compiles all units, links, and runs the vendor's stamping step
(SRC/STAMP.C).  The reference DLL is never opened here; compare.py does the comparing.
Exits 0 only if every unit compiled, no log holds an error, TLINK made the DLL and
the stamp changed nothing outside its 17 bytes at file offset 0x6F.
"""
import os, re, shutil, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC, OBJ = HERE / 'SRC', HERE / 'OBJ'
TOOLS = Path.home().joinpath('agent/dedos/research/mbbs-62-td/toolchain')
MOUNTS = {'b': TOOLS / 'BC31',                  # Borland C++ 3.1: BCC, TLIB, TLINK 5.1
          'p': TOOLS / 'RUN286/BC3/LIB',        # Phar Lap 286: C0PHDLL, PHAPI
          'q': TOOLS / 'RUN286/INC',            # Phar Lap 286 headers
          's': TOOLS / 'kit/SRC',               # Major BBS 6.21 developer's kit: headers, MAKDLL.CFG
          'l': TOOLS / 'kit/DLIB',              # Major BBS 6.21 developer's kit: import libraries
          'd': SRC, 'c': OBJ}
MAIN = ['SAS', 'SASINTU', 'SASCMDH', 'SASCSUP', 'SASUTIL', 'SASSPEL', 'SASNPCH', 'SASNPCS', 'SASITMS']
LIBRARY = ['SPACES', 'REPROMPT', 'ERRMSG', 'SHOWFILE', 'RANDOM', 'ANSIRSTR', 'SPR2', 'UPTEXT', 'REGLABEL',
           'MSGUTIL', 'DEMOCHK', 'REGCHK']
STAMP = range(0x6F, 0x6F + 17)
# the kit's MAKDLL.CFG, with this machine's include directories
OPTIONS = ('-2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -O -Ob -Oe -Os -k- -Ol -Op '
           '-w-stv -wuse -wcln -wsig -wucp -g255 -Id:\\;s:\\;b:\\include;q:\\').split()
CONF = ('[sdl]\noutput=surface\n[dosbox]\nmemsize=32\n[cpu]\ncore=normal\ncpu_cycles=max\n'
        '[mixer]\nnosound=true\n')


def put(name, lines):
    (OBJ / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))


def control_files():
    put('MODULE.CFG', OPTIONS)
    put('SASLIB.RSP', [f'+{u} &' for u in LIBRARY[:-1]] + [f'+{LIBRARY[-1]}'])
    put('LOGSAS.LNK', ['p:\\c0phdll +'] + [f'{u} +' for u in MAIN[:-1]] +
        [MAIN[-1], 'LOGSAS.DLL', 'LOGSAS.MAP /m',
         'p:\\phapi l:\\GALIMP l:\\MSGIMP l:\\GSBLIMP SASLIB /Twd /s /n', 'd:\\LOGSAS.DEF'])
    put('RUN.BAT', ['@echo off', 'set PATH=b:\\bin'] +
        [f'bcc @MODULE.CFG d:\\{u}.C > {u}.LOG' for u in MAIN + LIBRARY] +
        ['tlib SASLIB @SASLIB.RSP > TLIB.LOG', 'tlink @LOGSAS.LNK > LINK.LOG', 'if errorlevel 1 goto end',
         'copy LOGSAS.DLL LINKED.DLL > NUL',
         'bcc -mc -Ib:\\include -Lb:\\lib d:\\STAMP.C > STAMP.LOG', 'if errorlevel 1 goto end',
         'STAMP LOGSAS.DLL > STAMPRUN.LOG', 'if errorlevel 1 goto end', 'echo ok > DONE', ':end', 'exit'])


def dosbox(timeout=900):
    (OBJ / 'dosbox.conf').write_text(CONF)
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy')
    env.pop('DISPLAY', None); env.pop('WAYLAND_DISPLAY', None)
    for kind in ('CONFIG', 'STATE', 'CACHE', 'DATA'):
        d = OBJ / 'xdg' / kind.lower(); d.mkdir(parents=True, exist_ok=True); env[f'XDG_{kind}_HOME'] = str(d)
    args = ['timeout', str(timeout), 'dosbox-staging', '-conf', str(OBJ / 'dosbox.conf'), '-noprimaryconf']
    for d, p in MOUNTS.items(): args += ['-c', f'mount {d} {p}']
    args += ['-c', 'c:', '-c', 'RUN.BAT', '-c', 'exit']
    with (OBJ / 'dosbox.log').open('w') as f:
        return subprocess.run(args, env=env, stdout=f, stderr=subprocess.STDOUT).returncode


def main():
    shutil.rmtree(OBJ, ignore_errors=True)
    for f in ('LOGSAS.DLL', 'LOGSAS.MAP'): (HERE / f).unlink(missing_ok=True)
    OBJ.mkdir()
    control_files()
    rc = dosbox()
    said = [f'{f.name}: {l}' for f in sorted(OBJ.glob('*.LOG')) for l in f.read_text('cp437').splitlines()]
    bad = [l for l in said if re.search(r': \s*(Error|Fatal)', l)]
    warn = [l for l in said if re.search(r': \s*Warning', l)]
    missing = [u for u in MAIN + LIBRARY + ['STAMP'] if not (OBJ / f'{u}.OBJ').exists()]
    print(f'dosbox exit {rc}; errors {len(bad)}; warnings {len(warn)}; missing objects {missing}')
    for l in bad + (warn if '-w' in sys.argv else []): print('   ', l)
    if rc or bad or missing or not (OBJ / 'DONE').exists(): return 1
    before, after = (OBJ / 'LINKED.DLL').read_bytes(), (OBJ / 'LOGSAS.DLL').read_bytes()
    changed = [i for i, (x, y) in enumerate(zip(before, after)) if x != y]
    ok = len(before) == len(after) and bool(changed) and all(i in STAMP for i in changed)
    print(f'stamp changed {len(changed)} bytes, all in {STAMP[0]:#x}..{STAMP[-1]:#x}: {ok}')
    for f in ('LOGSAS.DLL', 'LOGSAS.MAP'): shutil.copyfile(OBJ / f, HERE / f)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
