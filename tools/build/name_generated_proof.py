# name_generated_proof.py - proof that naming numbers changed no instruction: the module objects of player.py before and after, compared two ways.
#   python -B tools/build/name_generated_proof.py keep NAME              copy the objects of every own module (out/player/tree*/clean/obj) to out/names_proof/NAME
#   python -B tools/build/name_generated_proof.py compare OLD NEW [FOLDER...]
#        for each module of src/x64/clean/own/FOLDER (default: all): (1) dumpbin /disasm /relocations, file name and symbol-table indexes dropped, must be the same text
#        (lane E's check); (2) every code section byte for byte with its relocations by symbol NAME, every data object (symbol to next symbol) the same, and the external symbols. Writes out/names_proof/OLD__NEW.txt.
import collections, concurrent.futures as F, glob, json, os, re, shutil, struct, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
PROOF = os.environ.get('NAMES_PROOF', ROOT + '/out/names_proof')   # NAMES_PROOF=D:/BSP_names_proof: kept objects off the worktree
def tree_obj(): return glob.glob(ROOT + '/out/player/tree*/clean/obj')[0]
def env():
    e = dict(l.rstrip('\n').split('=', 1) for l in open(ROOT + '/out/prebuilt/env64.txt', errors='replace') if '=' in l)
    return e, next(p + '\\dumpbin.exe' for p in e[next(x for x in e if x.upper() == 'PATH')].split(';') if os.path.exists(p + '\\dumpbin.exe'))
def modules(folders):
    """own modules of the folders; 'src' = the modules port.py makes from vendor/bsp_src (gen_src) and their extra files (x_*.obj); none = all"""
    M = json.load(open(ROOT + '/src/x64/clean/modules.json'))
    src = sorted([n for n, m in M.items() if 'own' not in m] + ['x_' + os.path.basename(x)[:-4] for m in M.values() for x in m.get('extra', [])])
    own = sorted(n for n, m in M.items() if 'own' in m and (not folders or m['own'].split('/')[0] in folders))
    if folders == ['src']: return src
    return own + (src if not folders else [])

LABEL = re.compile(r'\$(?:LN|pdata|unwind|chain|ip2state|cppxdata|stateUnwindMap|tryMap|handlerMap)')   # compiler labels: numbered per unit, not a name
def coff(path):
    """{section key: (bytes, [(offset, type, symbol name)])}, sorted external symbol names, {(data section, symbol): (bytes, relocations)}"""
    b = open(path, 'rb').read()
    if b[:4] == b'\0\0\xff\xff':                                     # /bigobj header
        n, symptr, nsym = struct.unpack_from('<I', b, 44)[0], struct.unpack_from('<I', b, 48)[0], struct.unpack_from('<I', b, 52)[0]; sh = 56; ssize = 20
    else:
        n, symptr, nsym = struct.unpack_from('<H', b, 2)[0], struct.unpack_from('<I', b, 8)[0], struct.unpack_from('<I', b, 12)[0]; sh = 20 + struct.unpack_from('<H', b, 16)[0]; ssize = 18
    strtab = symptr + nsym * ssize
    def name8(raw):
        if raw[:4] == b'\0\0\0\0': o = struct.unpack_from('<I', raw, 4)[0]; return b[strtab + o:b.index(b'\0', strtab + o)].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')
    syms = []; i = 0
    while i < nsym:
        e = b[symptr + i * ssize: symptr + (i + 1) * ssize]; nm = name8(e[:8]); aux = e[ssize - 1]
        sec = struct.unpack_from('<i' if ssize == 20 else '<h', e, 12)[0]; cls = e[ssize - 2]; value = struct.unpack_from('<I', e, 8)[0]
        syms.append((nm, sec, cls, value)); syms.extend([('', 0, 0, 0)] * aux); i += 1 + aux
    out = {}
    for k in range(n):
        s = sh + 40 * k; raw = b[s:s + 8]
        nm = raw.rstrip(b'\0').decode('latin1')
        if nm.startswith('/'): o = int(nm[1:]); nm = b[strtab + o:b.index(b'\0', strtab + o)].decode('latin1')
        size, ptr, rptr, _, nrel = struct.unpack_from('<IIIIH', b, s + 16)
        if nm.startswith('.debug$') or nm == '.chks64': continue
        rel = [(struct.unpack_from('<I', b, rptr + 10 * r)[0], struct.unpack_from('<H', b, rptr + 10 * r + 8)[0], syms[struct.unpack_from('<I', b, rptr + 10 * r + 4)[0]][0])
               for r in range(nrel)]
        out[k] = (nm, b[ptr:ptr + size] if ptr else size, rel)
    ext = sorted((nm, sec > 0) for nm, sec, cls, _ in syms if cls == 2)
    # a section is known by its name and the symbols defined in it (COMDATs of string literals may come in another order: same content, other index)
    names = collections.defaultdict(list)
    for nm, sec, cls, _ in syms:
        if sec > 0 and nm and cls in (2, 3, 6) and nm != out.get(sec - 1, ('',))[0] and not LABEL.match(nm): names[sec - 1].append(nm)
    # the data objects one by one (bytes from the symbol to the next one, relocations inside, by name): the layout of a data section may change
    objects = {}
    for k, (nm, data, rel) in out.items():
        if nm.startswith('.text') or not isinstance(data, bytes): continue
        at = sorted({v for n, sc, c, v in syms if sc - 1 == k and n and n != nm and c in (2, 3)} | {0})
        for j, v in enumerate(at):
            end = at[j + 1] if j + 1 < len(at) else len(data)
            label = sorted(n for n, sc, c, x in syms if sc - 1 == k and x == v and n and n != nm and c in (2, 3)) or ['%s+0' % nm]
            objects[(nm.split('$')[0] if nm.startswith('.text') else 'data', label[0])] = (data[v:end].rstrip(b'\0'), sorted((o - v, t, n) for o, t, n in rel if v <= o < end))
    keyed = collections.Counter(); res = {}
    for k, (nm, data, rel) in out.items():
        key = nm + '|' + (min(names[k]) if names[k] else ''); keyed[key] += 1; res['%s#%d' % (key, keyed[key])] = (data, rel)
    return res, ext, objects, {k + 1: nm for k, (nm, _, _) in out.items()}

def norm_dumpbin(text):
    L = []
    for l in text.split('\n'):
        if l.startswith('Dump of file') or 'Microsoft (R) COFF' in l or 'Copyright (C) Microsoft' in l: continue
        l = re.sub(r'^(\s*[0-9A-F]{8}\s+\w+\s+[0-9A-F]{8,16})\s+[0-9A-F]+\s+', r'\1 # ', l)   # relocation rows: Offset Type Applied-To SymbolIndex Name
        L.append(l.rstrip())
    return '\n'.join(L)

def keep(name):
    d = PROOF + '/' + name; os.makedirs(d, exist_ok=True); o = tree_obj(); n = 0
    for m in modules([]):
        if os.path.exists(o + '/' + m + '.obj'): shutil.copy2(o + '/' + m + '.obj', d + '/' + m + '.obj'); n += 1
    print('kept %d objects in %s' % (n, d))

def compare(old, new, folders):
    e, dumpbin = env(); a, b = PROOF + '/' + old, (PROOF + '/' + new if new != 'tree' else tree_obj())
    names = [m for m in modules(folders) if os.path.exists(a + '/' + m + '.obj')]
    def one(m):
        x, y = a + '/' + m + '.obj', b + '/' + m + '.obj'
        if not os.path.exists(y): return m, 'missing after'
        if open(x, 'rb').read() == open(y, 'rb').read(): return m, ''
        cx, cy = coff(x), coff(y); why = []
        if cx[1] != cy[1]: why.append('external symbols differ: %s' % sorted(set(cx[1]) ^ set(cy[1]))[:4])
        text = lambda c: {k: v for k, v in c[0].items() if k.startswith('.text')}
        if text(cx) != text(cy): why.append('code sections differ: %s' % sorted(k for k in set(text(cx)) | set(text(cy)) if text(cx).get(k) != text(cy).get(k))[:3])
        if cx[2] != cy[2]: why.append('data objects differ: %s' % sorted(str(k) for k in set(cx[2]) | set(cy[2]) if cx[2].get(k) != cy[2].get(k))[:3])
        r = [subprocess.run([dumpbin, '/nologo', '/disasm', '/relocations', p], env=e, capture_output=True, creationflags=0x08000040).stdout.decode('mbcs', 'replace') for p in (x, y)]
        ta, tb = norm_dumpbin(r[0]), norm_dumpbin(r[1])
        if ta != tb:                                                   # the same blocks (one per section) in another order = COMDATs placed in another order
            # (the relocation lists of data sections are left out here: their objects were compared one by one above)
            def blocks(t, names):
                out = []
                for x in t.split('\n\n'):
                    m = re.match(r'\s*RELOCATIONS #(\w+)', x)
                    if m and not names.get(int(m[1], 16), '').startswith('.text'): continue
                    if re.match(r'\s*Summary\b', x) or re.match(r'\s+[0-9A-F]+ \.\w', x): continue     # section sizes (data layout, compared above)
                    out.append(re.sub(r'RELOCATIONS #\w+', 'RELOCATIONS #', x))
                return sorted(out)
            why.append('dumpbin /disasm differs' if blocks(ta, cx[3]) != blocks(tb, cy[3]) else 'order')
        return m, '; '.join(why[:4])
    with F.ThreadPoolExecutor(6) as p: res = list(p.map(one, names))
    order = [m for m, w in res if w == 'order']                         # bytes, relocations and dumpbin text the same, sections in another order
    bad = [(m, w) for m, w in res if w and w != 'order']
    same_bytes = sum(1 for m, w in res if not w)
    rep = '%s -> %s, folders %s: %d modules compared, %d differ, %d the same but sections in another order (%s)\n' % (old, new, ' '.join(folders) or 'all', len(res), len(bad), len(order), ' '.join(order[:20])) + ''.join('  %s: %s\n' % x for x in bad)
    os.makedirs(PROOF, exist_ok=True); open(PROOF + '/%s__%s.txt' % (old, new), 'w').write(rep); print(rep[:3000])
    return not bad

if __name__ == '__main__':
    a = sys.argv[1:]
    if a[0] == 'keep': keep(a[1])
    elif a[0] == 'compare': sys.exit(0 if compare(a[1], a[2], a[3:]) else 1)
    else: sys.exit('use: keep NAME | compare OLD NEW [FOLDER...]')
