# exe_facts.py WHAT - runs the checks' own scripts in the merged tree, but keeps what they find out about the exe: the exe never changes, only our text does.
#   argcount          tests/argcount/clean.py + match.py with exe.pops and exe.calls remembered
#   eax               lifter_fast/void_eax.py + clean/tests/void_eax2.py: asked once for EVERY function of the exe, later only looked up for our functions that return nothing
#   stack             clean/tests/pops.py: "ret N" of the exe remembered; our side once per function text (bytes with the addresses in them taken out)
import contextlib, glob, hashlib, io, json, multiprocessing, os, pickle, re, runpy, struct, sys, time
from common import ROOT, TREE, read, write

KEEP = ROOT + '/obj/facts'


def digest(*files):
    h = hashlib.sha1()
    for f in files:
        with open(TREE + '/' + f, 'rb') as g:
            h.update(g.read())
    return h.hexdigest()[:12]


def load(name):
    try:
        with open('%s/%s.pkl' % (KEEP, name), 'rb') as f:
            return pickle.load(f)
    except (OSError, EOFError, pickle.UnpicklingError):
        return None


def save(name, data):
    os.makedirs(KEEP, exist_ok=True)
    with open('%s/%s.tmp' % (KEEP, name), 'wb') as f:
        pickle.dump(data, f)
    os.replace('%s/%s.tmp' % (KEEP, name), '%s/%s.pkl' % (KEEP, name))


def argcount():
    sys.path.insert(0, TREE + '/tests/argcount')
    import exe
    name = 'argcount_' + digest('tests/argcount/exe.py', 'obj/bsp_guest.exe')
    memo = load(name) or {'pops': {}, 'calls': {}}
    pops, calls, size = exe.pops, exe.calls, len(memo['pops']) + len(memo['calls'])

    def pops_(va, depth=0):
        if va not in memo['pops']:
            memo['pops'][va] = pops(va, depth)
        return memo['pops'][va]

    def calls_(va, *more):
        if len(more) > 1:
            return calls(va, *more)
        if va not in memo['calls']:
            try:
                memo['calls'][va] = calls(va, *more)
            except Exception:
                memo['calls'][va] = None
        return memo['calls'][va]
    exe.pops, exe.calls = pops_, calls_
    for script in ('clean.py', 'match.py'):
        sys.argv = [script]
        runpy.run_path(TREE + '/tests/argcount/' + script, run_name='__main__')
    if len(memo['pops']) + len(memo['calls']) != size:
        save(name, memo)


def eax():
    source = read(TREE + '/lifter_fast/void_eax.py')
    mark = source.index('# callers that read eax')
    name = 'eax_' + digest('lifter_fast/void_eax.py', 'clean/tests/void_eax2.py', 'lifter_fast/summ.py', 'obj/fast/summ.pkl', 'obj/bsp_guest.exe')
    space = {'__file__': TREE + '/lifter_fast/void_eax.py', '__name__': 'void_eax'}
    with contextlib.redirect_stdout(io.StringIO()):
        exec(compile(source[:mark], 'void_eax.py', 'exec'), space)
    mine, every = space['V'], load(name)
    if every is None:                                                        # once: as if every function of the exe were one of ours that returns nothing
        space['V'] = {v: ('x%08X' % v, 'exe') for v in space['T']}
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            exec(compile(source[mark:], 'void_eax.py', 'exec'), space)
        write(TREE + '/obj/fast/void_eax.txt', out.getvalue())
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            runpy.run_path(TREE + '/clean/tests/void_eax2.py', run_name='__main__')
        every = {int(m[1], 16): m[2] for m in re.finditer(r'^([0-9A-F]{8}) \S+ \| [^|]*\| (.*)$', out.getvalue(), re.M)}
        save(name, every)
    for v, (fn, f) in sorted(mine.items()):
        if v in every:
            print('%08X %s | %s | %s' % (v, fn, os.path.basename(f.replace('\\', '/')), every[v]))


# ---- stack bytes
def _pops():
    import importlib.util
    sys.argv = ['pops.py', '0x10']
    spec = importlib.util.spec_from_file_location('pops', TREE + '/clean/tests/pops.py')
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


def _start():
    global P
    P = _pops()


def _theirs(va):
    try:
        return va, sorted(P.exe(va))
    except Exception:
        return va, None


def _ours(job):
    key, f = job
    return key, P.mine(f)


def text_key(img, f, end):
    """hash of the function's bytes up to the next one. Distances to other functions are masked: rel32 of calls and rip-relative addresses move with every link"""
    b, more = bytearray(img.at(f, min(end - f, 60000))), []
    k = 0
    while k + 5 <= len(b):
        if b[k] == 0xE8:                                                     # a call comes back; where a jmp goes decides the result, so jumps are never masked
            at, n = k + 1, k + 5
        elif b[k] & 0xC7 == 0x05:                                            # modrm: [rip + disp32]; may also mask a constant: then the neighbouring bytes still differ for another frame size
            at, n = k + 1, k + 5
        else:
            jump = 1 if b[k] == 0xE9 else 2 if b[k] == 0x0F and 0x80 <= b[k + 1] <= 0x8F and k + 6 <= len(b) else 0
            if jump:
                t = f + k + jump + 4 + struct.unpack_from('<i', b, k + jump)[0]
                if not f <= t < end and abs(t - f) < 0x8000000:              # goes on in a common tail: its text belongs to the key
                    more.append(bytes(img.at(t, 2000)))
            k += 1
            continue
        t = f + n + struct.unpack_from('<i', b, at)[0]
        if abs(t - f) > 0x20000 and 0x3F0000 <= t < 0x20000000:            # far away only: a small number may be a constant of the function and must count
            b[at:at + 4] = b'\0\0\0\0'
            k = n
        else:
            k += 1
    return hashlib.sha1(bytes(b) + b''.join(more)).digest()


def stack():
    _start()
    rows = [l.split('\t') for l in read(TREE + '/clean/obj/t/reg/out_fn.txt').split('\n') if l.count('\t') >= 2]
    name, name2 = 'ret_' + digest('clean/tests/pops.py', 'obj/bsp_guest.exe'), 'ours2_' + digest('clean/tests/pops.py')
    ret, ours = load(name) or {}, load(name2) or {}
    starts = sorted({int(r[1], 16) for r in rows})
    ends = dict(zip(starts, starts[1:] + [starts[-1] + 6000]))
    keys = {f: text_key(P.X, f, ends[f]) for f in starts}
    need = sorted({int(r[0], 16) for r in rows} - ret.keys())
    todo = {}
    for f, k in keys.items():
        if k not in ours:
            todo.setdefault(k, f)
    if need or todo:
        with multiprocessing.Pool(10, _start) as pool:
            ret.update(pool.imap_unordered(_theirs, need, 50))
            ours.update(pool.imap_unordered(_ours, list(todo.items()), 50))
        save(name, ret)
        save(name2, ours if len(ours) < 200000 else {k: ours[k] for k in keys.values()})
    count = {'equal': 0, 'different': 0, 'not readable': 0, 'no ret in the exe': 0}
    for va, f, who in (r[:3] for r in rows):
        e, g = ret[int(va, 16)], ours[keys[int(f, 16)]]
        if not e:
            count['no ret in the exe'] += 1
        elif None in g or not g:
            count['not readable'] += 1
        elif {x - 4 for x in g} == set(e):
            count['equal'] += 1
        else:
            count['different'] += 1
            print(va, who, sorted(x - 4 for x in g), e)
    print(json.dumps(count), 'looked at now: exe %d, ours %d' % (len(need), len(todo)))


if __name__ == '__main__':
    what = sys.argv[1]
    os.chdir(TREE)
    sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    {'argcount': argcount, 'eax': eax, 'stack': stack}[what]()
