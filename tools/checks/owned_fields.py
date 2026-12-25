# owned_fields.py - check (20.12, B10.99 stopped when the sea was drawn): a word that moved out of an exe-layout shell into its 64-bit owner has no user left in the exe's code
# outside the rows of its type table. The machine code is read (tools/native64/fieldscan.py), so a forgotten user is found whatever the C++ calls it.
#   python -B tools/checks/owned_fields.py [--selftest]      exit 1 = a user that is neither a row nor explained. player.py runs --selftest.
# tools/native64/owned_users.tsv: "code TYPE FROM TO" = where code of the class lies (every type with a shell needs one); "other TYPE OFFSET VA REASON" = a hit there that is no user.
# typed_check (21.12, U4f: the +284 field had 6 names in the generated shells, several without the offset): every member of a generated shell (*_types.h of
# autocpp/gen.py) that a body of a hit function uses and that lies on a moved word, found by its place in the struct, not by its name; "typed TYPE VA STRUCT.MEMBER REASON" explains one
# (another object of the same offset, or a body that writes the shell beside the owner). "typedopen TYPE FIELD" = a field moved before this check whose members are not read yet:
# a field moved later has no such line, so each of its typed members is fixed or explained.
# A row excuses its hits only when the shipped switches run a row of OURS there (src/x64/clean/own): a port's site (src/game) is no body the judge can run
# (22.12, B20.0 72E6D0: three World rows ran port sites; the judge, which has no port in it, ran the exe code on the shell and found chainMode 0).
# "portopen TYPE VA REASON" = a row whose port site ran when this rule came: not judged as a twin yet; a new one is red, a line without its port is red.
import glob, os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
sys.path.insert(0, R + '/tools/native64'); sys.path.insert(0, R + '/tools/checks'); import fieldscan, bodies
EXE = next((p for p in (os.environ.get('BSP_GAME_EXE'), R + '/assets/ref/bsp_hybrid.exe', 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe') if p and os.path.isfile(p)), None)
def lines(p): return [l.rstrip('\r\n').split('\t') for l in open(p, encoding='utf-8') if l.strip() and l[0] != '#']
def type_files(): return sorted(glob.glob(R + '/tools/native64/types/*.tsv'))
def tables(): return {os.path.basename(p)[:-4]: lines(p) for p in type_files()}

def inputs():
    import capstone
    return [EXE, fieldscan.__file__, R + '/tools/native64/owned_users.tsv', R + '/tools/lifter/names/bsp_names.tsv',
            capstone._cs._name, *type_files(), *glob.glob(os.path.dirname(capstone.__file__) + '/**/*.py', recursive=True),
            bodies.__file__, R + '/tools/native64/hit_types.py', R + '/tools/native64/objtrace.py', R + '/tools/native64/traced_users.tsv', R + '/out/hub/flow.pickle', R + '/src/game/exe/exe.tsv', R + '/config/game/replace.ini', R + '/src/x64/clean/modules.json', *(f for r in ('/src/x64/clean/own', '/src/game') for f in bodies.files(R + r))]   # where the bodies are registered

def check(types, notes, made=None, run=None):
    run = RUNNING() if run is None else run
    made = BODIES() if made is None else made                          # a row excuses its function only when the shipped game runs a body of ours there (21/12)
    bad = []; used = set(); n = 0; lone = set(); portrows = set()
    portopen = {(r[1], int(r[2], 16)) for r in notes if r[0] == 'portopen'}   # 22.12: rows whose port site ran when this rule came, not given a body of ours yet
    for name, t in types.items():
        shell = [r for r in t if r[0] == 'shell']
        if not shell: continue
        code = [(int(r[2], 16), int(r[3], 16)) for r in notes if r[0] == 'code' and r[1] == name]
        if not code: bad.append('%s: no "code" line in owned_users.tsv' % name); continue
        words = {o for r in t if r[0] == 'field' and not r[5].startswith('ignore') for o in range(int(r[1], 16), int(r[1], 16) + int(r[2], 16), 4)}
        if not words: continue                                               # nothing moved (a part still in the shell): an empty set would scan every displacement
        rows = {int(r[1], 16) for r in t if r[0] == 'row'}; other = {(int(r[2], 16), int(r[3], 16)): r[4] for r in notes if r[0] == 'other' and r[1] == name}
        for off, va, rw, reg, fn in hits(tuple(sorted(words)), int(shell[0][2], 16), tuple(code)):
            if not any(a <= va < b for a, b in code): continue
            n += 1
            if va in rows:
                if va not in made and run.get(va, ('', ''))[1] == 'port' and (name, va) in portopen: portrows.add((name, va)); continue
                if va not in made and (name, va) not in lone:
                    lone.add((name, va)); port = run.get(va, ('', ''))
                    bad.append(('%s: row %08X %s excuses its use of +%X, but the shipped switches run a port\'s site there (%s), no row of ours: the judge cannot run it as import -> row -> export, it judges the exe code on the shell (B20.0 72E6D0)' % (name, va, fn, off, port[0])) if port[1] == 'port' else
                               '%s: row %08X %s excuses its use of +%X, but the shipped switches run no body of ours there: the exe code or a lift reads the shell' % (name, va, fn, off))
                continue
            if other.get((off, va), '').strip(): used.add((name, off, va)); continue
            bad.append('%s: +%X is in the owner, but %08X %s still uses it in the shell (%s, %s)' % (name, off, va, fn, rw, reg))
        bad += ['%s: owned_users.tsv explains +%X %08X, which is no hit' % (name, o, v) for o, v in other if (name, o, v) not in used]
    bad += ['%s: owned_users.tsv has "portopen" for %08X, but no port site runs there for a hit of a moved word any more: take the line off' % k for k in sorted(portopen - portrows) if k[0] in types]
    return bad, n
memo = {}
def this_hit(va, words):
    """True when an instruction of the function at va reaches one of the words through `this`: ecx up to its first change (in the order of the code), or a
    register given ecx before that (mov esi, ecx). A rough reading: enough to tell a method of the type from a function that walks a list of them."""
    if 'text' not in memo:
        import struct
        d = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]; oh = struct.unpack_from('<H', d, pe + 20)[0]
        for i in range(struct.unpack_from('<H', d, pe + 6)[0]):
            s = pe + 24 + oh + 40 * i; vs, va0, rs, rp = struct.unpack_from('<IIII', d, s + 8)
            if d[s:s + 8].rstrip(b'\0') == b'.text': memo['text'] = (base + va0, d[rp:rp + rs])
        memo['starts'] = sorted(int(l.split('\t')[0], 16) for l in open(R + '/tools/lifter/names/bsp_names.tsv', encoding='utf-8') if l[:1] in '0123456789ABCDEFabcdef' and len(l.split('\t')[0]) in (6, 8))
    import bisect, capstone
    from capstone.x86 import X86_OP_MEM, X86_OP_REG
    t0, code = memo['text']; st = memo['starts']; k = bisect.bisect_right(st, va); end = st[k] if k < len(st) else va + 0x4000
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True; held = {'ecx'}
    for x in md.disasm(code[va - t0:end - t0], va):
        for o in x.operands:
            if o.type == X86_OP_MEM and o.mem.disp in words and o.mem.base and x.reg_name(o.mem.base) in held: return True
        ops = x.op_str.split(', ')
        if x.mnemonic == 'mov' and len(ops) == 2 and ops[1] == 'ecx' and 'ecx' in held and len(ops[0]) == 3: held.add(ops[0]); continue
        if x.mnemonic == 'call' or 'ecx' in [x.reg_name(r) for r in x.regs_access()[1]]: held.discard('ecx')   # ecx is `this` only up to its first change; a copy (mov esi, ecx) stays
    return False
def this_check(types, notes):
    """a plain `use` row (no through(), no arg()) makes the twin judge import the row's `this` as the type's shell. If every hit of a moved word in the function
    goes through another register, `this` is another object (21.12, U4b: A2C530 sums the cost of its group's members; the judge took the group for a role
    owner and crashed). Such a row is no row: its body asks the owner itself and owned_users.tsv explains the hit. Old rows not read yet: "thisopen" lines."""
    bad = []
    for name, t in types.items():
        shell = [r for r in t if r[0] == 'shell']
        if not shell: continue
        code = tuple((int(r[2], 16), int(r[3], 16)) for r in notes if r[0] == 'code' and r[1] == name)
        words = tuple(sorted({o for r in t if r[0] == 'field' and not r[5].startswith('ignore') for o in range(int(r[1], 16), int(r[1], 16) + int(r[2], 16), 4)}))
        if not words: continue
        plain = {int(r[1], 16): r[2] for r in t if r[0] == 'row' and r[3] == 'use' and not any(x.startswith(('through(', 'arg(')) for x in r[4:])}
        known = {int(r[2], 16) for r in notes if r[0] == 'thisopen' and r[1] == name}
        regs = {}
        for off, va, rw, reg, fn in hits(words, int(shell[0][2], 16), code):
            if va in plain: regs.setdefault(va, set()).add(reg)
        for va, rs in sorted(regs.items()):
            if va not in known and not this_hit(va, set(words)): bad.append('%s: row %08X %s is a plain use row, but its moved words go through %s, never `this`: the twin judge would take `this` for the shell' % (name, va, plain[va], '/'.join(sorted(rs))))
    return bad
PRIM = {'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'float': 4, 'u64': 8, 's64': 8, 'double': 8, 'bool': 1, 'char': 1}
MEMBER = re.compile(r'^\s*([A-Za-z_][\w:<>, ]*?)\s+(\w+)(?:\[(0x[0-9A-Fa-f]+|\d+)\])?;')
def layout(text):
    """[(struct, member, offset, size)] of the typed members of a generated shell (#pragma pack 1): the place is counted from the sizes (the primitives, Ref<> and
    pointers 4, a struct by its static_assert) and set anew by every padding u8 unknown_X[N]; a member of no known size leaves the rest of its struct unplaced."""
    sizes = {k: int(v, 16) for k, v in re.findall(r'static_assert\(sizeof\((\w+)\) == 0x([0-9A-Fa-f]+)\)', text)}; out = []
    for m in re.finditer(r'^struct (\w+) \{\n(.*?)^\};', text, re.M | re.S):
        at = 0
        for line in m.group(2).split('\n'):
            mm = MEMBER.match(line)
            if not mm:
                if line.strip(): at = None
                continue
            kind, name, count = mm.group(1).strip(), mm.group(2), int(mm.group(3), 0) if mm.group(3) else 1
            pad = re.match(r'unknown_([0-9A-Fa-f]+)$', name)
            if pad: at = int(pad.group(1), 16)
            size = 4 if kind.startswith('Ref<') or kind.endswith('*') else PRIM.get(kind, sizes.get(kind))
            if at is not None and size and not pad: out.append((m.group(1), name, at, size * count))
            at = at + size * count if at is not None and size else None
    return out
def RUNNING():
    if 'run' not in memo: memo['run'] = bodies.running(R)
    return memo['run']
def typed_check(types, notes, text=None):
    text = text or (lambda p: open(p, encoding='utf-8', errors='replace').read())
    bad = []; run = RUNNING(); seen = set(); used = set(); seenopen = set()
    known = {(r[1], int(r[2], 16), r[3]): r[4] for r in notes if r[0] == 'typed'}
    for name, t in types.items():
        shell = [r for r in t if r[0] == 'shell']
        if not shell: continue
        code = tuple((int(r[2], 16), int(r[3], 16)) for r in notes if r[0] == 'code' and r[1] == name)
        field = {b: int(r[1], 16) for r in t if r[0] == 'field' and not r[5].startswith('ignore') for b in range(int(r[1], 16), int(r[1], 16) + int(r[2], 16))}
        if not field: continue
        moved = set(field); opened = {int(r[2], 16) for r in notes if r[0] == 'typedopen' and r[1] == name}
        for off, va, rw, reg, fn in hits(tuple(sorted({o - o % 4 for o in moved})), int(shell[0][2], 16), code):
            if va not in run or run[va][1] != 'own' or (name, va) in seen: continue
            seen.add((name, va)); body = R + '/' + run[va][0]; d = os.path.dirname(body)
            stem = re.match(r'(.*?)(_\d+)?\.\w+$', os.path.basename(body)).group(1)   # a generated body <stem>_01.cpp has its shell in <stem>_types.h (through <stem>_calls.h)
            for h in sorted({stem + '_types.h'} | {i for i in bodies.INCLUDES(body) if i.endswith('_types.h')}):
                p = d + '/' + h
                if not h.endswith('_types.h') or not os.path.exists(p): continue
                head = text(p)
                if 'autocpp/gen.py' not in head[:300]: continue                 # a shell written by hand is read by hand
                code_text = ''.join(text(d + '/' + c) for c in sorted(os.listdir(d)) if c.startswith(h[:-len('_types.h')] + '_') and c.endswith('.cpp'))
                one = re.search(r'^// %X\n(.*?)(?=^// [0-9A-F]{5,8}\n|\Z)' % va, code_text, re.M | re.S)   # the function itself: gen.py puts "// VA" before each
                code_text = one.group(1) if one else code_text
                for st, member, at, size in layout(head):
                    on = sorted({field[b] for b in range(at, at + size) if b in field})
                    if not on or not re.search(r'(->|\.)' + member + r'\b', code_text): continue
                    if known.get((name, va, st + '.' + member), '').strip(): used.add((name, va, st + '.' + member)); continue
                    if set(on) <= opened: seenopen.update((name, f) for f in on); continue
                    bad.append('%s: %08X %s: its shell %s (%s) keeps the member %s at +%X, on a moved word, and the body uses it: the body reads the shell, not the owner' % (name, va, fn, st, h, member, at))
    bad += ['%s: owned_users.tsv explains the typed member %s of %08X, which is no member on a moved word' % (n, m, v) for (n, v, m) in known if (n, v, m) not in used]
    bad += ['%s: owned_users.tsv has "typedopen" for +%s, but no typed member of a body lies there any more: take the line off' % (r[1], r[2]) for r in notes if r[0] == 'typedopen' and (r[1], int(r[2], 16)) not in seenopen and r[1] in types]
    return bad
def part_check(types, notes, plant=None):
    """a part that is an object of its own (a "class" line, Sighting, DESIGN H1 section 11): its users reach it through a pointer to the part, with the small
    displacements +4.. that half the exe also uses, so every word of the part is followed in its "code" ranges and a hit counts only when the base register
    can hold the part's class (hit_types: settled = the register's set is known and lacks every class of the part's family). The rest is a "user TYPE VA
    REASON" line (a real user, listed for the move) or an "other" line. A user that the machine settles as another object is a fault (a wrong flow or a wrong
    line), and every body of ours that takes a pointer to the part must be a user line. plant = a function whose hits are taken for another class."""
    bad = []
    for name, t in types.items():
        cls = [r for r in t if r[0] == 'class']
        if not cls: continue
        import hit_types
        size = int([r for r in t if r[0] == 'shell'][0][2], 16); code = tuple((int(r[2], 16), int(r[3], 16)) for r in notes if r[0] == 'code' and r[1] == name)
        for r in t:
            if r[0] == 'within':                                             # the host keeps the bytes as ignore that names the part
                host, at, n, step = r[1], int(r[2], 16), int(r[3], 16), int(r[4], 16)
                if not any(f[0] == 'field' and int(f[1], 16) <= at and at + n * step <= int(f[1], 16) + int(f[2], 16) and f[5].startswith('ignore') and name in f[5] for f in types.get(host, [])):
                    bad.append('%s: %s keeps no ignore field over +%X..+%X that names %s' % (name, host, at, at + n * step - 1, name))
        words = set(range(4, size, 4))                                       # +0 is the class table: every object has one
        if 'settle' not in memo: memo['settle'] = {}
        if name not in memo['settle']:
            cx = hit_types.Context(name); hosts = [(hit_types.Context(r[1]), int(r[2], 16), int(r[2], 16) + int(r[3], 16) * int(r[4], 16)) for r in t if r[0] == 'within']
            # objtrace keeps the place it reads (d) with the class of the whole object: a role owner read at +1E8..+283 is a sighting. A class table nobody makes
            # (an inner table of a bigger object: its places are not the object's) is not known: counted as the part, so its hit stays for a line
            inside = lambda c, d: c not in cx.makers or any(h.related(c) and lo <= d < hi for h, lo, hi in hosts)
            memo['settle'][name] = hit_types.settle(cx, words, jobs=4, code=code, inside=inside)[0]
        done = dict(memo['settle'][name])
        if plant: done.update({(o, va): 'planted: another class' for o, va, rw, reg, fn in hits(tuple(sorted(words)), size, code) if va == plant})
        user = {int(r[2], 16): r[3] for r in notes if r[0] == 'user' and r[1] == name}; other = {(int(r[2], 16), int(r[3], 16)) for r in notes if r[0] == 'other' and r[1] == name and r[4].strip()}
        hit_fns = set()
        for off, va, rw, reg, fn in hits(tuple(sorted(words)), size, code):
            hit_fns.add(va)
            if va in user:
                if (off, va) in done: bad.append('%s: %08X %s is a user line, but its +%X is settled as another object (%s)' % (name, va, fn, off, done[off, va][:120]))
                continue
            if (off, va) in done or (off, va) in other: continue
            bad.append('%s: +%X of the part in %08X %s (%s): neither a user line nor another object' % (name, off, va, fn, reg))
        bad += ['%s: user line %08X has no hit of the part' % (name, va) for va in user if va not in hit_fns]
        every = {(off, va) for off, va, rw, reg, fn in hits(tuple(sorted(words)), size, code)}
        bad += ['%s: owned_users.tsv explains +%X %08X, which is no hit of the part' % (name, o, v) for o, v in sorted(other - every)]
        typed = re.compile(r'\b%s\s*\*' % re.escape(name))                  # every body of ours that takes the part is a user line
        for va, (f, kind) in RUNNING().items():
            if kind != 'own' or not (code and any(a <= va < b for a, b in code)): continue
            text = open(R + '/' + f, encoding='utf-8', errors='replace').read(); m = re.search(r'GAME_\w+\((\w+)\)', next((l for l in text.splitlines() if '0x%X' % va in l.upper().replace('0X', '0x')), ''))
            sig = m and re.search(r'^[\w:<>*& ]+\b%s\(([^)]*)\)' % m.group(1), text, re.M)
            if sig and typed.search(sig.group(1)) and va not in user: bad.append('%s: our body %08X %s takes a %s*, but is no user line' % (name, va, m.group(1), name))
    return bad
def shifted_check(types, notes, text=None, only=None, running=None):
    """21.12 (A1 flight USN03 stopped: 825F20, a method on the tick part of a unit, this = unit + 0x310, read the group +284 as [edi - 0x8C]; check() looks
    for the displacement +284 only, owned_trace trusted the body as ours): every access that objtrace places on a moved word through a register that does not
    hold the start of the shell (a second base, an adjustor, an interior pointer: hit_types.shifted) is a user. It is explained by a row of the type whose body
    runs, or by a line "shifted TYPE VA FILE TEXT" (the body that runs there asks the owner: each TEXT, split by &&, stands in FILE) or "shifted TYPE VA - REASON"
    (no user). A generated body of such a function must not keep the displacement itself (at<..>(self, -140): the shell beside the owner).
    "shiftedopen TYPE VA" (the 71 uses found when this check came, not read): all read on 22.12 (DESIGN H1 section 17); such a line is red now."""
    text = text or (lambda p: open(R + '/' + p, encoding='utf-8', errors='replace').read())
    import hit_types
    run = running or RUNNING(); seen = set(); n = 0
    known = {(r[1], int(r[2], 16)): r for r in notes if r[0] == 'shifted'}
    bad = ['%s: %s: "shiftedopen" is no longer allowed (22.12): read the use and write a "shifted" line' % (r[1], r[2]) for r in notes if r[0] == 'shiftedopen']
    parts = [l.rstrip('\r\n').split('\t') for l in open(R + '/tools/native64/traced_users.tsv', encoding='utf-8') if l[:5] == 'part\t']
    for name, t in sorted(types.items()):
        if only and name not in only: continue
        if not any(r[0] == 'shell' for r in t) or not any(r[1] == name for r in parts): continue
        starts = {int(r[3], 16) if len(r) > 3 else 0 for r in parts if r[1] == name}
        moved = {k + b for r in t if r[0] == 'field' and not r[5].startswith('ignore') for b in range(int(r[1], 16), int(r[1], 16) + int(r[2], 16)) for k in starts}
        if not moved: continue
        if 'ctx' not in memo: memo['ctx'] = {}
        if name not in memo['ctx']: memo['ctx'][name] = hit_types.shifted(hit_types.Context(name), moved, tuple(sorted(starts)))
        rows = {int(r[1], 16) for r in t if r[0] == 'row'}; by = {}
        for f, at, d, sz, m, disp in memo['ctx'][name]: by.setdefault(f, []).append((at, d, m, disp))
        for f, uses in sorted(by.items()):
            n += 1; seen.add((name, f)); what = ', '.join('+%X %s at %08X' % (d, m, at) for at, d, m, disp in uses[:4]); line = known.get((name, f))
            if f in run and run[f][1] == 'own' and '/generated_' in run[f][0]:
                body = text(run[f][0]); one = re.search(r'^// %X\n(.*?)(?=^// [0-9A-F]{5,8}\n|\Z)' % f, body, re.M | re.S)
                raw = sorted({disp for at, d, m, disp in uses if disp and re.search(r'\(self, (%d|%s0x%X)\)' % (disp, '-' if disp < 0 else '', abs(disp)), one.group(1) if one else body)})
                if raw: bad.append('%s: %08X %s: its body %s still uses the shell beside the owner: (self, %s) is %s' % (name, f, run[f][0], run[f][0], ', '.join('%d' % x for x in raw), what)); continue
            if f in rows and f in BODIES(): continue
            if not line: bad.append('%s: %08X uses a moved word through a register that does not hold the start of the object (a second base, an interior pointer): %s; neither a row nor a "shifted" line' % (name, f, what)); continue
            if line[3] == '-':
                if not line[4].strip(): bad.append('%s: shifted line %08X without its reason' % (name, f))
                continue
            if f not in run: bad.append('%s: %08X: the shifted line names %s, but the shipped switches run no body of ours there: the exe code reads the shell (%s)' % (name, f, line[3], what)); continue
            body = text(line[3]); bad += ['%s: %08X no longer asks the owner: "%s" is gone from %s (%s)' % (name, f, x.strip(), line[3], what) for x in line[4].split('&&') if x.strip() not in body]
    bad += ['%s: owned_users.tsv has a shifted line for %08X, which is no such use' % k for k in sorted(known) if k not in seen and (not only or k[0] in only)]
    shifted_check.n = n
    return bad
def text_section():
    if 'text' not in memo: this_hit(0x401000, set())                     # loads the .text bytes and the function starts
    return memo['text'], memo['starts']
def endpoint_users(notes):
    """{function: why}: every function that can touch the links of the observer registry (DESIGN H1 section 12 B2): (a) a read of the links words (+4..+F:
    the links array) of an endpoint, at every place of an endpoint class in an object (out/hub/flow.pickle: the family of each "endpointroot" class table, its
    places in other classes), or of a link record ("endpointlink"); (b) a fixed address of the registry in the code (the link class table, the telling list:
    "endpointvar"); (c) every function of the registry's "code ObserverEndpoint" range; (d) every caller of the lock of the links ("endpointlock"). A function that only writes the words (a constructor: the array starts
    empty) is not one: a host registry leaves the guest words dead. Limit (as owned_trace): an endpoint reached from a container node nobody follows is not seen."""
    import pickle, bisect, struct
    if 'endpoint' in memo: return memo['endpoint']
    d = pickle.load(open(R + '/out/hub/flow.pickle', 'rb')); par = d['parent']
    roots = {int(r[1], 16) for r in notes if r[0] == 'endpointroot'}; link = {int(r[1], 16) for r in notes if r[0] == 'endpointlink'}
    def fam(c):
        o = [c]
        while c in par and par[c] not in o: c = par[c]; o.append(c)
        return o
    ends = {c for c in set(d['makers']) | set(par) | set(d['places']) if any(x in roots for x in fam(c))}
    emb = {}
    for h, s in d['places'].items():
        for o, c in s:
            if c in ends: emb.setdefault(h, set()).add(o)
    for c in ends: emb.setdefault(c, set()).add(0)
    out = {}
    for c, o, b, rw, f, ins in d['known']:
        if 'r' not in rw: continue
        places = {0} if c in link else {e for x in fam(c) for e in emb.get(x, ())}
        for e in places:
            if e + 4 <= o < e + 0x10: out.setdefault(f, 'reads +%X of an endpoint (class table %X, at +%X of it) at %08X' % (o - e, c, e, ins))
    (t0, code), names = text_section(); st = sorted(set(names) | set(d['starts']))   # a fixed address belongs to the nearest start of either list: bsp_names lacks some (the link's constructor 6934D0)
    for v in sorted(link | {int(r[1], 16) for r in notes if r[0] == 'endpointvar'}):
        i = code.find(struct.pack('<I', v))
        while i >= 0:
            j = bisect.bisect_right(st, t0 + i) - 1
            if j >= 0: out.setdefault(st[j], 'names %X at %08X' % (v, t0 + i))
            i = code.find(struct.pack('<I', v), i + 1)
    for v in sorted(int(r[1], 16) for r in notes if r[0] == 'endpointlock'):  # (d) every caller of the lock of the links: the exe reads the count (+8) under it
        for i in range(len(code) - 4):                                    # inline (925C40, 9273A0: B20.31, a removed entity told nobody), not only in the registry
            if code[i] in (0xE8, 0xE9) and (t0 + i + 5 + struct.unpack_from('<i', code, i + 1)[0]) & 0xFFFFFFFF == v:
                j = bisect.bisect_right(st, t0 + i) - 1
                if j >= 0 and st[j] != v: out.setdefault(st[j], 'takes the lock of the links (%X) at %08X' % (v, t0 + i))
    for r in notes:
        if r[0] == 'code' and r[1] == 'ObserverEndpoint':
            lo, hi = int(r[2], 16), int(r[3], 16)
            for f in names[bisect.bisect_left(names, lo):bisect.bisect_left(names, hi)]: out.setdefault(f, 'a function of the registry (%X..%X)' % (lo, hi))
    memo['endpoint'] = out
    return out
def endpoint_check(notes, text=None, run=None):
    """DESIGN H1 section 12 B2: the links of the observer registry become host objects, so every function that touches them (endpoint_users) must be read:
    "endpoint VA FILE TEXT" = the body of ours that runs there is FILE and keeps each TEXT (split by &&), "endpoint VA - REASON" = no use of the links (read),
    "endpointopen VA REASON" = a user still left to the exe code (the move takes them all). A user the shipped switches leave to the exe code without an
    endpointopen line is red, as is a line for a function that is no user."""
    text = text or (lambda p: open(R + '/' + p, encoding='utf-8', errors='replace').read())
    run = RUNNING() if run is None else run; bad = []
    users = endpoint_users(notes); lines_ = {int(r[1], 16): r for r in notes if r[0] in ('endpoint', 'endpointopen')}
    for f, why in sorted(users.items()):
        line = lines_.get(f)
        if not line: bad.append('ObserverEndpoint: %08X %s: no "endpoint" line in owned_users.tsv' % (f, why)); continue
        if line[0] == 'endpointopen': continue                              # a user left to the exe code until the links move (B2b): each one is a step of the move
        if line[2] == '-':
            if len(line) < 4 or not line[3].strip(): bad.append('ObserverEndpoint: endpoint line %08X without its reason' % f)
            continue
        if f not in run or run[f][0] != line[2]: bad.append('ObserverEndpoint: %08X (%s): the line names %s, but the shipped switches run %s there' % (f, why, line[2], run[f][0] if f in run else 'the exe code')); continue
        for x in (x.strip() for x in line[3].split('&&')):               # "@FILE:TEXT": the text is in a header of that body (a port's site: gw_game32.cpp -> gw_world2.h)
            where, what = (x[1:].split(':', 1) if x.startswith('@') else (line[2], x))
            if what not in text(where): bad.append('ObserverEndpoint: %08X: "%s" is gone from %s' % (f, what, where))
    bad += ['ObserverEndpoint: owned_users.tsv has an endpoint line for %08X, which touches no link' % f for f in sorted(lines_) if f not in users]
    endpoint_check.n = len(users)
    return bad
def BODIES():
    # the rows of ours the shipped replace.ini runs. A port's site (src/game) is no such body (22.12, B20.0 72E6D0: the World rows 481640, 806F00, 72E6D0 ran
    # port code; the judge has no port in it, so it ran the exe code of the twin row on the shell and found the shell's chainMode 0)
    if 'bodies' not in memo: memo['bodies'] = {va for va, (f, kind) in RUNNING().items() if kind == 'own'}
    return memo['bodies']
def hits(words, size, code):
    if (words, size, code) not in memo: memo[words, size, code] = fieldscan.users(EXE, R + '/tools/lifter/names/bsp_names.tsv', size, set(words), code)
    return memo[words, size, code]
if __name__ == '__main__':
    if not EXE: sys.exit('owned_fields: no exe (BSP_GAME_EXE or assets/ref/bsp_hybrid.exe)')
    T, N = tables(), lines(R + '/tools/native64/owned_users.tsv'); bad, n = check(T, N); bad += this_check(T, N) + typed_check(T, N) + part_check(T, N) + shifted_check(T, N) + endpoint_check(N)
    print('\n'.join(bad)); print('owned_fields: %d hits in the code of %d types, %d users of the observer links (%d still exe), %d wrong' % (n, sum(any(r[0] == 'shell' for r in t) for t in T.values()), endpoint_check.n, sum(r[0] == 'endpointopen' for r in N), len(bad)))
    if '--selftest' in sys.argv and not bad:
        plants = {'a writer without a name behind the padding of another function': (T, [r for r in N if r[:4] != ['other', 'SquadronOrders', '3E', '84DA60']], '0084DA60'), 'the drawing row forgotten': ({**T, 'OceanLife': [r for r in T['OceanLife'] if r[:2] != ['row', 'B9F0A0']]}, N, '00B9F0A0'), 'no code line': (T, [r for r in N if r[0] != 'code'], 'no "code" line'), 'a row without a body': (T, N, '00B9F0A0', BODIES() - {0xB9F0A0}), 'an explanation too many': (T, N + [['other', 'OceanLife', '498', 'B98000', 'planted']], 'which is no hit'), 'a use row whose `this` is a group, not a role owner (A2C530, U4b)': ({**T, 'RoleState': T['RoleState'] + [['row', 'A2C530', 'aiGroupResourceSum', 'use']]}, N, 'row 00A2C530 aiGroupResourceSum is a plain use row'), 'a portopen line too many (the row runs a body of ours)': (T, N + [['portopen', 'World', '4CB030', 'planted']], 'has "portopen" for 004CB030')}
        for k, (t, m, want, *made) in plants.items():
            b, _ = check(t, m, *made); b += this_check(t, m)
            if not any(want in x for x in b): bad.append('plant not caught: ' + k); print(bad[-1])
        # 22.12 (B20.0 72E6D0): a World twin row loses its body of ours (its file's row taken away): at 72E6D0 the weapon port's site runs again, which the judge
        # cannot run; 481640 and 806F00 moved out of their ports (modules.json "moved"), so there the exe code runs. And a row whose body is pinned off in replace.ini
        for va, want in ((0x481640, 'no body of ours'), (0x806F00, 'no body of ours'), (0x72E6D0, "port's site")):
            found = [x for x in bodies.scan(R) if not (x[0] == va and x[2] == 'own')]; run_ = bodies.running(R, found=found)
            b, _ = check(T, N, {v for v, (f, k_) in run_.items() if k_ == 'own'}, run_)
            if not any('row %08X' % va in x and want in x for x in b): bad.append('plant not caught: the body of ours at %08X taken away (%s)' % (va, want)); print(bad[-1])
        b, _ = check(T, N, BODIES() - {0x481640}, {k_: v for k_, v in RUNNING().items() if k_ != 0x481640})
        if not any('row 00481640' in x and 'no body of ours' in x for x in b): bad.append('plant not caught: the row at 00481640 pinned off (the exe code runs)'); print(bad[-1])
        # typed_check plant: the shell of 779820 as before U4f (+284 typed as `formation`, no offset in its name) and its body reading it
        g = R + '/src/x64/clean/own/generated_ai/xai72bce0e_'; plant = {g + 'types.h': ('struct Entity {\n    u8 unknown_0[0x284];\n    u8 unknown_284[0x4];', 'struct Entity {\n    u8 unknown_0[0x284];\n    s32 formation;'),
                                                                g + '01.cpp': ('const u32 formation = ::units::roleOf(self).group;', 'const s32 formation = self->formation;')}
        def planted(p):
            x = open(p, encoding='utf-8', errors='replace').read(); old, new = plant.get(p.replace('\\', '/'), (None, None))
            if old is None: return x
            assert x.count(old) == 1, 'the typed plant fits %d places of %s: update it' % (x.count(old), p)
            return x.replace(old, new)
        if not any('00779820' in x and 'Entity' in x and 'formation' in x for x in typed_check(T, N, planted)): bad.append('plant not caught: a typed member of a moved word without its offset in the name (U4f formation)'); print(bad[-1])
        if not any('008048A0' in x and 'settled as another object' in x for x in part_check(T, N, plant=0x8048A0)): bad.append('plant not caught: 8048A0, a user of the sightings, taken for another class'); print(bad[-1])
        # shifted_check plants (21.12, A1 flight USN03): the 825F20 fix taken back in a copy of its body; its line taken away; a line too many
        g825 = 'src/x64/clean/own/generated_ships/xships825f20z_01.cpp'; fix = 's32(::units::roleOf(shipUnit).group)'
        def reverted(p):
            x = open(R + '/' + p, encoding='utf-8', errors='replace').read()
            if p != g825: return x
            assert x.count(fix) == 1, 'the shifted plant fits %d places of %s: update it' % (x.count(fix), p)
            return x.replace(fix, 'at<s32>(self, -140)')
        splants = {'825F20 reads the group through the tick part again (at<s32>(self, -140))': (N, reverted, 'xships825f20z_01.cpp still uses the shell beside the owner: (self, -140)'),
                   'the shifted line of 825F20 taken away': ([r for r in N if r[:3] != ['shifted', 'RoleState', '825F20']], None, '00825F20 uses a moved word through a register'),
                   'a shifted line too many': (N + [['shifted', 'RoleState', 'B98000', '-', 'planted']], None, 'shifted line for 00B98000, which is no such use'),
                   'a shiftedopen line (22.12: none is left)': (N + [['shiftedopen', 'RoleState', '825F20', 'planted']], None, '"shiftedopen" is no longer allowed')}
        for k, (m, txt, want) in splants.items():
            if not any(want in x for x in shifted_check(T, m, txt, only={'RoleState'}, running={**RUNNING(), 0x825F20: (g825, 'own')} if txt else None)): bad.append('plant not caught: ' + k); print(bad[-1])   # 25.12: own/ships/motion.cpp runs there now; the plant looks at the generated body
        # endpoint_check plants (DESIGN H1 section 12 B2): a reader's line taken away, a line too many, a reader whose body is switched off (the exe code reads the guest array)
        eplants = {'the endpoint line of 925C90 taken away': ([r for r in N if r[:2] != ['endpoint', '925C90']], None, '00925C90 reads +8 of an endpoint'),
                   'an endpoint line too many': (N + [['endpoint', 'B98000', '-', 'planted']], None, 'endpoint line for 00B98000, which touches no link'),
                   'A2D440 left to the exe code': (N, {k: v for k, v in RUNNING().items() if k != 0xA2D440}, '00A2D440 (reads +8 of an endpoint'),
                   'the endpoint line of 9273A0 taken away (B20.31: the removal flush read the dead count inline)': ([r for r in N if r[:2] != ['endpoint', '9273A0']], None, '009273A0 takes the lock of the links'),
                   '925C40 left to the exe code (B20.31)': (N, {k: v for k, v in RUNNING().items() if k != 0x925C40}, '00925C40 (takes the lock of the links')}
        for k, (m, run, want) in eplants.items():
            if not any(want in x for x in endpoint_check(m, run=run)): bad.append('plant not caught: ' + k); print(bad[-1])
        if not bad: print('owned_fields selftest: ok (%d plants caught)' % (len(plants) + 6 + len(splants) + len(eplants)))
    sys.exit(1 if bad else 0)
