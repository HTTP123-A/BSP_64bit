r"""layer_all.py - data layer "texmip_all" (B20.11b+): EVERY models\textures DDS of the game without a full mip chain gets one (dds.remip:
linear-light Lanczos from level 0, alpha coverage kept, level 0 bytes unchanged). The files are DERIVED FROM THE GAME'S OWN ASSETS: they are made
from the owner's game folder at stage time and never go to git or the web. Measured 23.12: 5,318 of 21,099 textures lack mips (5.0 GB -> 6.6 GB).

  python -B layer_all.py apply --stage STAGE [--game GAME] [--cache CACHE] [--jobs N]
  python -B layer_all.py check --stage STAGE [--game GAME] [--cache CACHE] [--plant] [--sample N]
  python -B layer_all.py cache --game GAME [--cache CACHE] [--jobs N]          fill the cache only (mipfix.py cache)

CACHE (env BSP_TEXMIP_CACHE, default D:\BSP_work\texmip_cache): <md5 of the game file>.dds + index.tsv (src md5, out md5, levels before,
after, size before, after, name). A game file whose md5 is in the index is copied, not re-made, so restaging takes a minute; a new or changed
game file is made on this machine (Pillow >= 13: an older Pillow writes other formats, which the cache refuses). The whole cache was made on
the A40 (112 cores, 81 s).

apply: for each game texture that lacks levels and that no earlier layer put into STAGE\overlay (an earlier layer's file is left to it), the
cached file -> STAGE\overlay\models\textures\<name>, a row "<rel>\ttexmip_all\tTrue" in files.tsv, and STAGE\texmip_all.tsv (rel, game md5,
out md5). Run it after every layer that writes models\textures (stock_upgrade 28, postwar_units 31) and before 22 loc.
check (A1-A7):
  A1 every game texture without a full chain has a file in the overlay (this layer's or an earlier layer's)
  A2 (md5s remembered by name + size + mtime: a re-check reads only changed files) this layer's files = texmip_all.tsv = the cache index for the game file's CURRENT md5 (a changed game file makes the stage stale;
     game md5s are remembered by name + size + mtime in CACHE\stat_md5.tsv, so a restage hashes only changed files; layer files are linked
     from the cache when the stage is on its volume, else copied)
  A3 full chain, same size / format as the game file, file length right, level 0 = the game file's level 0 byte for byte: checked on
     every file when the cache is filled (mipfix.cache_one), here on the A5 sample (A2 ties every other file to its cache entry)
  A4 files.tsv lists each
  A5 on a fixed sample (--sample N, default 48, plus the I-boat): check.py T2 (each level a filtered reduction of level 0, no aliasing
     spike) and every level within 1.5 (mean) of the same file made again here from the game file
  A6 every models\textures DDS another layer put into the overlay has a full chain too (T1)
plants (--plant): on a 4-file stage made the same way: a missing file (A1), a stale file (A2), a point-sampled level (A5), level 0 changed (A3);
the unchanged mini stage must pass."""
import argparse, hashlib, os, shutil, sys, tempfile, time
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import numpy as np
import dds, mipfix

LAYER = 'texmip_all'
CACHE = os.environ.get('BSP_TEXMIP_CACHE') or r'D:\BSP_work\texmip_cache'
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
ALWAYS = ['jss004_i_54_1944_a.dds']                                       # the I-boat (owner's report 23.12) is always in the A5 sample


def md5f(p):
    h = hashlib.md5()
    with open(p, 'rb') as f:
        for b in iter(lambda: f.read(1 << 22), b''): h.update(b)
    return h.hexdigest()


_MEMO = {}


def md5_game(p, cache, tag=''):
    """md5 of a game file, remembered in CACHE/stat_md5.tsv by (name, size, mtime ns): a restage hashes only files that changed"""
    memo = _MEMO.get(cache)
    if memo is None:
        memo = _MEMO[cache] = {}; f = os.path.join(cache, 'stat_md5.tsv')
        if os.path.exists(f):
            for l in open(f, encoding='utf-8'):
                c = l.rstrip('\n').split('\t')
                if len(c) == 4: memo[(c[0], c[1], c[2])] = c[3]
    st = os.stat(p); key = (tag + os.path.basename(p).lower(), str(st.st_size), str(st.st_mtime_ns)); h = memo.get(key)
    if h is None:
        h = memo[key] = md5f(p)
        with open(os.path.join(cache, 'stat_md5.tsv'), 'a', encoding='utf-8') as f: f.write('\t'.join(key) + '\t' + h + '\n')
    return h


def place(src, dst):
    """hard link when the stage is on the cache's volume (no second copy of 6 GB; A2 still sees an edit: the index keeps the md5), else copy"""
    if os.path.exists(dst): os.remove(dst)
    try: os.link(src, dst)
    except OSError: shutil.copyfile(src, dst)


def tex_dir(root): return os.path.join(root, 'models', 'textures')


def listing(d):
    """{lower name: real name} of the .dds files in d"""
    return {f.lower(): f for f in os.listdir(d) if f.lower().endswith('.dds')} if os.path.isdir(d) else {}


def wanted(game):
    """{lower name: game path} of the game textures that lack mip levels (headers only)"""
    td = tex_dir(game); return {k: os.path.join(td, v) for k, v in sorted(listing(td).items()) if mipfix.need(os.path.join(td, v))}


def read_tsv(p):
    return [l.rstrip('\n').split('\t') for l in open(p, encoding='utf-8') if l.strip()] if os.path.exists(p) else []


def apply(stage, game, cache, jobs, under=None):
    t = time.time(); ov = tex_dir(os.path.join(stage, 'overlay')); os.makedirs(ov, exist_ok=True); have = listing(ov)
    if under: have = {**listing(tex_dir(os.path.join(under, 'overlay'))), **have}
    want = wanted(game); mine = {k: p for k, p in want.items() if k not in have}
    os.makedirs(cache, exist_ok=True); srcmd5 = {k: md5_game(p, cache) for k, p in mine.items()}; idx = mipfix.read_index(cache)
    miss = sorted(os.path.basename(mine[k]) for k, h in srcmd5.items() if h not in idx or not os.path.exists(os.path.join(cache, h + '.dds')))
    if miss:
        print('texmip_all: %d game textures not in the cache, making them here' % len(miss))
        idx = mipfix.cache(tex_dir(game), cache, jobs, names=miss)
    ft = os.path.join(stage, 'files.tsv'); listed = {r[0].lower() for r in read_tsv(ft)}; rows, man, skipped, nbytes = [], [], [], 0
    for k, p in sorted(mine.items()):
        h = srcmd5[k]
        if h not in idx: skipped.append(os.path.basename(p)); continue        # a format the writer cannot make (DXT2/4, 16-bit): the game file stays
        rel = 'models/textures/' + os.path.basename(p); dst = os.path.join(ov, os.path.basename(p))
        place(os.path.join(cache, h + '.dds'), dst); nbytes += os.path.getsize(dst)
        man.append('%s\t%s\t%s' % (rel, h, idx[h][1]))
        if rel.lower() not in listed: rows.append('%s\t%s\tTrue' % (rel, LAYER))
    if rows:
        with open(ft, 'a', encoding='utf-8') as f: f.write('\n'.join(rows) + '\n')
    with open(os.path.join(stage, 'texmip_all.tsv'), 'w', encoding='utf-8') as f: f.write('\n'.join(man) + ('\n' if man else ''))
    print('texmip_all layer: %d textures (%.2f GB), %d left to an earlier layer, %d the writer cannot make (game file kept: %s), %.0f s'
          % (len(man), nbytes / 1e9, len(want) - len(mine), len(skipped), ', '.join(skipped[:8]) + (' ...' if len(skipped) > 8 else ''), time.time() - t))
    return 0


def a3(p, g):
    """faults of one layer file against its game file (headers + level 0 bytes)"""
    a, b = dds.Dds(open(p, 'rb').read()), dds.Dds(open(g, 'rb').read())
    if (a.w, a.h, a.fmt) != (b.w, b.h, b.fmt): return ['A3 %s: %dx%d %s, the game file is %dx%d %s' % (p, a.w, a.h, a.fmt, b.w, b.h, b.fmt)]
    f = []
    if a.mips_said != a.full or len(a.levels) != a.full: f.append('A3 %s: %d of %d mip levels' % (p, len(a.levels), a.full))
    if len(a.data) != 128 + sum(a.level_bytes(l) for l in range(a.full)): f.append('A3 %s: %d bytes, not the length of a full chain' % (p, len(a.data)))
    if not a.levels or not b.levels or a.levels[0] != b.levels[0]: f.append('A3 %s: level 0 is not the game file\'s level 0 byte for byte' % p)
    return f


REMAKE = 1.5   # mean |difference| of a level vs dds.remip(game file) made here; 0.00 measured for files made on the A40 (Pillow 13), a point-sampled chain 3-25


def remake_error(p, g):
    """worst level (8 px and more) of p against the same file made again from the game file: the content check of A5"""
    import numpy as np
    a, f = dds.Dds(open(p, 'rb').read()), dds.Dds(dds.remip(open(g, 'rb').read())); worst = 0.0
    for l in range(1, min(len(a.levels), len(f.levels))):
        if min(a.size(l)) < 8: break
        worst = max(worst, float(np.abs(a.decode(l)[..., :3].astype(np.float32) - f.decode(l)[..., :3]).mean()))
    return worst


def run_check(stage, game, cache, sample=48, under=None):
    import check
    ovr = os.path.join(stage, 'overlay'); ov = tex_dir(ovr); have = listing(ov); bad = []
    below = listing(tex_dir(os.path.join(under, 'overlay'))) if under else {}
    want = {k: p for k, p in wanted(game).items() if k not in below}; bad += ['A6 %s: the release has its own, this one would cover it' % k for k in sorted(set(below) & set(have))]; man = {r[0].lower(): r for r in read_tsv(os.path.join(stage, 'texmip_all.tsv'))}; idx = mipfix.read_index(cache)
    listed = {r[0].lower(): (r[1] if len(r) > 1 else '') for r in read_tsv(os.path.join(stage, 'files.tsv'))}
    can = {k for k, p in want.items() if k in have or ('models/textures/' + k) in man}
    unmade = [k for k in want if k not in can]                               # formats the writer cannot make: apply printed them; they must stay few
    if len(unmade) > 16: bad.append('A1 %d game textures without mips and without a layer file (%s ...)' % (len(unmade), ', '.join(unmade[:6])))
    for k in sorted(set(want) - set(have)):
        if ('models/textures/' + k) in man: bad.append('A1 %s: in texmip_all.tsv, missing in the overlay' % k)
    mine = []
    for rel, row in sorted(man.items()):
        k = rel.split('/')[-1]
        if k not in have: continue
        p = os.path.join(ov, have[k]); g = want.get(k)
        if g is None: bad.append('A2 %s: the game file has mips now (or is gone): stale layer file' % rel); continue
        mine.append(k); gm = md5_game(g, cache); om = md5_game(p, cache, 'stage:')
        if gm != row[1]: bad.append('A2 %s: the game file changed since the stage (md5 %s, staged from %s)' % (rel, gm[:8], row[1][:8]))
        elif om != row[2] or idx.get(gm, [None, None])[1] != om: bad.append('A2 %s: not the cached file for this game file (md5 %s)' % (rel, om[:8]))
        if listed.get(rel, '').find(LAYER) < 0: bad.append('A4 %s: not in files.tsv as %s' % (rel, LAYER))
    # A7 every normal map: levels made as directions (until 25.12 they were filtered as colours: bent, and the cache kept them)
    for k in mine:
        a = dds.Dds(open(os.path.join(ov, have[k]), 'rb').read())
        if len(a.levels) < 4 or not dds.is_normal_map(a.decode(0)): continue
        e = remake_error(os.path.join(ov, have[k]), want[k])               # 0 for a file made by this dds.py, 0.3 to 3 for one filtered as a colour
        if e > 0.05: bad.append('A7 %s: a normal map whose levels are not the mean directions (off by %.2f)' % (k, e))
    step = max(1, len(mine) // max(1, sample)); pick = sorted(set(mine[::step]) | {k for k in ALWAYS if k in mine})
    for k in pick:
        p = os.path.join(ov, have[k]); bad += a3(p, want[k]) + ['A5 ' + x for x in check.tex_faults(p)]; e = remake_error(p, want[k])
        if e > REMAKE: bad.append('A5 %s: levels differ from a fresh remake of the game file by %.2f (mean, worst level; max %.1f)' % (p, e, REMAKE))
    owned = {r[0].lower() for r in man.values()}
    for k, v in sorted(have.items()):
        if ('models/textures/' + k) not in owned: bad += ['A6 ' + x for x in check.tex_faults(os.path.join(ov, v), content=False)]
    return bad, len(mine), len(pick)


def plant(cache):
    """a 4-file mini game + stage; each planted fault must be caught, the untouched one must pass"""
    names = ['jss004_i_54_1944_a.dds', 'b5n2_kate.dds', 'A6M5_Base.dds', 'ground_towns_08.dds', 'A6M_Bump.dds']; res = []
    with tempfile.TemporaryDirectory() as d:
        g = os.path.join(d, 'game'); os.makedirs(tex_dir(g))
        for n in names: shutil.copyfile(os.path.join(tex_dir(GAME), n), os.path.join(tex_dir(g), n))
        def stage(tag):
            s = os.path.join(d, tag); os.makedirs(s); open(os.path.join(s, 'files.tsv'), 'w').close()
            import contextlib, io
            with contextlib.redirect_stdout(io.StringIO()): apply(s, g, cache, 2)
            return s, tex_dir(os.path.join(s, 'overlay'))
        s, ov = stage('good'); b, _, _ = run_check(s, g, cache, 4); res.append(('untouched_passes', not b))
        s, ov = stage('missing'); os.remove(os.path.join(ov, names[1])); b, _, _ = run_check(s, g, cache, 4); res.append(('missing_file', any(x.startswith('A1') for x in b)))
        s, ov = stage('stale'); p = os.path.join(ov, names[2]); x = bytearray(open(p, 'rb').read()); x[-200] ^= 0xFF; os.remove(p); open(p, 'wb').write(x)
        b, _, _ = run_check(s, g, cache, 4); res.append(('stale_file', any(y.startswith('A2') for y in b)))
        s, ov = stage('point'); p = os.path.join(ov, names[0]); a = dds.Dds(open(p, 'rb').read()); l0 = a.decode(0); os.remove(p)   # (a hard link into the cache: never write through it)
        open(p, 'wb').write(dds.write(a, [l0[::2 ** l, ::2 ** l] for l in range(a.full)], keep0=True))
        b, _, _ = run_check(s, g, cache, 4); res.append(('point_sampled_level', any(y.startswith('A5') and 'fresh remake' in y for y in b)))
        s, ov = stage('bent'); n = [x for x in listing(ov).values() if dds.is_normal_map(dds.Dds(open(os.path.join(ov, x), 'rb').read()).decode(0))][0]; p = os.path.join(ov, n); a = dds.Dds(open(p, 'rb').read())
        l0 = a.decode(0); keep, dds.is_normal_map = dds.is_normal_map, lambda x: False; chain = dds.make_chain(l0); dds.is_normal_map = keep; os.remove(p); open(p, 'wb').write(dds.write(a, chain, keep0=True))
        b, _, _ = run_check(s, g, cache, 4); res.append(('normal_map_as_colour', any(y.startswith('A7') for y in b)))
        s, ov = stage('covers'); b, _, _ = run_check(s, g, cache, 4, under=s); res.append(('covers_the_release', any(y.startswith('A6') for y in b)))
        s, ov = stage('level0'); p = os.path.join(ov, names[3]); x = bytearray(open(p, 'rb').read()); x[200] ^= 0xFF; os.remove(p); open(p, 'wb').write(x)
        b, _, _ = run_check(s, g, cache, 4); res.append(('level0_changed', any(y.startswith('A3') for y in b)))
    return res


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('cmd', choices=['apply', 'check', 'cache']); ap.add_argument('--stage'); ap.add_argument('--under', help='the stage of the release this layer goes on top of, when it is kept in a folder of its own: its textures are left alone'); ap.add_argument('--game', default=GAME)
    ap.add_argument('--cache', default=CACHE); ap.add_argument('--jobs', type=int, default=max(1, min(8, (os.cpu_count() or 2) - 2)))
    ap.add_argument('--plant', action='store_true'); ap.add_argument('--sample', type=int, default=48); a = ap.parse_args()
    if a.cmd == 'cache': mipfix.cache(tex_dir(a.game), a.cache, a.jobs); return 0
    if a.cmd == 'apply': return apply(a.stage, a.game, a.cache, a.jobs, a.under)
    bad, n, ns = run_check(a.stage, a.game, a.cache, a.sample, a.under); rc = 0
    for b in bad[:60]: print('FAIL', b)
    print('texmip_all layer check: %s (%d files, T2 on %d, %d faults)' % ('FAIL' if bad else 'PASS', n, ns, len(bad))); rc |= bool(bad)
    if a.plant:
        r = plant(a.cache); missed = [n for n, ok in r if not ok]
        print('texmip_all plants: %d of %d caught%s' % (len(r) - len(missed), len(r), (' MISSED ' + ', '.join(missed)) if missed else '')); rc |= bool(missed)
    return rc


if __name__ == '__main__':
    sys.exit(main())
