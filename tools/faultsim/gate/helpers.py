"""helpers.py - the scripts of the gate that run on the judge machine are those of the tree.
Why (21.12): the light list was repaired in the tree on 20.12 (it must hold the rows a build changed), but the machine ran its old copy of fastlist.py, which nobody uploads: the gate of B10.105d judged
721 critical rows and none of the 21 changed ones, and threw the list of put-off rows away. So: the files in OWN go up with every gate, into a directory of that revision (two gates from two trees
do not mix), and those in SHARED (used by runs that are not a gate, too) are compared with the tree; any difference is red.
  python -B helpers.py compare     (for the machine as it is now)      python -B helpers.py selftest"""
import hashlib, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); FS = os.path.dirname(HERE)
OWN = ('gate/fastlist.py', 'gate/fnidx.py', 'gate/open_baseline.tsv', 'gate/hot_rows.tsv', 'gate/select_changed.py')
SHARED = {'shard.sh': 'shard/shard.sh', 'orabatch.py': 'shard/orabatch.py', 'capsplit.py': 'shard/capsplit.py', 'plan.py': 'shard/plan.py', 'regress_A.sh': 'heapguard/regress_A.sh', 'builds/cov_build.sh': 'judge/cov_build.sh', 'builds/ccwrap.py': 'judge/ccwrap.py', 'builds/wraps.py': 'judge/wraps.py', 'builds/claims.py': 'judge/claims.py',
          'builds/covcmp.py': 'judge/covcmp.py', 'builds/fs_rdtsc.cpp': 'judge/rdtsc/fs_rdtsc.cpp', '../autocpp_judge/fs_shims.h': 'judge/fs_shims.h', '../autocpp_judge/fakedev_src/direct.h': 'judge/fakedev/direct.h',
          'toolbin/g++': 'judge/toolbin.sh', 'toolbin/gcc': 'judge/toolbin.sh'}
UPLOADED = ('out/hot_run.sh',)                                        # gate.py sends it itself, right before it runs
# 25.12: the parts of the judge that no gate sends (too large). On 23.12 a tidy job moved them away and four gates said only 'no judge'; a copy with links into another home gave a judge of 0 rows
KIT = ('cases.txt', 'recipes.txt', 'dict.txt', 'bsp_hybrid.exe', 'zdata/*', 'trap/*', 'fix_o/*.o', 'core_*/core_trap.a', 'core_*/gen_tk/*.cpp', 'covtool/g_patch.cpp', 'ingest/*/cases.tsv', '../autocpp_ora/o/*.o',
       '../autocpp_ora/rt_gcc/pre_gcc.h', '../autocpp_judge/o4fs*/*.o', '../laneE_scene/std_first.h', '../autocpp_gen/T/agents/sub/autocpp/autocpp/coverage_.py', '../autocpp_gen/T/agents/sub/fn_tools/ora/gen/g_000.cpp')
def kit_command(base): return 'cd %s && { for f in %s; do set -- $f; [ -e "$1" ] || echo "missing $f"; done; echo read; }' % (base, ' '.join(KIT))
def kit_missing(text): return [l[8:] for l in text.splitlines() if l.startswith('missing ')] if 'read' in text.split() else ['the judge folder itself']
def folder(rev): return 'out/sel_%s' % rev
def shared(): return [(os.path.join(FS, *t.split('/')), f) for f, t in SHARED.items()]
def own(): return [os.path.join(FS, *f.split('/')) for f in OWN]
def md5(data): return hashlib.md5(data.replace(b'\r', b'')).hexdigest()
def wanted(): return {f: md5(open(os.path.join(FS, *t.split('/')), 'rb').read()) for f, t in SHARED.items()}
def command(base): return 'cd %s && for f in %s; do echo "$(tr -d "\\r" < $f | md5sum | cut -c1-32) $f"; done' % (base, ' '.join(SHARED))
def differences(text, want):
    have = {p[1]: p[0] for p in (l.split() for l in text.splitlines()) if len(p) == 2}
    return ['%s %s' % (f, 'was not read' if f not in have else 'is not the one of the tree') for f in sorted(want) if have.get(f) != want[f]]
def unnamed(source):
    """scripts that a command of the gate starts on the machine and that are neither sent nor compared"""
    used = set(re.findall(r'(?:python3|bash) ((?:[A-Za-z_]+/)*[A-Za-z_0-9]+\.(?:py|sh))\b', source))
    good = set(SHARED) | set(UPLOADED) | {os.path.basename(f) for f in SHARED}
    return sorted(used - good)
def selftest():
    want = wanted(); text = ''.join('%s %s\n' % (m, f) for f, m in want.items())
    assert differences(text, want) == [], 'equal copies must pass'
    assert differences(text.replace(want['shard.sh'], '0' * 32), want) == ['shard.sh is not the one of the tree'], 'planted: an old copy must FAIL'
    assert len(differences('', want)) == len(want), 'planted: a machine that does not answer must FAIL'
    assert kit_missing('read\n') == [] and kit_missing('missing zdata/*\nread\n') == ['zdata/*'] and kit_missing(''), 'planted: a part that is away, a folder that is away'
    gate = open(os.path.join(HERE, 'gate.py'), encoding='utf-8').read(); assert unnamed(gate) == [], 'the gate runs scripts that are neither sent nor compared: %s' % unnamed(gate)
    plant = gate.replace('python3 %s/fastlist.py', 'python3 fastlist.py'); assert plant != gate and unnamed(plant) == ['fastlist.py'], 'planted: the list made by the copy on the machine must FAIL'
    print('helpers ok: %d files sent, %d compared, 5 plants caught' % (len(OWN), len(SHARED))); return 0
if __name__ == '__main__':
    if sys.argv[1:] == ['selftest']: sys.exit(selftest())
    if sys.argv[1:] == ['compare']:
        import lua_static_prove; bad = differences(lua_static_prove.ssh(command('~/bsp_ci/agents/faultsim')).stdout, wanted()); print('\n'.join(bad) or 'all %d equal' % len(SHARED)); sys.exit(bool(bad))
    print(__doc__); sys.exit(2)
