"""object_census.py - which objects of the game can move to 64-bit memory soonest (step 2 of the 64-bit plan).

An object type can leave the exe's memory once no machine-made text reads or writes it any more. Per class (BSP_<Class>_ prefix of the
names DB tools/lifter/names/bsp_names.tsv) this lists:
  methods      functions of the class in the names DB
  readable     of them with a readable C++ row (own/, not generated_*/lanec_*; a row pinned off in replace.ini does not count)
  generated    of them whose C++ is only generated text (generated_*/lanec_*)
  lifted       of them with no C++ at all (the machine translation of the exe runs)
  foreign_r/w  generated functions of OTHER classes that read / write fields of this class (typed text: variables declared as Class* / Class&)
  fixed        distinct fixed exe data (g_XXXXXX, exe::var::...) the class's generated methods touch
  calls        calls of the class's methods in recorded play (calls.txt of the flights, summed): how hot it is
  area         subsystem folder of most of its generated methods
  cost         generated + lifted + foreign functions (distinct) = functions to make readable before the type is free
  with --exe (the call graph of the exe: direct calls only, to function starts of the names DB):
  made_by      who calls the class's constructors (Construct/Initialize/Create/Init/ctor in the name) from outside the class:
               ours/generated/lifted counts - "ours" = readable C++ only means our code decides where the objects live
  users        who calls any method of the class from outside it: ours/generated/lifted counts; lifted users = exe code
               that still holds the objects (and, inlined, may read their fields: not seen)
  lifted_users up to 6 of those lifted callers
Limits: lifted functions of other classes that touch the type are not seen (no types in the translation); classes are names, so two
classes of one name are one line.

python -B tools/build/object_census.py [--out FILE.tsv] [--calls calls.txt ...]
"""
import argparse, bisect, collections, glob, os, re, struct

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OWN = ROOT + '/src/x64/clean/own'
GENERATED = ('generated_', 'lanec_')
ROW = re.compile(r'\{\s*(?:0x([0-9A-Fa-f]{6,8})|EXE_ROW\(fn::([A-Za-z0-9_:]+)\))\s*,\s*"([A-Za-z0-9_]+)"')
K3 = re.compile(r'k3a_00([0-9A-F]{6})\s*=')
FUNCTION = re.compile(r'^// ([0-9A-F]{6,8})\s*$')
TYPED = re.compile(r'\b([A-Z][A-Za-z0-9_]*)\s*(?:const\s*)?[*&]\s*(?:const\s+)?([a-z_][A-Za-z0-9_]*)\s*(?=[,)=;{\[])')
FIXED = re.compile(r'\b(g_[0-9A-F]{6}\b|exe::var::[A-Za-z0-9_:]+)')


def names():
    va2class, va2name = {}, {}
    for line in open(ROOT + '/tools/lifter/names/bsp_names.tsv', encoding='utf-8', errors='replace'):
        p = line.rstrip('\n').split('\t')
        if len(p) < 2 or not re.fullmatch(r'[0-9a-fA-F]{8}', p[0]):
            continue
        va = int(p[0], 16)
        va2name[va] = p[1]
        m = re.match(r'BSP_([A-Za-z0-9]+)_', p[1])
        if m:
            va2class[va] = m.group(1)
    return va2class, va2name


def exe_fn_names():
    out = {}
    for line in open(ROOT + '/src/game/exe/exe.tsv', encoding='utf-8', errors='replace'):
        p = line.split('\t')
        if len(p) > 2 and p[0] == 'fn':
            out[p[2]] = int(p[1], 16)
    return out


def pins_off():
    off = set()
    for line in open(ROOT + '/config/game/replace.ini', encoding='utf-8', errors='replace'):
        m = re.match(r'([0-9A-Fa-f]{8}):([A-Za-z0-9_]+)=0\s*$', line.strip())
        if m:
            off.add((int(m.group(1), 16), m.group(2)))
    return off


def rows():
    fnva, off = exe_fn_names(), pins_off()
    readable, generated, gen_files = set(), set(), []
    area = {}
    for path in glob.glob(OWN + '/**/*.inc', recursive=True):   # row tables of readable modules: MACRO(0xVA, ...)
        if not os.path.relpath(path, OWN).replace('\\', '/').startswith(GENERATED):
            readable.update(int(v, 16) for v in re.findall(r'^\s*[A-Z][A-Z0-9_]*\(\s*0x([0-9A-Fa-f]{6,8})\b', open(path, encoding='utf-8', errors='replace').read(), re.M))
    for path in glob.glob(OWN + '/**/*.cpp', recursive=True):
        rel = os.path.relpath(path, OWN).replace('\\', '/')
        is_gen = rel.startswith(GENERATED)
        text = open(path, encoding='utf-8', errors='replace').read()
        if is_gen:
            gen_files.append((rel, text))
        for m in ROW.finditer(text):
            va = int(m.group(1), 16) if m.group(1) else fnva.get(m.group(2))
            if va is None or (va, m.group(3)) in off:
                continue
            (generated if is_gen else readable).add(va)
            if is_gen:
                area[va] = rel.split('/')[0].split('_', 1)[1]
        if not is_gen:
            readable.update(int(v, 16) for v in K3.findall(text))
    return readable, generated, gen_files, area


def calls(files):
    total = collections.Counter()
    for f in files:
        for line in open(f, encoding='utf-8', errors='replace'):
            p = line.split()
            if len(p) == 2 and re.fullmatch(r'[0-9A-F]{8}', p[0]) and p[1].isdigit():
                total[int(p[0], 16)] += int(p[1])
    return total


def call_graph(exe, starts):
    """callee -> set of calling functions (enclosing start), from E8 rel32 calls in executable sections that land on a known start"""
    d = open(exe, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3C)[0]
    count, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
    base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
    known = set(starts)
    order = sorted(starts)
    callers = collections.defaultdict(set)
    for i in range(count):
        name, vsize, va, rsize, raw = struct.unpack_from('<8sIIII', d, pe + 24 + opt + 40 * i)
        flags = struct.unpack_from('<I', d, pe + 24 + opt + 40 * i + 36)[0]
        if not flags & 0x20000000:                                           # executable
            continue
        body = d[raw:raw + min(vsize, rsize)]
        at = body.find(b'\xE8')
        while at >= 0 and at + 5 <= len(body):
            here = base + va + at
            target = (here + 5 + struct.unpack_from('<i', body, at + 1)[0]) & 0xFFFFFFFF
            if target in known:
                k = bisect.bisect_right(order, here) - 1
                if k >= 0:
                    callers[target].add(order[k])
            at = body.find(b'\xE8', at + 1)
    return callers


CONSTRUCTOR = re.compile(r'(Construct|Initiali[sz]e|Create|_Init\b|_Init_|ctor)', re.I)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=ROOT + '/out/object_census.tsv')
    ap.add_argument('--calls', nargs='*', default=[])
    ap.add_argument('--exe', help='bsp_hybrid.exe: adds made_by / users / lifted_users from its direct calls')
    a = ap.parse_args()
    va2class, va2name = names()
    readable, generated, gen_files, area = rows()
    hits = calls(a.calls)
    classes = set(va2class.values())
    methods = collections.defaultdict(set)
    for va, c in va2class.items():
        methods[c].add(va)
    foreign_r, foreign_w, fixed = collections.defaultdict(set), collections.defaultdict(set), collections.defaultdict(set)
    for rel, text in gen_files:
        va, body = None, []
        for line in text.splitlines() + ['// 00000000']:
            m = FUNCTION.match(line)
            if not m:
                body.append(line)
                continue
            if va is not None and va not in readable:          # generated text that still runs
                own = va2class.get(va)
                src = '\n'.join(body)
                if own:
                    fixed[own].update(FIXED.findall(src))
                for t, var in set(TYPED.findall(src)):
                    if t not in classes or t == own:
                        continue
                    acc = re.findall(r'\b' + re.escape(var) + r'\s*(?:->|\.)\s*[A-Za-z_][A-Za-z0-9_]*(?:\[[^\]]*\])?\s*(=(?!=)|[-+*/|&^]=|\+\+|--)?', src)
                    if acc:
                        foreign_r[t].add(va)
                        if any(acc_ for acc_ in acc):
                            foreign_w[t].add(va)
            va, body = int(m.group(1), 16), []
    graph = call_graph(a.exe, va2name.keys()) if a.exe else {}

    def kinds(vas):
        return '%d/%d/%d' % (len(vas & readable), len((vas & generated) - readable), len(vas - readable - generated))
    rowsout = []
    for c in sorted(classes):
        ms = methods[c]
        rd = ms & readable
        gn = (ms & generated) - readable
        lf = ms - readable - generated
        fr, fw = foreign_r[c] - ms, foreign_w[c] - ms
        cost = len(gn) + len(lf) + len((fr | fw))
        made = set().union(*[graph.get(v, set()) for v in ms if CONSTRUCTOR.search(va2name.get(v, ''))]) - ms if graph else set()
        used = set().union(*[graph.get(v, set()) for v in ms]) - ms if graph else set()
        lifted_users = sorted(used - readable - generated)
        rowsout.append((cost, c, len(ms), len(rd), len(gn), len(lf), len(fr), len(fw), len(fixed[c]), sum(hits[v] for v in ms),
                        ' '.join('%06X' % v for v in sorted(gn)), ' '.join(sorted(fixed[c]))[:400],
                        (collections.Counter(area[v] for v in gn if v in area).most_common(1) or [('-', 0)])[0][0],
                        kinds(made) if graph else '-', kinds(used) if graph else '-', ' '.join('%06X' % v for v in lifted_users[:6]) or '-'))
    rowsout.sort(key=lambda r: (r[0], -r[9], r[1]))
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    with open(a.out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('cost\tclass\tmethods\treadable\tgenerated\tlifted\tforeign_r\tforeign_w\tfixed\tcalls\tgenerated_vas\tfixed_names\tarea\tmade_by\tusers\tlifted_users\n')
        for r in rowsout:
            f.write('\t'.join(str(x) for x in r) + '\n')
    free = sum(1 for r in rowsout if r[0] == 0)
    small = [r for r in rowsout if 0 < r[4] <= 3]
    print('classes %d, free now (cost 0) %d, with 1-3 generated methods %d (their generated methods %d), out %s' % (
        len(rowsout), free, len(small), sum(r[4] for r in small), a.out))


if __name__ == '__main__':
    main()
