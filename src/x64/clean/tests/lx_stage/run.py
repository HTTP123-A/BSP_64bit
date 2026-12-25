# run.py - what m1_run.sh sends to the Linux build machine is enough to compile the player's program (lxparity, 24.12). Linux only.
# 24.12: main_linux.cpp got #include "own/shared/handles.h", m1_run.sh copied only os_sync.h of that folder: every test here passed (they compile
# in the whole tree) and the real build would have stopped on the build machine. So: the staging lines of m1_run.sh (from S= to its ub.sh call) run
# as they are into an empty folder; there `make -n bsp_boot_rows` names the g++ calls and each runs with -MM (every #include must be found).
#   python3 -B src/x64/clean/tests/lx_stage/run.py [--plant]      exit 0 = nothing is missing;  --keep <folder>: leaves the stage there
import concurrent.futures, os, re, shlex, shutil, subprocess, sys, tempfile
X = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../..'))
RUN = os.path.join(X, 'clean/linux/boot/m1_run.sh')
def stage(d, text):
    a, z = text.index('\nS="$(mktemp -d)"') + 1, text.index('\nbash "$MOD/tools/autotest/ub.sh"')
    lines = text[a:z].replace('S="$(mktemp -d)"', 'S=' + shlex.quote(d), 1)
    p = subprocess.run(['bash', '-c', 'X64=%s; M1_EXTRA="d3d9 test"; set -e\n%s\ntrue' % (shlex.quote(X), lines.replace('[ -n "$M1_EXTRA" ] && ', ''))], capture_output=True, text=True)
    return [p.stderr.strip()[:300]] if p.returncode else []
def judge(d):
    w = d + '/x64'; os.makedirs(d + '/rows/o', exist_ok=True)
    for f in ('rows/rows.a', 'rows/o/k3_exe.o', 'core.a'): open(os.path.join(d, f), 'w').close()
    p = subprocess.run(['make', '-n', '-k', '-f', 'clean/linux/boot/boot.mk', 'CORE=../core.a', 'ROWS=../rows', 'bsp_boot_rows'], cwd=w, capture_output=True, text=True)
    bad = ['make: ' + l[:200] for l in p.stderr.splitlines() if 'No rule' in l]
    calls = [l.strip() for l in p.stdout.splitlines() if re.match(r'\s*g\+\+ .* -c \S+ -o \S+\s*$', l)]
    def one(l):
        a = [t for t in shlex.split(l) if t not in ('-MMD', '-MP')]; i = a.index('-o'); del a[i:i + 2]
        r = subprocess.run(a + ['-MM'], cwd=w, capture_output=True, text=True)
        return [] if r.returncode == 0 else [m[:200] for m in re.findall(r'^(.*(?:fatal )?error:.*)$', r.stderr, re.M)] or [r.stderr[:200]]
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        for b in pool.map(one, calls): bad += b
    if len(calls) < 25: bad.append('only %d compile calls found in boot.mk (it has more than 25): this check no longer sees them' % len(calls))
    return bad, len(calls)
PLANTS = [('a header of own/shared', 'handles.h'), ('a header of clean', 'late_fault.h'), ('a unit', 'jobs.cpp'), ('a header of a header', 'word_watch.h'), ('a header of the renderer', 'ui_layer.h')]
def main():
    if os.name == 'nt' or not shutil.which('g++'): print('SKIP: lx_stage needs Linux and g++'); return 0
    text = open(RUN, encoding='utf-8').read(); d = tempfile.mkdtemp(prefix='lx_stage_'); n = 0
    try:
        bad = stage(d, text); m = 0
        if not bad: bad, m = judge(d)
        if '--plant' in sys.argv:
            for name, f in PLANTS:
                at = re.findall(r' "\$X64/[^"]*/%s"' % re.escape(f), text); n += 1
                if len(at) != 1: bad.append('plant "%s": m1_run.sh names %s %d times' % (name, f, len(at))); continue
                e = tempfile.mkdtemp(prefix='lx_stage_')
                try: w = stage(e, text.replace(at[0], ' "$X64/PATCHES.tsv"')) or judge(e)[0]
                finally: shutil.rmtree(e, ignore_errors=True)
                print('plant %-24s %s' % (name, 'caught: ' + w[0][:140] if w else 'NOT caught'))
                if not w: bad.append('plant "%s" not caught' % name)
        if '--keep' in sys.argv: shutil.copytree(d, sys.argv[sys.argv.index('--keep') + 1], dirs_exist_ok=True)
    finally: shutil.rmtree(d, ignore_errors=True)
    for b in bad: print('FAIL', b)
    print('LX_STAGE', 'FAIL' if bad else 'PASS', '%d units, %d plants' % (m, n)); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
