# gen.py - the code generators of src/x64/clean/own in ONE fixed order (16/12, build agent): agents commit tools and tables, this writes the output.
#   python -B tools/build/gen.py            run every step, in place; prints the files it changed (player.py step 'gen' runs this and commits them)
#   python -B tools/build/gen.py resolve    after a 'git merge' that stopped on generated files: resolve them mechanically, then run every step
# Order (each step is idempotent: run twice = no change the second time; a step never undoes an earlier one):
#   1. names   tools/build/name_generated.py apply <every generated_*, lanec_* folder>   game addresses -> game::exe:: names, auto rows in exe.tsv
#              tools/build/name_generated.py dedupe                                     auto rows whose address got a hand name: the code uses the hand name
#              (the G2 names agent adds its further passes here, e.g. values / vendor --keep-int, when they are merged)
#   2. k3      src/x64/k3/batches.txt: every batch file listed without 'applied' goes through k3/k3gen.py (sites found by line, else the nearest
#              site of the same target: a batch scanned on an older tree still applies), then the line gets 'applied <sha1 of the batch file>'
#   3. headers tools/build/exe_names.py   exe.tsv -> functions.h, globals.h, vtables.h, own/exe/addresses.h
# Inputs agents edit: src/game/exe/exe.tsv (names), src/x64/k3/batch*.tsv + batches.txt (K3), the generator tools. Output (do not edit by hand, do not
# resolve by hand): the call sites, thunks and names in own/generated_*, own/lanec_*, own/shared/k3_direct.h/.cpp, own/exe/addresses.h, the exe headers.
# resolve: exe.tsv / batches.txt / batch*.tsv = both sides' lines (union, .gitattributes merge=union does it already); a generated source = git merge-file
#   --ours (the other side's changes merge where they do not touch the same lines), then the K3 sites/thunks the other side made in it are made again
#   (per target: as many direct sites as base + both sides' new ones), k3_direct.h/.cpp = both sides' targets; then every step. Then build + checks.
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import collections, hashlib, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
X64 = ROOT + '/src/x64'; OWN = X64 + '/clean/own'; K3 = X64 + '/k3'; LIST = K3 + '/batches.txt'
REF_TREE = _OPS + '/agents/sub/autotrain_x'      # K3 owners check: the register test rows (as player.py REF_TREE)
GENERATED = re.compile(r'^src/x64/clean/own/(generated_|lanec_)|^src/x64/clean/own/shared/k3_direct\.(h|cpp)$|^src/x64/clean/own/exe/addresses\.h$|^src/game/exe/(functions|globals|vtables)\.h$')
TABLES = re.compile(r'^src/game/exe/exe\.tsv$|^src/x64/k3/(batches\.txt|batch\w*\.tsv)$')
if not os.environ.get('BSP_GAME_EXE') and not os.path.exists(ROOT + '/assets/ref/bsp_hybrid.exe'): os.environ['BSP_GAME_EXE'] = 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe'

def run(cmd, cwd=ROOT, env=None):
    r = subprocess.run([sys.executable, '-B'] + cmd, cwd=cwd, env=env, capture_output=True, text=True, errors='replace')
    tail = (r.stdout + r.stderr).strip().split('\n')[-1]
    print('  %s: %s' % (' '.join(os.path.basename(c) if i == 0 else c for i, c in enumerate(cmd[:2])), tail[:200]), flush=True)
    if r.returncode: sys.exit('gen: %s failed:\n%s' % (' '.join(cmd), (r.stdout + r.stderr)[-1500:]))
    return r.stdout

def git(*a): return subprocess.run(['git', '-C', ROOT] + list(a), capture_output=True, text=True, errors='replace').stdout
def folders(): return sorted(d for d in os.listdir(OWN) if d.startswith(('generated_', 'lanec_')) and os.path.isdir(OWN + '/' + d))
def sha(p): return hashlib.sha1(open(p, 'rb').read().replace(b'\r\n', b'\n')).hexdigest()

def k3_batches():
    lines = [l.rstrip('\n') for l in open(LIST)] if os.path.exists(LIST) else []
    env = dict(os.environ); env.setdefault('K3_ROWS', REF_TREE + '/clean/obj/t/reg/out_rows.txt')
    for i, l in enumerate(lines):
        p = l.split()
        if not p or p[0].startswith('#') or 'applied' in p: continue
        if not os.path.exists(K3 + '/' + p[0]): sys.exit('gen: k3/batches.txt names %s, which is missing' % p[0])
        out = run(['k3/k3gen.py', 'k3/' + p[0]], cwd=X64, env=env)
        m = re.search(r'(\d+) sites not found', out)
        if m and int(m[1]): sys.exit('gen: %s: %s sites not found (k3/k3gen.txt): scan the batch again on this tree' % (p[0], m[1]))
        lines[i] = '%s\tapplied\t%s' % (p[0], sha(K3 + '/' + p[0]))
        open(LIST, 'w', newline='\n').write('\n'.join(lines) + '\n')

# what the generators may write (17/12, lane E2: README.md files that were merely untracked got committed as gen output): tracked files only, in these paths
OUTPUTS = re.compile(GENERATED.pattern + r'|^src/game/exe/exe\.tsv$|^src/x64/k3/(batches|k3gen)\.txt$|^src/x64/clean/modules\.json$')
def changed_outputs():
    """{path: blob hash} of tracked declared outputs that differ from HEAD (never untracked files)"""
    names = [l for l in git('diff', '--name-only', 'HEAD', '--', 'src').splitlines() if OUTPUTS.search(l)]
    return {n: hashlib.sha1(open(ROOT + '/' + n, 'rb').read()).hexdigest() if os.path.exists(ROOT + '/' + n) else '-' for n in names}
def steps():
    before = changed_outputs()
    print('gen 1 names', flush=True)
    run(['tools/build/name_generated.py', 'apply'] + folders())
    run(['tools/build/name_generated.py', 'dedupe'])
    print('gen 2 k3', flush=True); k3_batches()
    print('gen 3 headers', flush=True); run(['tools/build/exe_names.py'])
    after = changed_outputs()
    changed = sorted(n for n, h in after.items() if before.get(n) != h)     # changed by these steps, declared outputs, tracked
    os.makedirs(ROOT + '/out', exist_ok=True); open(ROOT + '/out/gen_changed.txt', 'w').write('\n'.join(changed) + '\n')
    print('gen: %d files changed%s' % (len(changed), ''.join('\n  ' + c for c in changed[:20]) + ('\n  ...' if len(changed) > 20 else '')))
    return changed

# ---- resolve
SITE = re.compile(r'\b(?:callVia|callRegistersVia|callFloatVia|callFloatRegistersVia)(?:<[^;()]*?>)?\(k3_([0-9A-F]{8}),')
THUNK = re.compile(r'^extern "C" const x32::Fn k3a_([0-9A-F]{8}) = .*// K3 direct target$', re.M)
_fn = {}
def exe_fn():
    if not _fn:
        for f in (l.rstrip('\n').split('\t') for l in open(ROOT + '/src/game/exe/exe.tsv', encoding='utf-8')):
            if f[0] == 'fn' and len(f) > 2: _fn.setdefault(int(f[1], 16), []).append(f[2])
    return _fn
def stage(n, path): return subprocess.run(['git', '-C', ROOT, 'show', ':%d:%s' % (n, path)], capture_output=True).stdout.decode('latin1')
def redo_k3(path, text, base, ours, theirs):
    """the direct sites/thunks theirs added to this file and the 'ours' resolution dropped: made again, same text as k3gen writes"""
    want = collections.Counter(SITE.findall(ours)); want.update(SITE.findall(theirs)); want.subtract(SITE.findall(base))
    have = collections.Counter(SITE.findall(text)); L = text.split('\n')
    form = {'call': 'callVia', 'callRegisters': 'callRegistersVia', 'callFloat': 'callFloatVia', 'callFloatRegisters': 'callFloatRegistersVia'}
    for a, n in want.items():
        if n <= have[a]: continue
        v = int(a, 16); names = ''.join('|' + re.escape('game::exe::fn::' + x) + r'(?![\w:])' for x in exe_fn().get(v, []))
        pat = re.compile(r'(?<![\w.>])(call|callRegisters|callFloat|callFloatRegisters)\s*(<[^;()]*>)?\s*\(\s*(0x0*%X(?=u?\b)|0x0*%x(?=u?\b)%s)(u?)' % (v, v, names))
        sub = lambda m: '%s(k3_%s, %s%s' % (form[m[1]], a, m[3], m[4]) if m[1].startswith('callFloat') else '%s<%s>(k3_%s, %s%s' % (form[m[1]], m[2][1:-1].strip() if m[2] else 'u32', a, m[3], m[4])
        for _ in range(n - have[a]):                                            # the same rewrite as k3gen.py, on the first site of A that is not direct yet
            i = next((i for i, l in enumerate(L) if pat.search(l)), None)
            if i is None: print('  resolve: %s: a direct site of k3_%s could not be placed: apply its batch again' % (path, a)); break
            L[i] = pat.sub(sub, L[i], count=1)
    t = '\n'.join(L); miss = [l for l in THUNK.findall(theirs) if l not in THUNK.findall(t)]
    for a in miss:                                                              # theirs' thunk line, after the same table end as in theirs
        line = next(l for l in theirs.split('\n') if THUNK.match(l) and 'k3a_%s ' % a in l)
        tl = theirs.split('\n'); k = tl.index(line); end = next(j for j in range(k, -1, -1) if re.match(r'\s*\};', tl[j]))
        ctx = tl[end - 1].strip(); L = t.split('\n')
        j = next((j for j in range(len(L) - 1) if re.match(r'\s*\};', L[j + 1]) and L[j].strip() == ctx), None)
        if j is None: print('  resolve: %s: thunk k3_%s: table not found, run the batch again' % (path, a)); continue
        j += 1
        while j + 1 < len(L) and THUNK.match(L[j + 1]) and L[j + 1] < line: j += 1
        L.insert(j + 1, line); t = '\n'.join(L)
    if 'own/shared/k3_direct.h' not in t and SITE.search(t) and '#include "own/shared/k3_direct.h"' in theirs and '#include "own/shared/k3_direct.h"' not in t:
        L = t.split('\n'); k = next((i for i, l in enumerate(L) if l.startswith('#include') or l.startswith('#pragma once')), 0)
        L.insert(k + 1, next(l for l in theirs.split('\n') if l.startswith('#include "own/shared/k3_direct.h"'))); t = '\n'.join(L)
    return t

def resolve():
    conflicted = [l for l in git('diff', '--name-only', '--diff-filter=U').splitlines() if l]
    if not conflicted: print('gen resolve: no conflicted files')
    other = [p for p in conflicted if not (GENERATED.search(p) or TABLES.search(p))]
    if other: sys.exit('gen resolve: conflicts outside the generated files and tables, resolve these by hand first:\n  ' + '\n  '.join(other))
    targets = set()
    for p in conflicted:
        base, ours, theirs = stage(1, p), stage(2, p), stage(3, p)
        if TABLES.search(p):                                                    # union: ours' lines, then theirs' new lines in their order
            ol = ours.split('\n'); bl = set(base.split('\n')); seen = set(ol)
            t = '\n'.join(ol + [l for l in theirs.split('\n') if l not in seen and l not in bl])
            if p.endswith('batches.txt'):                                       # one line per batch; 'applied' wins (its sites come back through redo_k3)
                best = {}
                for l in t.split('\n'):
                    k = l.split('\t')[0]
                    if k not in best or 'applied' in l: best[k] = l
                t = '\n'.join(best.values())
        elif p.endswith(('k3_direct.h', 'k3_direct.cpp')):
            targets |= set(re.findall(r'k3_([0-9A-F]{8})\(x32::Cpu& c\);', ours + theirs)) | set(re.findall(r'k3a_([0-9A-F]{8})\}', ours + theirs)); t = ours
        elif p.endswith('addresses.h') or p.startswith('src/game/exe/'): t = ours     # written again from exe.tsv in step 3
        else:
            fs = [ROOT + '/out/gen_resolve/' + n for n in ('ours', 'base', 'theirs')]; os.makedirs(ROOT + '/out/gen_resolve', exist_ok=True)
            for f, s in zip(fs, (ours, base, theirs)): open(f, 'w', encoding='latin1', newline='').write(s)
            t = redo_k3(p, subprocess.run(['git', 'merge-file', '--ours', '-p'] + fs, capture_output=True).stdout.decode('latin1'), base, ours, theirs)
        open(ROOT + '/' + p, 'w', encoding='latin1', newline='').write(t)
    if targets:                                                                 # k3_direct.h/.cpp: both sides' targets, written by k3gen (empty batch)
        h = OWN + '/shared/k3_direct.h'; t = open(h, encoding='latin1').read()
        t += '\n' + '\n'.join('void k3_%s(x32::Cpu& c); extern const x32::Fn k3a_%s;' % (a, a) for a in sorted(targets)) + '\n'
        open(h, 'w', encoding='latin1', newline='\n').write(t); open(ROOT + '/out/gen_resolve/empty.tsv', 'w').close()
        env = dict(os.environ); env.setdefault('K3_ROWS', REF_TREE + '/clean/obj/t/reg/out_rows.txt')
        run(['k3/k3gen.py', ROOT + '/out/gen_resolve/empty.tsv'], cwd=X64, env=env)
    steps()
    subprocess.run(['git', '-C', ROOT, 'add', '--'] + conflicted)
    print('gen resolve: %d files resolved; build (player.py) and commit the merge' % len(conflicted))

if __name__ == '__main__':
    if sys.argv[1:] == ['resolve']: resolve()
    elif not sys.argv[1:]: steps()
    else: sys.exit('usage: python -B tools/build/gen.py [resolve]   (see the head of this file)')
