"""fnidx.py BUILD [PREV] (on big, ~/bsp_ci/agents/faultsim): FUNCTION-level change detection for fastlist.py (16.12 fault-sim agent 7).
fastlist compared object FILES: a generated object with 200 rows counted all 200 as changed when one function moved, and the 'coverage copies differ' test turned every build
with any change into LIGHT (critical set only: the change-impact rows never ran). Here every object of the build is disassembled once (objdump -dr -C, cached by the md5 of the
object in fnidx_cache/), giving per function: a hash of its normalised instructions (+ the object's data bytes) and the symbols it calls / takes the address of.
Dirty functions = new or different against PREV; propagated to their callers over the whole build's symbol graph, FNDEPTH (3) levels. Prints the dirty names, one a line (names of
x32::FnT<..>::adapt<.., &ns::name> adapters reduced to ns::name), to stdout; fastlist maps them to rows by the last component. Cache lines: sym<TAB>hash<TAB>callee;callee;.."""
import sys, os, re, hashlib, subprocess, collections
from concurrent.futures import ThreadPoolExecutor
H = os.path.expanduser('~/bsp_ci/agents/faultsim'); C = H + '/fnidx_cache'; os.makedirs(C, exist_ok=True)
def md5f(p): return hashlib.md5(open(p, 'rb').read()).hexdigest()
FN = re.compile(r'^[0-9a-f]+ <(.+)>:$'); INS = re.compile(r'^\s+[0-9a-f]+:\s+(.*)$'); REL = re.compile(r'^\s+[0-9a-f]+:\s+R_X86_64_\w+\s+(.+?)(?:[+-]0x[0-9a-f]+)?$')
def index(obj):
    m = md5f(obj); cf = C + '/' + m + '.tsv'
    if os.path.exists(cf): return open(cf, errors='replace').read()
    d = subprocess.run(['objdump', '-d', '-r', '-C', '--no-show-raw-insn', obj], capture_output=True, text=True, errors='replace').stdout
    s = subprocess.run(['objdump', '-s', obj], capture_output=True, text=True, errors='replace').stdout
    data = []; keep = False
    for l in s.splitlines():
        if l.startswith('Contents of section'): keep = not re.match(r'Contents of section \.(text|eh_frame|comment|note|debug|gnu)', l)
        if keep: data.append(l)
    dh = hashlib.md5('\n'.join(data).encode()).hexdigest()[:8]
    fns = {}; cur = None
    for l in d.splitlines():
        m_ = FN.match(l)
        if m_: cur = m_[1]; fns[cur] = [[], set()]; continue
        if cur is None: continue
        r = REL.match(l)
        if r: fns[cur][1].add(r[1]); fns[cur][0].append('R ' + re.sub(r'[+-]0x[0-9a-f]+$', '', r[1])); continue
        i = INS.match(l)
        if i: fns[cur][0].append(re.sub(r'\b[0-9a-f]+ <([^>+]*)(\+0x[0-9a-f]+)?>', r'<\1\2>', i[1]))   # absolute branch targets inside the function stay as <fn+off>: stable
    out = ''.join('%s\t%s\t%s\n' % (f, hashlib.md5('\n'.join(t).encode()).hexdigest()[:12], ';'.join(sorted(c))) for f, (t, c) in fns.items() if '\t' not in f) + '@data\t%s\t\n' % dh
    open(cf + '.tmp%d' % os.getpid(), 'w').write(out); os.replace(cf + '.tmp%d' % os.getpid(), cf); return out
def load(build):
    objs = sorted(f for f in os.listdir(H + '/builds/' + build + '/o') if f.endswith('.o')); fn = {}; OB = {}
    with ThreadPoolExecutor(int(os.environ.get('FNJ', '14'))) as ex:
        for o, txt in zip(objs, ex.map(lambda f: index(H + '/builds/%s/o/%s' % (build, f)), objs)):
            for l in txt.splitlines():
                p = l.split('\t')
                if len(p) == 3 and p[0] == '@data': OB.setdefault(o, {})['@data'] = p[1]
                elif len(p) == 3: fn[p[0]] = (p[1], p[2]); OB.setdefault(o, {})[p[0]] = p[1]      # same demangled name in two objects (inline/template copies): last wins; identical code gives identical hashes
    return fn, OB
def norm(f):   # a function symbol line has the return type of a template ('int game::callWith<int>(..)'), a relocation name does not: drop it so callers and callees meet
    g = f.replace('(anonymous namespace)', '@@'); d = 0; last = -1
    for i, ch in enumerate(g):
        if ch == '<': d += 1
        elif ch == '>': d -= 1
        elif ch == '(' and d == 0: break
        elif ch == ' ' and d == 0: last = i
    g = g[last + 1:] if last >= 0 else g
    return g.replace('@@', '(anonymous namespace)')
AD = re.compile(r'&(.+?)>\(x32::Cpu&\)\s*$')
def short(s):
    s = s.replace('(anonymous namespace)::', '')
    m = AD.search(s)
    if m: return m[1]
    if 'FnT<' in s: return ''
    s = re.sub(r'^(?:[\w:<>,* &]+? )?(?=[\w:~]+\()', '', s) if ' ' in s.split('(')[0] else s
    return s.split('(')[0]
if __name__ == '__main__':
    B = sys.argv[1]; P = sys.argv[2] if len(sys.argv) > 2 else None; (cur, cob), (prev, pob) = load(B), (load(P) if P else ({}, {}))
    dirty = {f for f, v in cur.items() if prev.get(f, (None,))[0] != v[0]}
    for o, d in cob.items():   # data bytes changed (a constant) while no function of the object changed its code: the whole object counts
        if d.get('@data') != pob.get(o, {}).get('@data') and not any(pob.get(o, {}).get(f) != h for f, h in d.items() if f != '@data'): dirty |= {f for f in d if f != '@data'}
    callers = collections.defaultdict(set)
    for f, (_, cs) in cur.items():
        for c in cs.split(';'):
            if c: callers[norm(c)].add(f)
    front = set(dirty); seen = set(dirty)
    for _ in range(int(os.environ.get('FNDEPTH', '3'))):
        nxt = set()
        for f in front: nxt |= callers.get(norm(f), set()) - seen
        # mangled/demangled mismatch: relocation names are demangled by -C too ('-r' with -C): same spelling as the symbol line
        seen |= nxt; front = nxt
    sys.stderr.write('fnidx: %d functions, %d dirty vs %s, %d with callers (depth %s)\n' % (len(cur), len(dirty), P, len(seen), os.environ.get('FNDEPTH', '3')))
    for f in sorted(seen): print(short(f))
