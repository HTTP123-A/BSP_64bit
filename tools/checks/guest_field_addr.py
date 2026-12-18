# guest_field_addr.py - check: the address of a field reached through a guest pointer that was read from game memory must be formed in 32 bits.
# Guest pointers are 32 bits (hot::Ref<T>.address). Writing  addressOf(&ref->field)  forms  ref + offset  in 64 bits; when the pointer field holds garbage
# (0xFFFFFFxx, a freed object, a made-up judge value) the sum passes 4 GB, BSP_CHECK_ADDRESSES aborts the judge, and a build without the check
# hands the callee a cut value that only happens to match. The exe adds the offset in 32 bits. Form it as guestField(ref, offsetof(T, field))
# (own/guest_field.h) or  ref.address + offsetof(T, field)  (18/12, found in 9CBB30:  &parent->world).
# What is flagged (readable files only: not generated_*, lanec_*, auto*, x<dir><VA>_01.cpp machine units):
#   &X->field...  where X is (a) a Ref<>/pointer<> member name used as ...->member->field, (b) a local declared as Ref<>/pointer<> or
#   initialised from exactly such a member, and the expression is passed to a call, addressOf() or stored.
#   Not flagged: &self->field / &this->field (self is the object the call was made on), &local.field (a local struct), guestField( / .address + offsetof.
#   The old hits are listed in tools/checks/guest_field_addr_known.txt (unclear cases: the pointer is valid in every observed run); only a hit that is NOT
#   in that list fails. A fixed hit leaves the list when the line changes.
#   python -B tools/checks/guest_field_addr.py [--root WT] [--out FILE] [--all] [--self-test]     exit 0 = no new hits, 1 = new hits (printed), 2 = usage
#   --all: list every hit, ignoring the known list (what --out writes).
import os, re, sys
ROOT = os.environ.get('BSP_WT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
args = sys.argv[1:]
OUT = None
while args:
    if args[0] == '--root': ROOT = os.path.abspath(args[1]); args = args[2:]
    elif args[0] == '--out': OUT = args[1]; args = args[2:]
    elif args[0] == '--all': ALL = True; args = args[1:]
    elif args[0] == '--self-test': args = args[1:]; SELF = True
    else: print(__doc__); sys.exit(2)
SELF = globals().get('SELF', False); ALL = globals().get('ALL', False)
KNOWN = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'guest_field_addr_known.txt')
SKIP_DIR = re.compile(r'^(generated_.*|lanec_.*|auto|auto_lanef|exe)$')
REFMEM = re.compile(r'\b(?:Ref|pointer)<[^<>;]*(?:<[^<>;]*>)?[^<>;]*>\s+(\w+)\s*[;\[{=]')       # Ref<T> name;  pointer<T> name;
SELFNAMES = {'self', 'this', 'me'}

def files(own):
    for d, dirs, fs in os.walk(own):
        dirs[:] = [x for x in dirs if not (d == own and SKIP_DIR.match(x))]
        for f in fs:
            if f.endswith(('.cpp', '.h')):
                p = os.path.join(d, f); rel = os.path.relpath(p, own).replace('\\', '/')
                if not re.match(r'^x\w*_01\.cpp$', f): yield p, rel      # x<dir><VA>_01.cpp = machine unit

def strip(line):
    line = re.sub(r'"(\\.|[^"\\])*"', '""', line)
    return line.split('//', 1)[0]

def scan_text(text, refnames):
    hits = []
    tainted = set()
    lines = text.split('\n')
    for n, raw in enumerate(lines, 1):
        line = strip(raw)
        # locals: Ref<T> v / pointer<T> v / T* v|auto v = <memory read>
        for m in re.finditer(r'\b(?:Ref|pointer)<[^;=(]*>\s+(\w+)\b', line): tainted.add(m.group(1))
        m = re.match(r'\s*(?:const\s+)?(?:auto|[A-Za-z_][\w:<>]*)\s*\*?\s*(\w+)\s*=\s*(.*?);', line)
        if m:
            rhs = m.group(2)
            if refnames and re.search(r'(?:->|\.)(?:%s)\s*(?:\.get\(\))?\s*$' % '|'.join(map(re.escape, refnames)), rhs.strip()):
                tainted.add(m.group(1))
        for m in re.finditer(r'(?<![&\w)\]])&\s*(\w+(?:\[[^\]]*\])?(?:->\w+(?:\[[^\]]*\])?)*)->(\w+)', line):
            base = m.group(1)
            if re.search(r'(?:offsetof|sizeof|decltype)\s*\(\s*$', line[:m.start()]): continue
            first = re.match(r'\w+', base).group(0)
            if first in SELFNAMES and '->' not in base: continue
            parts = re.split(r'->', base)
            via_ref_member = len(parts) > 1 and re.sub(r'\[.*$', '', parts[-1]).split('.')[-1] in refnames
            local_taint = len(parts) == 1 and re.sub(r'\[.*$', '', first) in tainted and first not in SELFNAMES
            if not (via_ref_member or local_taint): continue
            ctx = line[:m.start()]
            use = re.search(r'(addressOf\s*\(\s*$|callGame\s*\(|call\w*\s*\(|[({,]\s*$|=\s*$|\.address\s*=\s*)', ctx) or re.search(r'\{[^{}]*$', ctx)
            if not use: continue
            if re.search(r'guestField\s*\(\s*$', ctx): continue
            hits.append((n, 'via ' + ('Ref member ' + base if via_ref_member else 'local ' + first), raw.strip()))
    return hits

def refnames_of(own):
    names = set(); texts = {}
    for p, rel in files(own):
        t = open(p, encoding='latin1').read(); texts[rel] = t
        for m in REFMEM.finditer(t): names.add(m.group(1))
    return names, texts

def main():
    own = os.path.join(ROOT, 'src', 'x64', 'clean', 'own')
    names, texts = refnames_of(own)
    out = []
    for rel in sorted(texts):
        for n, why, src in scan_text(texts[rel], names):
            out.append('%s:%d: %s: %s' % (rel, n, why, src[:170]))
    return out, len(texts), names

if SELF:
    bad = []
    good = 'struct S { Ref<Node> parent; float world[16]; };\nvoid f(S* s) {\n    callGame(c, fn, {addressOf(&s->parent->world)});\n}\n'
    ok1 = 'void f(S* s) { callGame(c, fn, {guestField(s->parent, offsetof(Node, world))}); u32 a = s->parent.address + offsetof(Node, world); callGame(c, fn, {addressOf(&self->world)}); }\n'
    ok2 = 'void f(S* s) { Node local; callGame(c, fn, {addressOf(&local.world)}); size_t o = offsetof(Node, world); }\n'
    loc = 'void f(S* s) {\n    Ref<Node> p = s->parent;\n    callGame(c, fn, {addressOf(&p->world)});\n}\n'
    if len(scan_text(good, {'parent'})) != 1: bad.append('chain not flagged')
    if scan_text(ok1, {'parent'}): bad.append('safe forms flagged')
    if scan_text(ok2, {'parent'}): bad.append('local struct flagged')
    if len(scan_text(loc, {'parent'})) != 1: bad.append('local Ref not flagged')
    print('self-test: ' + ('ok' if not bad else '; '.join(bad))); sys.exit(1 if bad else 0)
res, nfiles, names = main()
def key(line): m = re.match(r'([^:]+):\d+: (.*)$', line); return m.group(1) + '|' + m.group(2)
known = set(key(l) for l in open(KNOWN, encoding='utf-8').read().split('\n') if l and not l.startswith('#')) if os.path.exists(KNOWN) else set()
new = [l for l in res if key(l) not in known]
shown = res if ALL else new
print('\n'.join(shown)); print('guest_field_addr: %d hit(s) in %d readable file(s) (%d known, %d NEW), %d Ref/pointer member names' % (len(res), nfiles, len(res) - len(new), len(new), len(names)))
if OUT:
    open(OUT, 'w', encoding='utf-8', newline='\n').write('# guest_field_addr.py over src/x64/clean/own (readable files); fix: guestField(ref, offsetof(T, f)) or ref.address + offsetof(T, f)\n' + '\n'.join(res) + '\n# %d hit(s) in %d files\n' % (len(res), nfiles))
sys.exit(1 if shown else 0)
