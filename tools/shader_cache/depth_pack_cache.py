"""depth_pack_cache.py SHADERS_SM5_DIR OUT_DIR CHECK_CACHE_DIR - the shader cache entries of the patched depth shaders (bsp_r4host.cpp depthPackPatch), for a
Linux TEST package. Linux has no HLSL compiler and looks every text up by its key. A release needs none of this: its cache comes from dump.py (r4test.exe
--shader-dump: the renderer's own code makes the texts), and that asks for the patched texts by itself.
Same compile as tools/win4060/flights/skirt_cache.py. First the method is proved: the unpatched texts must give the entries of CHECK_CACHE_DIR
byte for byte. OUT_DIR: <key>.dxbc + index.tsv (rows to append, all nine columns). Last line: DEPTH CACHE PASS | FAIL."""
import concurrent.futures, os, sys

HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path[:0] = [os.path.join(REPO, 'tools/win4060/flights'), os.path.join(REPO, 'tools/checks')]
import depth_pack, skirt_cache as sc


def text(t):   # compileCached: depthPackApply, then patchAlphaTest
    return (t.replace(sc.ATEST_FROM, sc.ATEST_TO, 1) if 'oC0.w' in t else t).encode('utf-8')


def main(a):
    if len(a) != 3:
        print(__doc__); return 2
    sm5, out, chk = a; os.makedirs(out, exist_ok=True)
    r = depth_pack.rule(open(os.path.join(depth_pack.HOST, 'bsp_r4host.cpp'), encoding='utf-8').read())
    todo = [(n, t) for n, t in depth_pack.load(sm5) if depth_pack.packs(t, r)]; rows = []; bad = 0
    with concurrent.futures.ThreadPoolExecutor(4) as ex:   # D3DCompile runs outside the interpreter lock
        def proof(x):
            s = text(x[1]); f = os.path.join(chk, sc.key(s) + '.dxbc'); return os.path.exists(f), os.path.exists(f) and open(f, 'rb').read() == sc.compile_(s, x[0])
        p = list(ex.map(proof, todo[:: max(1, len(todo) // 12)]))
        print('method: %d of %d unpatched texts have their entry, %d the same bytes' % (sum(x[0] for x in p), len(p), sum(x[1] for x in p))); bad += not all(x[1] for x in p) or not p

        def make(x):
            t = depth_pack.patch(x[1], r)
            if t is None:
                return None
            s = text(t); return sc.key(s), x[0], sc.compile_(s, x[0]), '%016x' % sc.fnv(s)
        for x, e in zip(todo, ex.map(make, todo)):
            if e is None:
                print('  %s: shape not known' % x[0]); bad += 1; continue
            open(os.path.join(out, e[0] + '.dxbc'), 'wb').write(e[2]); rows.append('\t'.join((e[0], e[1], 'main', 'ps_5_0', str(sc.FLAGS), str(len(e[2])), '%016x' % sc.fnv(e[2]), e[3], '')))
    open(os.path.join(out, 'index.tsv'), 'w', newline='\n').write('\n'.join(rows) + '\n')
    print('%d entries of %d depth shaders in %s' % (len(rows), len(todo), out)); print('DEPTH CACHE %s' % ('FAIL' if bad or not rows else 'PASS')); return 1 if bad or not rows else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
