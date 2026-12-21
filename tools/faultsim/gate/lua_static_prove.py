#!/usr/bin/env python3
"""lua_static_prove.py - proof tool for the judge artifact 'write-only function-local static' of the lua_cpp wrappers (LUA-S00, 19.12.2026).

The class. A hand-written lua_cpp wrapper (BindingCall body, own/script/*.cpp, ROW(0xVA, ...)) is in the exe
      test byte [G], M ; jne join ; or dword [G], R ; push "luakod" ; call 41E870 (String ctor) ; mov [S], 0 ; free the temp String (419CC0, BD1510) ; join:
i.e. on its FIRST call only it builds a temp String "luakod", frees it and stores 0 in a function-local static S (G = its guard word, bit M). Nothing reads S. Our C++ has no such
static. The judge fills G with made-up bits, so in about half of the cases the exe takes that path and the C++ does not; the first difference is then either
'pool: only the exe takes a block of N bytes' (the temp String) or 'memory global S|G: ... exe 00000000 ... the exe writes it last in block 41E8BC'.

TWO artifacts hide behind the first diffs of these rows (found by LUA-S00):
  (1) the write-only static above: first diff 'memory global S|G: ... exe 00000000 ...';
  (2) the pool singleton: every String of the game takes its pool through 419CC0, which builds the singleton (operator new 8AD4A0 = 9098400 bytes) when the global 1090AA8 is 0. The judge's
      normal start state has it (0D001FF0), explore's changes zero it in some cases, and the first diff is then 'pool: only the exe takes a block of 9098400 bytes'. NOT the luakod String
      (that one is taken and given back, +7 -7, and cancels in the pool compare). The old gate1095 text 'pool block = temp String' was wrong about that; the rows are still artifacts.
The proof has four parts, all taken from the exe (no blanket waiver):
  A  static analysis of the exe (capstone), per row:   the guard test / the 'or' that sets it / the store [S] are found; everything between the 'or' and the join is ONLY the
     'luakod' String build + free (calls 41E870 with push D11294 = "luakod", 419CC0, BD1510), stores to the stack frame, the one store of 0 into S and the 'or' on G - no other
     store to global data, no other call; the string at D11294 is "luakod".
  B  raw scan:  the 4 bytes of S occur exactly once in the exe image and that occurrence is the operand of the store of A (so no instruction reads S); the references to G are listed
     (test / or in this wrapper, 'and' in the atexit stub, other bits of the same word in neighbour wrappers).
  C  judge, default start states (N cases):   the first difference must be one of the two artifacts (pool block of 9098400 bytes + 419CC0 pattern checked in the exe / memory global S or G, exe 0).
  D  judge with ORA_PRESET="G|=M,1090AA8?=0D001FF0" (judge object o4fs33, judge/eps/patch_preset.py): every case the judge runs starts with that bit set, as if the wrapper had run before, so the exe skips the first-call path of A
     (explore/boundary, which search the row's branches, run without the preset; the cases they keep are run with it).
     The row must then be EQUAL with >= 100 cases and 0 heap findings in our C++ (all else - results, calls, memory, pool - is compared). A row that differs for another reason
     (a real argument bug, an exe fault on a made-up string) stays diff here and is NOT waived: it is printed with its first diff.
  Planting (done once, REPORT.md of LUA-S00): a wrapper changed to return another value is still 'diff' in D.

Use (Windows PC; ssh to big from faultsim_data/bsp_big.env; never runs the game):
  python tools/faultsim/gate/lua_static_prove.py analyze VA...          A + B only (no ssh): prints static / guard / bit and the proof lines
  python tools/faultsim/gate/lua_static_prove.py build NAME             builds the judge of this worktree's HEAD on big as builds/NAME (NAME = a new dir per worker, e.g. g_luas01)
  python tools/faultsim/gate/lua_static_prove.py judge NAME VA... [--n N] [--hosts big:6]   C + D on big (default N=300)
  python tools/faultsim/gate/lua_static_prove.py prove NAME VA... [--n N] [--write]         A+B+C+D; --write adds the known.tsv lines of the PROVEN rows and deletes them from
                                                                          open_baseline.tsv; the others are listed with their first non-artifact diff (real finding: do not waive)
  python tools/faultsim/gate/lua_static_prove.py sweep NAME [--n N]       U3w of the gate: every known.tsv wostatic row judged with all guard bits set (must be equal; a changed wrapper fails)
  python tools/faultsim/gate/lua_static_prove.py check                  re-checks A+B of every 'wostatic=' line of known.tsv against the exe (test_rules.py calls this)
  python tools/faultsim/gate/lua_static_prove.py selftest               planted checks of A+B (a read of S, a foreign store, a foreign call must fail)
VA... may also be '@file' (one VA a line, first TAB column, '#' lines and a 'va' head ignored) e.g. @.../batches_1219/LUA-S01/rows.tsv
"""
import os, re, struct, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__)); FS = os.path.dirname(HERE)
EXES = (os.path.join(HERE, '..', '..', '..', 'assets', 'ref', 'bsp_hybrid.exe'), r'C:\BSP\BSP_Source\assets\ref\bsp_hybrid.exe')
KNOWN = os.path.join(HERE, 'known.tsv'); OPEN = os.path.join(HERE, 'open_baseline.tsv')
POOL_GLOBAL = 0x1090AA8; POOL_SIZE = 0x8AD4A0; POOL_PRESET = '1090AA8?=0D001FF0'   # the pool singleton of the exe (419CC0) and the value the judge's normal start state has for it
STR_LUAKOD = 0xD11294; STRING_CTOR = 0x41E870; ALLOWED_CALLS = {0x41E870, 0x419CC0, 0xBD1510}
R = '~/bsp_ci/agents/faultsim'

# ---------------------------------------------------------------- exe image
class Exe:
    def __init__(self, path=None):
        path = path or next((p for p in EXES if os.path.exists(p)), None)
        if not path: raise SystemExit('lua_static_prove: no bsp_hybrid.exe (assets/ref or C:\\BSP\\BSP_Source\\assets\\ref)')
        self.d = open(path, 'rb').read(); pe = struct.unpack_from('<I', self.d, 0x3c)[0]
        ns, osz = struct.unpack_from('<H', self.d, pe + 6)[0], struct.unpack_from('<H', self.d, pe + 20)[0]; self.base = struct.unpack_from('<I', self.d, pe + 52)[0]
        o = pe + 24 + osz; self.secs = []
        for i in range(ns):
            _, vs, va, rs, rp = struct.unpack_from('<8sIIII', self.d, o + 40 * i); self.secs.append((va + self.base, vs, rp, rs))
    def off(self, va):
        for a, vs, rp, rs in self.secs:
            if a <= va < a + max(vs, rs): return rp + va - a
        return None
    def va(self, off):
        for a, vs, rp, rs in self.secs:
            if rp <= off < rp + rs: return a + off - rp
        return None
    def read(self, va, n):
        o = self.off(va); return self.d[o:o + n] if o is not None else b''
    def refs(self, word):   # every VA at which the 4 bytes of 'word' occur in the file image (raw scan, unaligned too)
        pat = struct.pack('<I', word); out = []; i = self.d.find(pat)
        while i >= 0:
            v = self.va(i); out.append(v if v is not None else -i); i = self.d.find(pat, i + 1)
        return out

def _cs():
    try: import capstone
    except ImportError: return None
    m = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); m.detail = False; return m

# ---------------------------------------------------------------- A + B
_ABS = r'\[(0x[0-9a-f]+)\]'
_LOW = {'al': 'eax', 'cl': 'ecx', 'dl': 'edx', 'bl': 'ebx'}
def _val(tok, regs):
    tok = tok.strip()
    if re.fullmatch(r'-?0x[0-9a-f]+|-?\d+', tok): return int(tok, 0) & 0xFFFFFFFF
    if tok in _LOW: v = regs.get(_LOW[tok]); return None if v is None else v & 0xFF
    return regs.get(tok)
def _step(i, regs):   # tiny tracker of simple register values (xor r,r / mov r,imm / or r,imm / lea r,[r2+imm] / ...); calls clobber eax ecx edx; anything else drops the register
    m, o = i.mnemonic, i.op_str; p = [x.strip() for x in o.split(',')] if '[' not in o or m == 'lea' else None
    if m == 'call':
        for r in ('eax', 'ecx', 'edx'): regs.pop(r, None); return
    if m in ('push', 'pop', 'cmp', 'test', 'jmp', 'ret') or m.startswith('j'):
        if m == 'pop': regs.pop(o.strip(), None)
        return
    if m == 'lea':
        r, mem = [x.strip() for x in o.split(',', 1)]; g = re.fullmatch(r'(?:dword ptr )?\[([a-z]{3})\s*([+-])\s*(0x[0-9a-f]+|\d+)\]', mem)
        if g and g[1] in regs: regs[r] = (regs[g[1]] + (1 if g[2] == '+' else -1) * int(g[3], 0)) & 0xFFFFFFFF
        else: regs.pop(r, None)
        return
    if m == 'xor' and p and len(p) == 2 and p[0] == p[1]: regs[p[0]] = 0; return
    if m in ('mov', 'or', 'and', 'add', 'sub') and p and len(p) == 2 and re.fullmatch(r'e[a-ds][xip]|e[sd]i|ebp|[a-d][lh]', p[0]) and not p[0].startswith('byte'):
        v = _val(p[1], regs); a = regs.get(p[0])
        if m == 'or' and v == 0xFFFFFFFF: regs[p[0]] = v; return
        if m == 'and' and v == 0: regs[p[0]] = 0; return
        if m == 'mov': regs[p[0]] = v if v is not None else regs.pop(p[0], None)
        elif v is None or a is None: regs.pop(p[0], None)
        else: regs[p[0]] = {'or': a | v, 'and': a & v, 'add': a + v, 'sub': a - v}[m] & 0xFFFFFFFF
        if regs.get(p[0]) is None: regs.pop(p[0], None)
        return
    if i.op_str and ',' in i.op_str:
        d = [x.strip() for x in i.op_str.split(',')][0]
        if re.fullmatch(r'e[a-ds][xip]|e[sd]i|ebp', d): regs.pop(d, None)


def classify_refs(exe, cs, word):
    """Every raw occurrence of the 4 bytes of 'word' in the exe image: 'operand' (some instruction that covers it shows the value as an address / immediate), 'coincidence' (inside .text, no
    instruction shows the value: bytes of other operands, e.g. 80 79 F8 00 = cmp byte [ecx-8], 0), 'data' (outside .text: a table or a pointer; never excused)."""
    txt = exe.secs[0]; out = []; hexs = '0x%x' % word
    for r in exe.refs(word):
        if r < 0 or not (txt[0] <= r < txt[0] + txt[1]): out.append((r, 'data', '')); continue
        kind = 'coincidence'; shown = None; seen = []
        for st in range(r - 8, r + 1):
            for x in cs.disasm(exe.read(st, 15), st):
                if x.address == st and st <= r < st + x.size:
                    if hexs in x.op_str: kind = 'operand'; shown = '%s %s' % (x.mnemonic, x.op_str); break
                    if st == r or r - st <= 3: seen.append('%s %s' % (x.mnemonic, x.op_str))
                break
            if shown: break
        out.append((r, kind, shown or (seen[0] if seen else '?')))
    return out

def pool_singleton(exe, cs=None):
    """The second artifact: 419CC0 (the pool of every String of the game) builds the pool singleton when the global 1090AA8 is 0: cmp [1090AA8],0 / jne / push 8AD4A0 / call BF681B (operator new).
    Returns (ok, text). The judge's explored cases zero that word; the exe then takes a block of 9098400 bytes (= 8AD4A0) that the C++ pool never takes."""
    cs = cs or _cs(); ins = list(cs.disasm(exe.read(0x419CC0, 0x90), 0x419CC0)); txt = [(i.mnemonic, i.op_str) for i in ins]
    want = [('cmp', 'dword ptr [0x1090aa8], 0'), ('push', '0x8ad4a0'), ('call', '0xbf681b')]; pos = 0
    for m, o in txt:
        if pos < len(want) and (m, o) == want[pos]: pos += 1
    return pos == 3, '419CC0: %s' % ('cmp [1090AA8],0 ... push 8AD4A0 (9098400 bytes) / call BF681B = the lazy pool singleton' if pos == 3 else 'pattern of the lazy pool singleton NOT found')

class Proof:
    def __init__(self, va): self.va = va; self.ok = False; self.why = []; self.S = self.G = self.M = None; self.info = []
    def fail(self, t): self.why.append(t); return self
    def __repr__(self): return '%08X %s' % (self.va, ('OK static=%X guard=%X bit=%X' % (self.S, self.G, self.M)) if self.ok else 'NOT PROVEN: ' + '; '.join(self.why))

def analyze(exe, va, cs=None, scan=240, pat_exe_bytes=None):
    """Parts A and B for the wrapper at VA. Returns Proof (.ok, .S static, .G guard word, .M guard bit, .info lines)."""
    pr = Proof(va); cs = cs or _cs()
    if cs is None: return pr.fail('python capstone missing (pip install capstone)')
    code = exe.read(va, 0x800)
    if not code: return pr.fail('no code at VA')
    ins = list(cs.disasm(code, va)); regs = {}; k = 0; found = None
    while k < len(ins) and k < 400 and ins[k].address < va + 0x800:
        i = ins[k]; g = re.fullmatch(r'byte ptr ' + _ABS + r', (0x[0-9a-f]+|\d+|[abcd]l)', i.op_str) if i.mnemonic == 'test' else None
        if g:   # the jne may come after 'lea'/'mov' (they keep the flags): test byte [G], 1 / lea edi, [esi+2] / jne join
            q = k + 1
            while q < len(ins) and q < k + 4 and ins[q].mnemonic in ('lea', 'mov'): _step(ins[q], regs); q += 1
            if q < len(ins) and ins[q].mnemonic in ('jne', 'jnz'):
                mk = _val(g[2], regs)
                if mk is None or not mk: return pr.fail('guard test mask %s at %X is not a known bit' % (g[2], i.address))
                found = (q - 1, int(g[1], 16), mk); break
        _step(i, regs); k += 1
        if i.mnemonic == 'ret': break
    if not found: return pr.fail('no "test byte [G], bit / jne" guard test in the first 0x800 bytes')
    k, G, M = found; jne = ins[k + 1]; join = int(jne.op_str, 0)
    pr.G, pr.M = G, M
    # the 'or dword [G], R' that sets the guard, then the region up to the join
    region = []; S = None; ors = 0; calls = []; strpush = False; bad = []
    j = k + 2
    while j < len(ins) and ins[j].address < join:
        i = ins[j]; region.append(i); j += 1
    if j >= len(ins) or not region: return pr.fail('join label %X not reached' % join)
    # registers at the guard test: ins[:k+2] already stepped up to the test (k); step the jne (nothing) then walk the region
    for i in region:
        m, o = i.mnemonic, i.op_str
        mm = re.fullmatch(r'dword ptr ' + _ABS + r', (\S+)', o)
        if m == 'or' and mm and int(mm[1], 16) == G:
            r = _val(mm[2], regs)
            if r is None: bad.append('or [G] with an unknown operand %s at %X' % (mm[2], i.address))
            elif not (r & M) == M: bad.append('or [G], %X does not set bit %X at %X' % (r, M, i.address))
            ors += 1
        elif m == 'mov' and mm and not o.startswith('dword ptr [e'):   # store to absolute data
            a = int(mm[1], 16); v = _val(mm[2], regs)
            if S is not None: bad.append('second store to global data %X at %X' % (a, i.address))
            elif v != 0: bad.append('store to %X at %X is not a known 0 (%s)' % (a, i.address, mm[2]))
            else: S = a; pr.info.append('store: %X  mov [%X], %s (=0)' % (i.address, a, mm[2])); pr.store_at = i.address; pr.store_len = i.size
        elif m == 'push' and o.strip() == hex(STR_LUAKOD): strpush = True
        elif m == 'call':
            t = int(o, 0) if re.fullmatch(r'0x[0-9a-f]+', o) else None
            if t not in ALLOWED_CALLS: bad.append('call %s at %X is not the temp String build/free' % (o, i.address))
            calls.append(t)
        elif m in ('mov', 'lea', 'cmp', 'add', 'sub', 'test', 'push', 'or', 'and', 'xor') or (m.startswith('j') and re.fullmatch(r'0x[0-9a-f]+', o) and va < int(o, 0) <= join):
            if '[' in o and re.search(r'\[0x[0-9a-f]+\]', o) and m in ('mov', 'add', 'sub', 'or', 'and', 'xor'):
                dst = o.split(',')[0]
                if re.search(r'\[0x[0-9a-f]+\]', dst): bad.append('write to global data "%s %s" at %X' % (m, o, i.address))
            if m in ('mov', 'add', 'sub', 'or', 'and', 'xor', 'cmp', 'test'):   # a read of absolute data other than the guard would be a different state
                src = o.split(',', 1)[1] if ',' in o else ''
                if re.search(r'\[0x[0-9a-f]+\]', src): bad.append('read of global data "%s %s" at %X' % (m, o, i.address))
        else: bad.append('unexpected %s %s at %X' % (m, o, i.address))
        _step(i, regs)
    if ors != 1: bad.append('%d "or [G]" in the first-call path (want 1)' % ors)
    if not strpush: bad.append('no push of D11294')
    if calls.count(STRING_CTOR) != 1: bad.append('String ctor 41E870 called %d times (want 1)' % calls.count(STRING_CTOR))
    if exe.read(STR_LUAKOD, 7) != b'luakod\0': bad.append('D11294 is not "luakod"')
    if S is None: bad.append('no store of 0 into a static')
    if bad: pr.why += bad; pr.S = S; return pr
    pr.S = S
    # B: raw scan. S occurs exactly once and that is the operand of the store; G references are classified
    cl = classify_refs(exe, cs, S); ops = [c for c in cl if c[1] == 'operand']; dat = [c for c in cl if c[1] == 'data']
    if dat: return pr.fail('static %X occurs outside .text (a pointer table?) at %s' % (S, ' '.join('%X' % c[0] for c in dat)))
    if len(ops) != 1: return pr.fail('static %X is an instruction operand %d times (want 1: the store): %s' % (S, len(ops), ' | '.join('%X %s' % (c[0], c[2]) for c in ops)))
    if not (pr.store_at < ops[0][0] < pr.store_at + pr.store_len): return pr.fail('the one operand reference of %X (%X) is not the store at %X' % (S, ops[0][0], pr.store_at))
    pr.info.append('static %X: %d raw occurrence(s) in the exe, 1 instruction operand = the store at %X%s' % (S, len(cl), ops[0][0], (' (other raw hits are byte coincidences inside other instructions: ' + '; '.join('%X in "%s"' % (c[0], c[2]) for c in cl if c[1] == 'coincidence') + ')') if len(cl) > 1 else ''))
    grefs = exe.refs(G); desc = []
    for r in grefs:
        if r < 0: desc.append('file+%X(not mapped)' % -r); continue
        d = None
        for back in range(1, 7):
            st = r - back; c = exe.read(st, 12)
            for x in cs.disasm(c, st):
                if x.address == st and st < r < st + x.size and ('[0x%x]' % G) in x.op_str: d = '%X %s %s' % (x.address, x.mnemonic, x.op_str)
                break
            if d: break
        desc.append(d or '%X ?' % r)
    pr.info.append('guard %X: %d occurrences: %s' % (G, len(grefs), ' | '.join(desc)))
    pr.ok = True; pr.grefs = desc; return pr

# ---------------------------------------------------------------- rows / files
def read_vas(args):
    out = []
    for a in args:
        if a.startswith('@'):
            for l in open(a[1:], encoding='utf-8'):
                t = l.split('\t')[0].strip()
                if re.fullmatch(r'[0-9A-Fa-f]{8}', t): out.append(t.upper())
        else:
            if not re.fullmatch(r'[0-9A-Fa-f]{6,8}', a): raise SystemExit('lua_static_prove: bad row address %r' % a)
            out.append(a.upper().zfill(8))
    return out

def known_lines():
    return [l.rstrip('\n') for l in open(KNOWN, encoding='utf-8')]

def check_known(exe=None, verbose=True):
    """A + B for every known.tsv line with wostatic=S guard=G: the exe analysis must find exactly that static and guard word. Returns the list of problems."""
    exe = exe or Exe(); cs = _cs(); probs = []; n = 0
    if cs is None: return ['capstone missing']
    for l in known_lines():
        if l.startswith('#'): continue
        m = re.search(r'wostatic=([0-9A-F]{6,8})\s+guard=([0-9A-F]{6,8})', l)
        if not m: continue
        va = int(l.split('\t')[0], 16); pr = analyze(exe, va, cs); n += 1
        if not pr.ok: probs.append('%08X: %r' % (va, pr))
        elif pr.S != int(m[1], 16) or pr.G != int(m[2], 16): probs.append('%08X: known.tsv says static %s guard %s, the exe says %X / %X' % (va, m[1], m[2], pr.S, pr.G))
    if verbose: print('lua_static_prove check: %d wostatic lines, %d problems' % (n, len(probs)))
    return probs

# ---------------------------------------------------------------- big / judge
def _big():
    e = os.environ.get('BSP_BIG'); f = r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\faultsim_data\bsp_big.env'
    if e: return e
    if os.path.exists(f):
        for l in open(f):
            if l.startswith('BSP_BIG='): return l.split('=', 1)[1].strip()
    return 'big'
def ssh(cmd, timeout=None): return subprocess.run(['ssh', '-o', 'BatchMode=yes', _big(), cmd], capture_output=True, text=True, errors='replace', timeout=timeout)

def tree_root(): return subprocess.run(['git', '-C', HERE, 'rev-parse', '--show-toplevel'], capture_output=True, text=True).stdout.strip()

def build(name):
    """Judge of this worktree's HEAD on big as builds/NAME: the gate's U1 recipe (git archive of src/x64/clean, src/game through vendor_map.tsv, d3d9; the tree's build_judge.sh)."""
    import io, tarfile, tempfile
    root = tree_root(); rev = subprocess.run(['git', '-C', root, 'rev-parse', 'HEAD'], capture_output=True, text=True).stdout.strip(); T = tempfile.mkdtemp(prefix='luas_'); tars = []
    for k, (pre, tree) in enumerate([('clean', rev + ':src/x64/clean'), ('gs/src', None), ('sg', rev + ':src/game'), ('d3d9', rev + ':src/x64/d3d9')]):
        p = os.path.join(T, 'gate_%s_%d.tar' % (name, k)); tars.append(p)
        if tree is None:
            mp = dict(l.rstrip('\n').split('\t') for l in subprocess.run(['git', '-C', root, 'show', rev + ':src/game/vendor_map.tsv'], capture_output=True, text=True, encoding='utf-8').stdout.splitlines() if l and not l.startswith('#'))
            back = {g: v for v, g in mp.items()}; raw = subprocess.run(['git', '-C', root, 'archive', '--format=tar', rev, 'src/game', 'src/shared', 'src/entry_x64'], capture_output=True).stdout
            with tarfile.open(fileobj=io.BytesIO(raw)) as a, tarfile.open(p, 'w') as o:
                for m in a:
                    if m.isfile() and m.name in back: m.name = 'gs/src/' + back[m.name]; o.addfile(m, a.extractfile(m))
        elif subprocess.run(['git', '-C', root, 'archive', '--format=tar', '--prefix=' + pre + '/', '-o', p, tree]).returncode: raise SystemExit('git archive %s failed' % tree)
    bj = os.path.join(T, 'bj_%s.sh' % name); open(bj, 'wb').write(subprocess.run(['git', '-C', root, 'show', rev + ':tools/faultsim/judge/build_judge.sh'], capture_output=True).stdout)
    import disk_space
    if not disk_space.check(ssh): raise SystemExit('disk of big full')       # 21.12
    up = subprocess.run(['scp', '-q'] + tars + [bj, _big() + ':' + R.replace('~/', '') + '/builds/']);
    if up.returncode: raise SystemExit('scp failed')
    cmd = ('cd %s/builds && rm -rf %s && mkdir %s && for x in gate_%s_*.tar; do tar xf $x -C %s && rm $x; done && echo %s > %s/COMMIT.txt && echo all=1 > %s/sw.ini && bash bj_%s.sh %s 8 > /dev/null 2>&1; bash cov_build.sh %s 8 > %s/cov.log 2>&1; bash bj_%s.sh %s 8 2>&1 | tail -3; rm -f bj_%s.sh; cat %s/judge.cmd'
           % (R, name, name, name, name, rev, name, name, name, name, name, name, name, name, name, name))
    r = ssh(cmd, timeout=3600); print(r.stdout.strip()); ok = 'link exit 0' in r.stdout and 'o4fs33' in r.stdout
    print('build %s: %s' % (name, 'OK (o4fs33 judge)' if ok else 'FAILED (no "link exit 0" / not o4fs33: the tree must have judge/eps/patch_preset.py and build_judge.sh o4fs33)')); return ok

def run_judge(name, vas, n, hosts='big:6', preset=None, tag=None):
    """shard.sh on big: returns ({va: res line fields}, heap findings count, tag)."""
    tag = tag or 'lsp_%s_%d' % (name, int(time.time()) % 100000); lst = '\n'.join(vas) + '\n'
    pre = ("ORA_PRESET='%s' " % preset) if preset else ''   # o4fs33: the preset is not applied while explore()/boundary() search cases, only to the cases they keep and to the plain ones
    cmd = ("cd %s && printf '%s' > out/%s.lst && %sSWITCHES=$HOME/bsp_ci/agents/faultsim/builds/%s/sw.ini N=%d T=300 CH=60 bash shard.sh %s builds/%s/judge out/%s.lst %s 2>&1 | tail -4; cat out/%s/res.tsv"
           % (R, lst.replace('\n', '\\n'), tag, pre, name, n, tag, name, tag, hosts, tag))
    r = ssh(cmd, timeout=3600); res = {}; heap = None
    for l in r.stdout.splitlines():
        m = re.match(r'heap findings only in our C\+\+: (\d+)', l)
        if m: heap = int(m[1])
        f = l.split('\t')
        if len(f) >= 6 and re.fullmatch(r'[0-9A-F]{8}', f[0]): res[f[0]] = f
    return res, heap, tag

def first_diff(text):   # res text '6 of 18: case 6, 24 bit: <first diff> |branches ...' -> '<first diff>'
    m = re.search(r'case \d+, \d+ bit: (.*?)(?: \|branches| \|sides| \|stopkind| \|onlyexe| \|giant|$)', text); return m[1] if m else text

def is_artifact_diff(pr, text):
    fd = first_diff(text)
    if re.match(r'pool: only the exe takes a block of %d bytes' % POOL_SIZE, fd): return 'pool: the exe builds the pool singleton (block of 9098400 = 8AD4A0 bytes, 419CC0, global 1090AA8 = 0 in explored cases)'
    m = re.match(r'memory global ([0-9A-F]+): .*exe 00000000', fd)
    if m and int(m[1], 16) in (pr.S, pr.G): return 'memory global %s (exe stores 0)' % m[1]
    return None

def prove(name, vas, n, hosts, write):
    exe = Exe(); cs = _cs(); proofs = {va: analyze(exe, int(va, 16), cs) for va in vas}; names = {}
    pok, ptxt = pool_singleton(exe, cs); print(ptxt)
    if not pok: return 1
    for va in vas: print(proofs[va]); [print('    ' + x) for x in proofs[va].info]
    okv = [va for va in vas if proofs[va].ok]
    if not okv: print('nothing to judge'); return 1
    d0, h0, t0 = run_judge(name, okv, n, hosts)
    print('default run %s: heap %s' % (t0, h0))
    res = {}; verdict = {}
    for va in okv:
        pr = proofs[va]; f = d0.get(va); preset = '%X|=%X,%s' % (pr.G, pr.M, POOL_PRESET)
        if not f: verdict[va] = (False, 'no result line in the default run'); continue
        names[va] = f[2]; art = is_artifact_diff(pr, f[5]) if f[3] != 'equal' else 'equal in the default run too'
        d1, h1, t1 = run_judge(name, [va], n, 'big:6', preset)
        g = d1.get(va)
        for k_ in (4, 16):   # a row that keeps < 100 cases (giant / nocase drops): more made-up cases
            if g and g[3] == 'equal' and g[4].isdigit() and int(g[4]) < 100: d1, h1, t1 = run_judge(name, [va], n * k_, 'big:6', preset); g = d1.get(va) or g

        if not g: verdict[va] = (False, 'no result line in the preset run'); continue
        ncase = int(g[4]) if g[4].isdigit() else 0
        if g[3] == 'equal' and ncase >= 100 and h1 == 0 and art: verdict[va] = (True, 'default: %s; ORA_PRESET=%s: equal %d cases, heap 0' % (art, preset, ncase))
        else: verdict[va] = (False, 'default: %s | preset %s: %s %d cases heap %s | first diff: %s' % (art or ('NOT the artifact: ' + first_diff(f[5])), preset, g[3], ncase, h1, first_diff(g[5]) if g[3] != 'equal' else '-'))
        print('%s %s %s' % (va, 'PROVEN ' if verdict[va][0] else 'OPEN   ', verdict[va][1]))
    proven = [va for va in okv if verdict.get(va, (False,))[0]]
    print('proven %d of %d: %s' % (len(proven), len(vas), ' '.join(proven)))
    print('not proven: ' + ' '.join('%s (%s)' % (va, verdict.get(va, (0, '; '.join(proofs[va].why)))[1] if va in okv else '; '.join(proofs[va].why)) for va in vas if va not in proven))
    if write and proven:
        lines = known_lines(); have = {l.split('\t')[0] for l in lines if l.strip() and not l.startswith('#')}; add = []
        for va in proven:
            if va in have: continue
            pr = proofs[va]
            add.append('%s\tartifact: write-only function-local static (LUA-S00 19.12) %s: wostatic=%X guard=%X bit=%X, exe stores 0 there on its first call (temp String "luakod" built and freed on that path), nothing reads it (raw scan: its address is an instruction operand only at that store); ours has no static. o4fs33 judge, default start states: first diff = %s. With ORA_PRESET=%X|=%X,%s (guard bit set = first-call path skipped; pool singleton present as in the game) the row is %s (lua_static_prove.py prove)' % (va, names.get(va, '?'), pr.S, pr.G, pr.M, verdict[va][1].split('; ')[0].replace('default: ', ''), pr.G, pr.M, POOL_PRESET, verdict[va][1].split('; ', 1)[1].replace('ORA_PRESET=%X|=%X,%s: ' % (pr.G, pr.M, POOL_PRESET), '') if '; ' in verdict[va][1] else '?'))
        with open(KNOWN, 'a', encoding='utf-8', newline='') as o:
            nl = '\r\n' if open(KNOWN, 'rb').read().count(b'\r\n') else '\n'
            for a in add: o.write(a + nl)
        ob = open(OPEN, encoding='utf-8', newline='').read(); out = []; drop = 0
        for l in ob.splitlines(True):
            if l.split('\t')[0] in proven and not l.startswith('#'): drop += 1; continue
            out.append(l)
        open(OPEN, 'w', encoding='utf-8', newline='').write(''.join(out)); print('known.tsv +%d lines, open_baseline.tsv -%d rows' % (len(add), drop))
    return 0

def wostatic_rows(exe=None):
    """[(va, guard word, guard bit)] of every known.tsv line with wostatic=, from the exe analysis (rows the analysis cannot prove are returned with bit 0 and reported by check)."""
    exe = exe or Exe(); cs = _cs(); out = []
    for l in known_lines():
        if l.startswith('#') or not re.search(r'wostatic=([0-9A-F]{6,8})', l): continue
        pr = analyze(exe, int(l.split('\t')[0], 16), cs); out.append((l.split('\t')[0], pr.G or 0, pr.M or 0, pr.ok))
    return out

def sweep(name, n, hosts, tag=None, run=None):
    """U3w of the gate: the known.tsv 'wostatic' waivers hide a row from U3 completely (any diff of the row is waived). Here every such row is judged ONCE MORE with the guard bits of all of them set
    and the pool singleton present (one ORA_PRESET for all rows: a row only reads its own guard word): each must be equal. A wrapper that really differs (planted: a changed result) fails here.
    Returns (ok, text)."""
    rows = wostatic_rows(); bad = [r[0] for r in rows if not r[3]]
    if bad: return False, 'the exe analysis does not prove %d known.tsv wostatic rows: %s' % (len(bad), ' '.join(bad[:8]))
    preset = ','.join(['%X|=%X' % (g, m) for _, g, m, _ in rows] + [POOL_PRESET]); run = run or run_judge; res, heap, tag = run(name, [r[0] for r in rows], n, hosts, preset, tag)
    lost = [r[0] for r in rows if r[0] not in res]                 # a host that dies loses its rows: they run once more, and a row that is empty again is red
    if lost: more, heap2, _ = run(name, lost, n, hosts, preset, tag + '_again'); res.update(more); heap += heap2
    miss = [r[0] for r in rows if r[0] not in res]; neq = [(v, f[3], first_diff(f[5])[:80]) for v, f in res.items() if f[3] != 'equal' and f[3] != 'nocase']; noc = [v for v, f in res.items() if f[3] == 'nocase']
    ok = not miss and not neq and not heap
    return ok, '%d wostatic rows judged with the guard bits set (N %d, %s): %d equal, %d nocase (not proven, not failing: %s), %d NOT equal %s, %d without result, heap findings only in C++ %s' % (
        len(rows), n, tag, sum(1 for f in res.values() if f[3] == 'equal'), len(noc), ' '.join(noc[:6]), len(neq), '; '.join('%s %s: %s' % x for x in neq[:5]), len(miss), heap)

# ---------------------------------------------------------------- selftest (planted checks of A+B)
def selftest():
    """Planted checks of A+B: 0088C160 / 0088BD20 pass; the same exe with one planted edit must FAIL (a read of the static, a foreign call, a store of another word, a store that is not 0, a global store)."""
    exe = Exe(); cs = _cs(); assert cs, 'capstone'
    p = analyze(exe, 0x88C160, cs); assert p.ok and (p.S, p.G, p.M) == (0xF87928, 0xF8792C, 1), p
    p = analyze(exe, 0x88BD20, cs); assert p.ok and (p.S, p.G, p.M) == (0xF87918, 0xF8791C, 1), p      # guard bit set through a register (or [G], edi with edi = 1)
    p = analyze(exe, 0x88C750, cs); assert p.ok and (p.S, p.G, p.M) == (0xF87940, 0xF87944, 1), p      # 'test byte [G], bl' with ebx = 1
    assert not analyze(exe, 0x41E870, cs).ok, 'a function with no guard test must not pass'
    def patched(at, old, new):
        m = Exe(); m.d = bytearray(m.d); o = m.off(at); assert bytes(m.d[o:o + len(old) // 2]) == bytes.fromhex(old), (hex(at), bytes(m.d[o:o + len(old) // 2]).hex()); m.d[o:o + len(new) // 2] = bytes.fromhex(new); m.d = bytes(m.d); return m
    plants = [('a read of the static (mov eax,[S] in the padding after 41E8C0)', 0x41E8C3, 'cccccccccc', 'a12879f800', 'operand'),
              ('a call to another function inside the first-call path', 0x88C1E6, 'e8' + (0x41E870 - 0x88C1EB & 0xFFFFFFFF).to_bytes(4, 'little').hex(), 'e8' + (0x41E8D0 - 0x88C1EB & 0xFFFFFFFF).to_bytes(4, 'little').hex(), 'is not the temp String'),
              ('a store of 0 into ANOTHER word (the static of the next wrapper)', 0x88C1F1, '892d2879f800', '892d3079f800', 'operand'),
              ('a store that is not a known 0 (mov [S], eax)', 0x88C1F1, '892d2879f800', '89052879f800', 'not a known 0'),
              ('an extra store to global data in the path', 0x88C1DF, '89ac243c050000', '892d007af80090', 'NOT PROVEN')]
    for what, at, old, new, want in plants:
        q = analyze(patched(at, old, new), 0x88C160, cs); assert not q.ok and want in repr(q), 'planted %s must fail with "%s": %r' % (what, want, q)
    rows_ = [r[0] for r in wostatic_rows()]; line = lambda v: [v, '', '', 'equal', '', '']
    def fake(*rounds):      # the judge answers each round without the rows named in it
        left = list(rounds); asked = []
        def run(name, vas, n, hosts, preset, tag): gone = left.pop(0); asked.append(list(vas)); return {v: line(v) for v in vas if v not in gone}, 0, tag or 'plant'
        return run, asked
    f_, asked = fake(rows_[:2], []); ok_, text = sweep('plant', 1, '-', run=f_); assert ok_ and asked == [rows_, rows_[:2]], 'two rows without a result run once more, alone: ' + text
    f_, asked = fake(rows_[:2], rows_[:1]); ok_, text = sweep('plant', 1, '-', run=f_); assert not ok_ and '1 without result' in text and len(asked) == 2, 'a row empty twice is red: ' + text
    print('selftest ok: 3 rows pass, rows without a result run once more and are red when empty again, %d planted exe edits fail as they must' % len(plants)); return 0

def main(a):
    if not a or a[0] in ('-h', '--help', 'help'): print(__doc__); return 0
    c, rest = a[0], a[1:]
    def opt(n, d=None):
        if n in rest: i = rest.index(n); v = rest[i + 1]; del rest[i:i + 2]; return v
        return d
    n = int(opt('--n', '300')); hosts = opt('--hosts', 'big:6'); write = '--write' in rest; rest = [x for x in rest if x != '--write']
    if c == 'analyze':
        exe = Exe(); cs = _cs(); bad = 0
        for va in read_vas(rest):
            p = analyze(exe, int(va, 16), cs); print(p); [print('    ' + x) for x in p.info]; bad += not p.ok
        return 1 if bad else 0
    if c == 'check': return 1 if check_known() else 0
    if c == 'selftest': return selftest()
    if c == 'build': return 0 if build(rest[0]) else 1
    if c == 'judge':
        name, vas = rest[0], read_vas(rest[1:]); exe = Exe(); cs = _cs(); ps = {va: analyze(exe, int(va, 16), cs) for va in vas}
        for va in vas:
            if not ps[va].ok: print(ps[va]); continue
            f0 = run_judge(name, [va], n, hosts)[0].get(va); f1, h1, _ = run_judge(name, [va], n, hosts, '%X|=%X,%s' % (ps[va].G, ps[va].M, POOL_PRESET)); g = f1.get(va)
            print('%s default: %s | preset: %s' % (va, f0 and (f0[3], f0[4], first_diff(f0[5])), g and (g[3], g[4], 'heap %s' % h1, first_diff(g[5]))))
        return 0
    if c == 'sweep': ok, txt = sweep(rest[0], n, hosts); print(txt); return 0 if ok else 1
    if c == 'prove': return prove(rest[0], read_vas(rest[1:]), n, hosts, write)
    print(__doc__); return 2

if __name__ == '__main__':
    try: sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    except Exception: pass
    sys.exit(main(sys.argv[1:]))
