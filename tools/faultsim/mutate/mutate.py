"""mutate.py BUILD RES [K=20] [SEED=1] [--classes a,b] : TRUST of the fault sim, measured. Runs on big in ~/bsp_ci/agents/faultsim.
Known bug classes are put into COPIES of rows that the judge of BUILD (builds/BUILD, build_judge.sh) finds equal (RES = res.tsv of a sweep of that judge);
the copies are compiled and linked into a mutant judge, and the guarded judge runs on exactly those rows. Caught = the build refuses it (a static check:
static_assert of layouts / of by-value structures) or the judge says diff / crash / abi / died, or the guarded heap reports it only in our C++.
Classes (the operator; today's real misses are the seeds):
  conv      callRegisters(f, ecx, edx, ..) -> call(f, ecx, ..): edx dropped (the lane C quit crash, BCCB20); else call(f, X, ..) -> call(f, 0, ..): ecx lost
  offby1    the first `a < b` / `a > b` of a condition -> <= / >= ; else an integer constant k -> k + 1
  dropcheck the first one-line guard `if (..) return ..;` taken out (A06680: a missing bound)
  byvalue   the first pointer parameter `T* p` of a row taken by value (T p; p-> -> p.)
  ptrsize   a u32/s32 field the row reads, in its *_types.h, made a host pointer (void*): the field and everything after it move
  heap      operator_new(n) -> operator_new(n - 4): the block is 4 bytes short and the row writes past it
  uninit    the first `T x = 0;` / `struct {..} local_{};` of the row loses its initializer
Prints the table: class, mutants, caught by the build, caught by the judge, missed, inconclusive (no case compared), catch rate; out/mut_<SEED>/ keeps every mutant.
"""
import os, re, sys, random, subprocess, collections, json, time
a = [x for x in sys.argv[1:] if not x.startswith('--')]; opts = [x for x in sys.argv[1:] if x.startswith('--')]
BUILD, RES = a[0], a[1]; K = int(a[2]) if len(a) > 2 else 20; SEED = int(a[3]) if len(a) > 3 else 1
CAP = next((o.split('=', 1)[1] for o in opts if o.startswith('--cap=')), '')   # flight captures: cases start from real states + one boundary change (ORA_CAPTURE_EDGE)
O4 = os.environ.get('O4FS', os.path.expanduser('~/bsp_ci/agents/autocpp_judge/o4fs5'))   # judge objects: o4fs2 + cmp edges that fire, COM ecx rule, heap sizes, Rep-list restore (make_fsjudge.py o4fs5, 16.12 evening)
CLASSES = next((o.split('=', 1)[1].split(',') for o in opts if o.startswith('--classes=')), ['conv', 'offby1', 'dropcheck', 'byvalue', 'ptrsize', 'heap', 'uninit'])
H = os.path.expanduser('~/bsp_ci/agents/faultsim'); B = H + '/builds/' + BUILD; O = H + '/out/mut_%s_%d%s' % (BUILD, SEED, os.environ.get('MUT_TAG', '')); os.makedirs(O, exist_ok=True)
A = os.path.expanduser('~/bsp_ci/agents/autocpp_ora'); E = os.path.expanduser('~/bsp_ci/agents/laneE_scene')
F = ('-std=c++20 -I%s/rt_gcc -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -fno-aggressive-loop-optimizations -ffp-contract=off -fno-math-errno -fno-stack-protector '
     '-fcf-protection=none -fno-tree-vectorize -fpermissive -fno-pie -O1 -ftrivial-auto-var-init=pattern -include %s/std_first.h -include %s/rt_gcc/pre_gcc.h -include clean/pre_x64.h -Iclean -I. -Igs/src '
     '-Igs/src/modules/lua_cpp -Igs/src/modules/gui -Igs/src/modules/render_core -Igs/src/modules/ocean/include' % (A, E, A)).split()
# ---- rows: equal, with cases, in a generated / lane C text
equal = {}
for l in open(RES, encoding='utf-8', errors='replace'):
    p = l.rstrip('\n').split('\t')
    if len(p) > 4 and p[3] == 'equal' and p[4].isdigit() and int(p[4]) >= 20: equal[int(p[0], 16)] = p[1]
blocks = {}                                                  # va -> (file, start line, end line)
for d in sorted(os.listdir(B + '/clean/own')):
    if not d.startswith(('lanec_', 'generated_')): continue
    for f in sorted(os.listdir(B + '/clean/own/' + d)):
        if not re.search(r'_\d\d\.cpp$', f): continue
        p = 'clean/own/%s/%s' % (d, f); txt = open(B + '/' + p, encoding='utf-8', errors='replace').read(); L = txt.split('\n')
        mod = {int(m[1], 16): m[2] for m in re.finditer(r'\{0x([0-9A-F]+), "(\w+)", "', txt)}; marks = [(i, int(m[1], 16)) for i, x in enumerate(L) for m in [re.match(r'// ([0-9A-F]{6,7})$', x)] if m]
        for k, (i, va) in enumerate(marks):
            end = marks[k + 1][0] if k + 1 < len(marks) else next((j for j in range(len(L) - 1, i, -1) if L[j].startswith('x32::Rep rows') or L[j].startswith('}  // namespace')), len(L))
            if va in equal and mod.get(va) == equal[va]: blocks[va] = (p, i, end)          # the body the sweep judged is this one
print('# %d equal rows with >= 20 cases, %d of them in generated / lane C texts' % (len(equal), len(blocks)), flush=True)
# ---- operators: (lines of the block, whole file text, types text) -> (new lines, new types or None, what) or None
def first(L, rx, fn):
    for i, x in enumerate(L):
        if i == 0 or x.lstrip().startswith('//'): continue
        m = re.search(rx, x)
        if m: y = fn(m, x)
        else: continue
        if y is not None and y != x: return i, y, x.strip()[:100]
    return None
def op_conv(L, T):
    r = first(L, r'callRegisters(<[^>]*>)?\(([^,()]+(?:\([^()]*\))?), ([^,]+?), ([^,{}]+?)(, \{|\))', lambda m, x: x.replace(m[0], 'call%s(%s, %s%s' % (m[1] or '', m[2], m[3], m[5]), 1))
    if r: return r, None
    r = first(L, r'\bcall(<[^>]*>)?\(([^,()]+(?:\([^()]*\))?), ([^,{}()]+?)(, \{|\))', lambda m, x: None if m[3].strip() in ('0', '0u') else x.replace(m[0], 'call%s(%s, 0%s' % (m[1] or '', m[2], m[4]), 1))
    return (r, None) if r else None
def op_offby1(L, T):
    r = first(L, r'(\bif|\bwhile|\bfor)\s*\(.*?[^<>=-](<|>)[^<>=]', lambda m, x: re.sub(r'(?<=[^<>=-])(<|>)(?=[ ][^<>=])', lambda q: q[1] + '=', x, count=1) if not re.search(r'\w<\w', x.split('(', 1)[1][:3]) else None)
    if r: return r, None
    r = first(L, r'\+ (\d+)\b', lambda m, x: x.replace(m[0], '+ %d' % (int(m[1]) + 1), 1))
    return (r, None) if r else None
def op_dropcheck(L, T):
    r = first(L, r'^(\s*)if \((.*)\) return [^;]*;\s*$', lambda m, x: m[1] + '/* faultsim mutant: check dropped */')
    return (r, None) if r else None
def op_byvalue(L, T):
    m = re.match(r'(.*?\()(.*)(\)\s*\{\s*)$', L[1]) if len(L) > 1 else None
    if not m: return None
    q = re.search(r'\b((?:Object|Vtable|[A-Z]\w*)_?\w*)\* (\w+)', m[2])
    if not q or q[1] in ('u8', 'void', 'char'): return None
    name = q[2]; NL = list(L); NL[1] = m[1] + m[2].replace(q[0], '%s %s' % (q[1], name), 1) + m[3]
    for i in range(2, len(NL)): NL[i] = re.sub(r'\b%s->' % name, name + '.', NL[i]); NL[i] = re.sub(r'(?<![\w.>])%s(?=[,)])' % name, '&' + name, NL[i])
    return ('byvalue', NL, L[1].strip()[:100]), None
def op_ptrsize(L, T):
    if T is None: return None
    for fld in re.findall(r'->(field_[0-9A-F]+)\b', '\n'.join(L)):
        m = re.search(r'\n(\s+)(u32|s32) %s;' % fld, T)
        if m: return (0, L[0], 'field %s %s -> void*' % (m[2], fld)), T.replace(m[0], '\n%svoid* %s;' % (m[1], fld), 1)
    return None
def op_heap(L, T):
    r = first(L, r'operator_new(\w*)\(([^;]+?)\)(;|\)|,)', lambda m, x: x.replace(m[0], 'operator_new%s((%s) - 4)%s' % (m[1], m[2], m[3]), 1) if '- 4)' not in x else None)
    return (r, None) if r else None
def op_uninit(L, T):
    r = first(L, r'^(\s+)(s32|u32|s16|u16|u8|float|double|int) (\w+) = 0(?:u|\.0f)?;\s*$', lambda m, x: '%s%s %s;' % (m[1], m[2], m[3]))
    if r: return r, None
    r = first(L, r'\} (local_\w*)\{\};', lambda m, x: x.replace(m[0], '} %s;' % m[1]))
    return (r, None) if r else None
OPS = dict(conv=op_conv, offby1=op_offby1, dropcheck=op_dropcheck, byvalue=op_byvalue, ptrsize=op_ptrsize, heap=op_heap, uninit=op_uninit)
# ---- pick mutants
rnd = random.Random(SEED); rows = sorted(blocks); rnd.shuffle(rows); M = []
for cl in CLASSES:
    n = 0
    for va in rows:
        if n >= K: break
        p, s, e = blocks[va]; text = open(B + '/' + p, encoding='utf-8', errors='replace').read().split('\n'); L = text[s:e]
        tp = re.sub(r'_\d\d\.cpp$', '_types.h', p); T = open(B + '/' + tp, encoding='utf-8', errors='replace').read() if os.path.exists(B + '/' + tp) else None
        r = OPS[cl](L, T)
        if not r: continue
        (i, y, what), T2 = r
        if cl == 'byvalue': NL = y
        else: NL = list(L); NL[i] = y if isinstance(i, int) and i else NL[i]
        if cl != 'ptrsize' and NL == L: continue
        hit = None                                                  # reach marker: fs_hit(id) just before the changed line, when that line starts a statement
        if cl not in ('ptrsize', 'byvalue') and isinstance(i, int) and i > 0:
            prev = next((x for x in reversed(NL[:i]) if x.strip() and not x.strip().startswith('//')), '')
            if prev.rstrip().endswith((';', '{', '}')) and not NL[i].lstrip().startswith(('}', 'else', 'case ', 'default')):
                hit = len(M); NL = NL[:i] + ['%sfs_hit(%d);' % (re.match(r'\s*', NL[i])[0], hit)] + NL[i:]
        M.append(dict(cls=cl, va=va, hit=hit, var=(re.findall(r'(\w+)(?: = 0(?:u|\.0f)?|\{\});', what) or [''])[0] if cl == 'uninit' else '', file=p, types=tp if T2 else None, new='extern "C" void fs_hit(int);\n' + '\n'.join(text[:s] + NL + text[e:]), newtypes=T2, what=what)); n += 1
print('# mutants: ' + ', '.join('%s %d' % (c, sum(m['cls'] == c for m in M)) for c in CLASSES), flush=True)
# ---- batches: a file (and a types header) at most once in a batch
batches = []
for m in M:
    keys = {m['file']} | ({m['types']} if m['types'] else set())
    for b in batches:
        if not any(k in b['keys'] for k in keys): b['keys'] |= keys; b['m'].append(m); break
    else: batches.append(dict(keys=set(keys), m=[m]))
objs = [l.strip() for l in open(B + '/objs.txt') if l.strip()]
def objname(p): return 'o/' + p[len('clean/'):].replace('/', '_')[:-4] + '.o'
open(O + '/fs_hit.cpp', 'w').write('#include <cstdio>\n#include <cstdlib>\n#include <set>\nextern "C" void fs_hit(int id) { static std::set<int> s; if (!s.insert(id).second) return; const char* f = getenv("ORA_HIT_OUT"); if (!f) return; if (FILE* o = fopen(f, "a")) { fprintf(o, "%d\\n", id); fclose(o); } }\n')
subprocess.run(['g++', '-O1', '-c', O + '/fs_hit.cpp', '-o', O + '/fs_hit.o'], check=True)
res = []
for bi, b in enumerate(batches):
    D = '%s/b%d' % (O, bi); os.makedirs(D + '/src', exist_ok=True); jobs = []
    for m in b['m']:
        # the mutant text lives in a copy of the tree path so that its includes resolve: written beside the original as *_fsmut.cpp, the types header as an overlay folder
        src = B + '/' + m['file'][:-4] + '_fsmut%d.cpp' % bi; open(src, 'w', encoding='utf-8').write(m['new']); inc = []
        if m['newtypes']:
            ov = D + '/ov'; os.makedirs(ov, exist_ok=True); open(ov + '/' + os.path.basename(m['types']), 'w', encoding='utf-8').write(m['newtypes'])
            m['new2'] = m['new'].replace('#include "%s"' % os.path.basename(m['types']), '#include "%s/%s"' % (ov, os.path.basename(m['types'])))
            calls = re.sub(r'_types\.h$', '_calls.h', m['types']); ct = open(B + '/' + calls, encoding='utf-8', errors='replace').read().replace('#include "%s"' % os.path.basename(m['types']), '#include "%s/%s"' % (ov, os.path.basename(m['types'])))
            open(ov + '/' + os.path.basename(calls), 'w', encoding='utf-8').write(ct); m['new2'] = m['new2'].replace('#include "%s"' % os.path.basename(calls), '#include "%s/%s"' % (ov, os.path.basename(calls))); open(src, 'w', encoding='utf-8').write(m['new2'])
        m['obj'] = '%s/%s' % (D, os.path.basename(objname(m['file']))); m['src'] = src
        jobs.append((m, subprocess.Popen(['nice', '-n', '19', 'g++', *[f for f in F if f != '-w'], '-Wuninitialized', '-Wmaybe-uninitialized', '-c', src, '-o', m['obj']], cwd=B, stderr=subprocess.PIPE, text=True, errors='replace', env=dict(os.environ, LC_ALL='C'))))
    for m, p in jobs:
        err = p.communicate()[1]; os.remove(m['src']); m['built'] = p.returncode == 0
        if not m['built']: m['verdict'] = 'build'; m['detail'] = (re.findall(r'error: ([^\n]+)', err) or ['?'])[0][:140]
        elif m['cls'] == 'uninit' and m['var'] and re.search(r"['\u2018\"]%s(?:\.\w+)*['\u2019\"] (?:is|may be) used uninitialized" % re.escape(m['var']), err):   # the build's uninit lint (build_judge.sh uninit.txt, gate U1)
            m['built'] = False; m['verdict'] = 'build'; m['detail'] = 'uninit lint: ' + m['var']
    live = [m for m in b['m'] if m['built']]
    if live:
        gone = {objname(m['file']) for m in live}; L2 = [x for x in objs if x not in gone] + [m['obj'] for m in live]
        open(D + '/objs.txt', 'w').write('\n'.join(L2) + '\n')
        r = subprocess.run('cd %s && nice -n 19 g++ -no-pie -static -Wl,-Ttext-segment=0x70000000 -o %s/judge $(cat %s/objs.txt) $(ls $HOME/bsp_ci/agents/faultsim/fix_o/*.o 2>/dev/null) stubs.o $(cat defsym.txt) '
                           '$HOME/bsp_ci/agents/autocpp_judge/fsset/*.o $(ls o_cov/*.o 2>/dev/null || echo $HOME/bsp_ci/agents/autocpp_judge/o/cov/*.o) %s/fs_hit.o %s/g_patch.o %s/cmp.o '
                           '%s/rt.o %s/world.o %s/o/uc.o %s/batch.o -Wl,--whole-archive %s/o/core.a '
                           '-Wl,--no-whole-archive -Wl,--allow-multiple-definition -ldl -lpthread > %s/link.log 2>&1' % (B, D, D, O, O4, O4, O4, O4, A, O4, A, D), shell=True)
        if r.returncode:
            for m in live: m['verdict'] = 'infra'; m['detail'] = 'link'
            continue
        open(D + '/rows.lst', 'w').write(''.join('%08X\n' % m['va'] for m in live))
        env = dict(os.environ, JUDGE=B, ORA=D + '/judge', ORA_GUARD='1', ORA_FS_OUT=D + '/res.fs', ORA_SWITCHES=B + ('/sw.ini' if os.path.exists(B + '/sw.ini') else '/sw_all.txt'), FS_DATA=H + '/zdata', ORA_HIT_OUT=D + '/hit.txt', **({'ORA_CAPTURE': CAP, 'ORA_CAPTURE_EDGE': '1'} if CAP else {}))
        out = subprocess.run(['nice', '-n', '19', 'python3', H + '/orabatch.py', '--list', D + '/rows.lst', '-j', '12', '--timeout', '300', '--n', '80', '--tol', '1e-5'], env=env, capture_output=True, text=True, errors='replace').stdout
        V = {int(l.split('\t')[0], 16): l.split('\t') for l in out.splitlines() if re.match(r'[0-9A-F]{8}\t', l)}
        heap = {int(l.split('\t')[0], 16) for l in (open(D + '/res.fs', errors='replace') if os.path.exists(D + '/res.fs') else []) if '\tCPP\t' in l}
        os.path.exists(D + '/judge') and not os.environ.get('MUT_KEEP') and os.remove(D + '/judge')   # 150 MB per batch; big's disk is full (16.12). MUT_KEEP=1 keeps it
        hits = {int(x) for x in (open(D + '/hit.txt').read().split() if os.path.exists(D + '/hit.txt') else []) if x.isdigit()}
        for m in live:
            m['reached'] = None if m.get('hit') is None else m['hit'] in hits
            v = V.get(m['va']); m['verdict'] = 'heap' if m['va'] in heap else (v[3] if v else 'lost'); m['detail'] = (v[5] if v and len(v) > 5 else '')[:140]
    print('batch %d: %s' % (bi, ' '.join('%s:%08X=%s' % (m['cls'], m['va'], m['verdict']) for m in b['m'])), flush=True)
# ---- table
CAUGHT_J = {'diff', 'crash', 'abi', 'died', 'heap'}; IN = {'nocase', 'timeout', 'infra', 'lost', 'nobody', 'nofunc', 'equivalent'}
# equivalent mutants (16.12, coordinator: out of the denominator WITH a reason): mutate/equivalent.tsv lines "CLASS<TAB>VA<TAB>reason" (# comments)
EQ = {}
for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'equivalent.tsv'), encoding='utf-8') if os.path.exists(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'equivalent.tsv')) else []:
    q = l.rstrip('\n').split('\t')
    if len(q) >= 3 and not l.startswith('#'): EQ[(q[0], int(q[1], 16))] = q[2]
for m in M:
    if (m['cls'], m['va']) in EQ and m.get('verdict') not in CAUGHT_J | {'build'}: m['detail'] = 'equivalent: ' + EQ[(m['cls'], m['va'])]; m['verdict'] = 'equivalent'
json.dump([{k: v for k, v in m.items() if k not in ('new', 'new2', 'newtypes')} for m in M], open(O + '/mutants.json', 'w'), indent=0)
print('\nclass      mutants  build  judge  missed  unreached  inconcl.  caught/decided  caught/reached')
T = {}
for cl in CLASSES:
    G = [m for m in M if m['cls'] == cl]; nb = sum(m['verdict'] == 'build' for m in G); nj = sum(m['verdict'] in CAUGHT_J for m in G); ni = sum(m['verdict'] in IN for m in G)
    nu = sum(m['verdict'] not in CAUGHT_J | IN | {'build'} and m.get('reached') is False for m in G); nm = len(G) - nb - nj - ni - nu
    dec = len(G) - ni; rea = nb + nj + nm
    T[cl] = dict(mutants=len(G), build=nb, judge=nj, missed=nm, unreached=nu, inconclusive=ni, rate_decided=round(100.0 * (nb + nj) / dec, 1) if dec else None, rate_reached=round(100.0 * (nb + nj) / rea, 1) if rea else None)
    print('%-10s %7d %6d %6d %7d %10d %9d   %14s  %14s' % (cl, len(G), nb, nj, nm, nu, ni, '%.0f %%' % T[cl]['rate_decided'] if dec else '-', '%.0f %%' % T[cl]['rate_reached'] if rea else '-'))
json.dump(dict(build=BUILD, seed=SEED, k=K, cap=bool(CAP), classes=T, when=time.strftime('%Y-%m-%d %H:%M')), open(O + '/table.json', 'w'), indent=1)
print('\nmissed (reached or unknown):'); [print('  %s %08X %s: %s' % (m['cls'], m['va'], m['file'].split('/')[-1], m['what'])) for m in M if m['verdict'] not in CAUGHT_J | IN | {'build'} and m.get('reached') is not False]
print('equivalent (out of the denominator):'); [print('  %s %08X: %s' % (m['cls'], m['va'], m['detail'])) for m in M if m['verdict'] == 'equivalent']
print('unreached:'); [print('  %s %08X %s: %s' % (m['cls'], m['va'], m['file'].split('/')[-1], m['what'])) for m in M if m['verdict'] not in CAUGHT_J | IN | {'build'} and m.get('reached') is False]
