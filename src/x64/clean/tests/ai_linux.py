"""ai_linux.py build | stage [GROUP [NAME]] | test [MODULE]: the same as ai_ora.py on the Ubuntu machine (3 at once). Results: obj/ai/s1.txt, obj/ai/r1.tsv"""
import os, re, subprocess, sys, tarfile, io
C = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); M = os.path.normpath(C + '/../../../..'); ORA = os.path.normpath(C + '/../../fn_tools/ora'); O = C + '/obj/ai'
BASH = r'C:\Program Files\Git\bin\bash.exe'
def ub(cmd, *files): return subprocess.run([BASH, M + '/tools/autotest/ub.sh', 'big', 'ai_ora', cmd] + list(files), capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=C)
def text(p): return open(p, encoding='latin1', newline='').read().replace('\r\n', '\n')
def pack():
    out = O + '/linux.tar'; d = {}
    for r in ('own/shared', 'own/ai', 'tests/ai', 'tests/writer'):
        for f in os.listdir(C + '/' + r):
            if f.endswith(('.h', '.cpp', '.inc', '.mk')) and (r != 'tests/writer' or f.startswith('harness')): d[r + '/' + f] = text(C + '/' + r + '/' + f)
    for f in ('own/hot.h', 'own/hot_node.h', 'own/exe/addresses.h', 'own/exe/globals.h', 'entry.h', 'entry.cpp', 'clean.h', 'asmx64.h', 'call_check.h', 'guestfn.h', 'pre_x64.h'): d[f] = text(C + '/' + f)
    d = {k: v.replace('"../runtime/', '"').replace('"../../runtime/', '"') for k, v in d.items()}
    d['guestfn.h'], k = re.subn(r'static const u64 base.*?\n\s*return a - base < size[^\n]*;', 'return a - 0x70000000u < 0x0F000000u;', d['guestfn.h'], flags=re.S); assert k == 1   # the program image of the oracle
    # the judge is built here from the sources of today: the one ready in fn_ora can be older
    for f in ('int.h', 'rt.cpp', 'world.cpp', 'uc.cpp', 'uc_regs.inc', 'batch.cpp'): d['judge/' + f] = text(ORA + '/' + f)
    # numbers may differ a little, but only where both words can be floats of the game: whole numbers, flags and pointers look like floats next to 0 and must agree exactly
    j = text(ORA + '/cmp.cpp'); old = 'if (std::fabs((double)u - v) <= tol * std::max(std::fabs((double)u), std::fabs((double)v))) continue;'
    assert j.count(old) == 1 and j.count('k & 1 ? o.tol : 0') == 1
    j = j.replace('k & 1 ? o.tol : 0', 'o.tol').replace(old, 'const auto real = [](float w) { return w == 0 || (std::fabs(w) > 1e-12f && std::fabs(w) < 1e12f); }; if (real(u) && real(v) && std::fabs((double)u - v) <= tol * std::max({std::fabs((double)u), std::fabs((double)v), 1e-2})) continue;')
    d['judge/cmp.cpp'] = j
    d['batch.py'] = text(ORA + '/orabatch.py').replace('H=os.path.dirname(os.path.abspath(__file__))', "H=os.path.expanduser('~/bsp_ci/agents/fn_ora')")
    h = 'tests/writer/harness.cpp'; d[h] = d[h].replace('    if (!std::getenv("ORA_CHILD")) return ori::relaunch();\n', '').replace('C:/BSP/BSP_Source/out/ref/', '')   # Windows only
    with tarfile.open(out, 'w') as t:
        for n, s in d.items(): i = tarfile.TarInfo('new/' + n); b = s.encode('latin1'); i.size = len(b); t.addfile(i, io.BytesIO(b))
    return out
sys.stdout.reconfigure(encoding="utf-8")
a = sys.argv[1:] or ['build']
if a[0] == 'build':
    r = ub("rm -rf new; export LC_ALL=C; tar xf linux.tar; mkdir -p o; rsync -rc --delete --exclude=/o --exclude=/new --exclude=/linux.tar --exclude='/*.tsv' new/ ./; make -k -j3 -f tests/ai/linux.mk > make.log 2>&1; grep -E 'error|undefined' make.log | cut -c1-260 | sort -u | head -60; ls -la o/ora o/test 2>&1; make -q -f tests/ai/linux.mk && echo BUILT", pack())
elif a[0] == 'stage':
    r = ub("cd ../fn_ora; export LC_ALL=C; run() { timeout 600 ~/bsp_ci/agents/ai_ora/o/test \"$@\" < /dev/null > ~/bsp_ci/agents/ai_ora/o/s_$1 2>&1; }; export -f run; G='%s'; if [ -n \"$G\" ]; then run $G; cat ~/bsp_ci/agents/ai_ora/o/s_${G%%%% *}; else rm -f ~/bsp_ci/agents/ai_ora/o/s_*; grep -ho '{\"[a-z]*\", [a-z]*}' ~/bsp_ci/agents/ai_ora/tests/ai/*_test.cpp | cut -d'\"' -f2 | xargs -P 3 -I@ bash -c 'run @'; for f in ~/bsp_ci/agents/ai_ora/o/s_*; do echo \"# $(basename $f)\"; cat $f; done; fi" % ' '.join(a[1:]))
    if not a[1:]: open(O + '/s1.txt', 'w', encoding='utf-8').write(r.stdout); r.stdout = '\n'.join(l for l in r.stdout.splitlines() if re.match('#|DIFF|NOCASE|.* tests, ', l)) + '\n%d equal' % r.stdout.count('\nequal')
else:
    n = a[1] if len(a) > 1 else 'ai_ships'
    r = ub("cd ../fn_ora; ORA=~/bsp_ci/agents/ai_ora/o/ora python3 ../ai_ora/batch.py --module %s -j 3 --tol 1e-5 --n 200 2>&1" % n)
    open(O + '/r_%s.tsv' % n, 'w', encoding='utf-8').write(r.stdout); r.stdout = '\n'.join(l for l in r.stdout.splitlines() if '\tequal\t' not in l)
print(r.stdout, r.stderr[-1500:])
