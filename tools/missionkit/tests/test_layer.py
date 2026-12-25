"""test_layer.py - the stage layer on a scratch copy: apply + checks + plants, earlier() shows the older layers their own files, revert gives the
stage back byte for byte.   python -B tests/test_layer.py [STAGE] [WORKDIR]"""
import hashlib, os, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE)
sys.path.insert(0, KIT)
import mk_compile as C, mk_stage as S
STAGE = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else 'D:/BSP_work/b2011/data_B2011')
WORK = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else 'D:/BSP_work/missionkit/layertest')


def state(d):
    out = {}
    for r, _, fs in os.walk(d):
        for f in fs: p = os.path.join(r, f); out[os.path.relpath(p, d).replace('\\', '/')] = hashlib.md5(open(p, 'rb').read()).hexdigest()
    return out


def main():
    if os.path.isdir(WORK): 
        if not os.path.exists(os.path.join(WORK, 'test_layer.mark')): raise SystemExit('%s is not a folder of this test' % WORK)
        shutil.rmtree(WORK)
    os.makedirs(WORK); open(os.path.join(WORK, 'test_layer.mark'), 'w').close()
    rels = [S.MT, C.EN_LAN] + [m['source'][k] for _, m in S.released() for k in ('scn', 'nav', 'lua')]
    lines = open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8').read().rstrip('\n').split('\n'); keep = [lines[0]]
    for l in lines[1:]:
        if l.split('\t')[0].lower() not in {r.lower() for r in rels}: continue
        keep.append(l)
        for d in ('overlay', 'before'):
            p = os.path.join(STAGE, d, l.split('\t')[0])
            if os.path.exists(p): C.wr(os.path.join(WORK, d, l.split('\t')[0]), C.rd_bytes(p))
    open(os.path.join(WORK, 'files.tsv'), 'w', encoding='utf-8', newline='\n').write('\n'.join(keep) + '\n')
    a = state(WORK); bad = []
    S.apply(WORK)
    b = state(WORK)
    if S.run_checks(WORK, True): bad.append('checks')
    with S.earlier(WORK): e = state(os.path.join(WORK, 'overlay'))
    if e != {k[8:]: v for k, v in a.items() if k.startswith('overlay/')}: bad.append('earlier() does not show the older state')
    if state(WORK) != b: bad.append('earlier() did not put the layer back')
    S.revert(WORK)
    if state(WORK) != a: bad.append('revert: %s' % sorted(set(state(WORK).items()) ^ set(a.items()))[:4])
    print('test_layer: %s (%d files of the stage, %d after the layer)' % ('PASS' if not bad else 'FAIL ' + '; '.join(bad), len(a), len(b)))
    return bool(bad)


if __name__ == '__main__': sys.exit(main())
