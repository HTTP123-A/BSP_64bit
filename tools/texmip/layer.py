r"""layer.py - data layer "texmip" (B20.11b shimmer): model textures of the game without a full mip chain, with one (mipfix.py / dds.remip).
  python -B layer.py make  --out SRC [--game GAME] [--overlay OV] MMOD ...   regenerate the textures these MMODs name into SRC (+ SRC/mipfix.tsv)
  python -B layer.py apply --stage STAGE [--src SRC]                         copy SRC's files into STAGE/overlay, rows in STAGE/files.tsv
  python -B layer.py check --stage STAGE [--src SRC] [--plant]               L1 every file of SRC is in the stage, same md5 (unless a later layer
      replaced it, then it must still have a full chain), L2 check.py T1/T2 on them, L3 each one is the game's texture with only levels
      added (size, format and the bytes of level 0 = the game file's), L4 files.tsv lists them.
SRC default D:\BSP_work\b2011b\texmip\overlay (B20.11b: the textures of the IJN submarines I-54 / I-58 / I-56 / Type A, 41 files).
Run after every layer that writes models\textures (it only adds files the overlay does not have; a file an earlier layer wrote is left to it,
and check L1 then asks that file for a full chain)."""
import argparse, glob, hashlib, os, shutil, subprocess, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import dds, check

LAYER = 'texmip'
SRC = r'D:\BSP_work\b2011b\texmip\overlay'


def md5(p): return hashlib.md5(open(p, 'rb').read()).hexdigest()


def files(src):
    return sorted(os.path.relpath(p, src).replace('\\', '/') for p in glob.glob(os.path.join(src, 'models', 'textures', '*.dds')))


def apply(stage, src):
    ov = os.path.join(stage, 'overlay'); ft = os.path.join(stage, 'files.tsv'); have = set()
    if os.path.exists(ft): have = {l.split('\t')[0].lower() for l in open(ft, encoding='utf-8')}
    rows, kept = [], 0
    for rel in files(src):
        dst = os.path.join(ov, *rel.split('/'))
        if check.find_file(rel, [ov]): kept += 1; continue            # an earlier layer owns it
        os.makedirs(os.path.dirname(dst), exist_ok=True); shutil.copyfile(os.path.join(src, *rel.split('/')), dst)
        if rel.lower() not in have: rows.append('%s\t%s\tTrue' % (rel, LAYER))
    if rows:
        with open(ft, 'a', encoding='utf-8') as f: f.write('\n'.join(rows) + '\n')
    check._LS.clear(); print('texmip layer: %d textures added, %d left to an earlier layer' % (len(rows), kept)); return 0


def l3(p_new, game):
    g = check.find_file('models/textures/' + os.path.basename(p_new), [game])
    if not g: return 'L3 %s: not a game texture' % p_new
    a, b = dds.Dds(open(p_new, 'rb').read()), dds.Dds(open(g, 'rb').read())
    return None if (a.w, a.h, a.fourcc, a.levels[0]) == (b.w, b.h, b.fourcc, b.levels[0]) else 'L3 %s: level 0 is not the game file\'s level 0 byte for byte' % p_new


def run_check(stage, src, game):
    check._LS.clear(); ov = os.path.join(stage, 'overlay'); bad = []; ft = os.path.join(stage, 'files.tsv')
    listed = {l.split('\t')[0].lower(): l.rstrip('\n').split('\t')[1] if '\t' in l else '' for l in open(ft, encoding='utf-8')} if os.path.exists(ft) else {}
    for rel in files(src):
        p = check.find_file(rel, [ov])
        if not p: bad.append('L1 %s missing in the stage' % rel); continue
        if md5(p) != md5(os.path.join(src, *rel.split('/'))) and listed.get(rel.lower(), '').find(LAYER) < 0:
            bad += [x + ' (a later layer replaced it)' for x in check.tex_faults(p, content=False)]; continue
        bad += check.tex_faults(p); x = l3(p, game); bad += [x] if x else []
        if rel.lower() not in listed: bad.append('L4 %s not in files.tsv' % rel)
    return bad


def plant(src, game):
    """a stage holding a level-0-only copy of one texture and missing another must fail"""
    import tempfile
    fs = files(src)
    with tempfile.TemporaryDirectory() as d:
        apply(d, src); rel = fs[0]; p = os.path.join(d, 'overlay', *rel.split('/')); g = dds.Dds(open(p, 'rb').read())
        open(p, 'wb').write(dds.write(g, [g.decode(0)]))                  # mips stripped
        os.remove(os.path.join(d, 'overlay', *fs[1].split('/')))
        bad = run_check(d, src, game)
    return any(os.path.basename(rel) in b and b.startswith('T1') for b in bad) and any(b.startswith('L1') for b in bad)


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('cmd', choices=['make', 'apply', 'check']); ap.add_argument('mmod', nargs='*')
    ap.add_argument('--stage'); ap.add_argument('--src', default=SRC); ap.add_argument('--out'); ap.add_argument('--game', default=check.GAME); ap.add_argument('--overlay')
    ap.add_argument('--plant', action='store_true'); a = ap.parse_args()
    if a.cmd == 'make':
        return subprocess.call([sys.executable, '-B', os.path.join(HERE, 'mipfix.py'), 'models', '--game', a.game, '--out', a.out or a.src] + (['--overlay', a.overlay] if a.overlay else []) + a.mmod)
    if a.cmd == 'apply': return apply(a.stage, a.src)
    bad = run_check(a.stage, a.src, a.game); rc = 0
    for b in bad: print('FAIL', b)
    print('texmip layer check: %s (%d files, %d faults)' % ('FAIL' if bad else 'PASS', len(files(a.src)), len(bad))); rc |= bool(bad)
    if a.plant:
        ok = plant(a.src, a.game); print('texmip layer plant: %s' % ('caught' if ok else 'MISSED')); rc |= not ok
    return rc


if __name__ == '__main__':
    sys.exit(main())
