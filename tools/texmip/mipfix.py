r"""mipfix.py - give model textures without a full mip chain one (dds.remip: linear-light Lanczos from level 0, alpha coverage kept), same format.
  python -B mipfix.py files  --game GAME --out OVERLAY REL [REL ...]    the listed game files (models/textures/x.dds) -> OVERLAY/REL
  python -B mipfix.py models --game GAME --out OVERLAY MMOD [MMOD ...]  every texture these MMODs name (overlay first, then game) that lacks mips
  python -B mipfix.py tree   --game GAME --out DIR [--jobs N] [--limit N] every models\textures DDS of GAME without a full chain -> DIR (same paths);
                                                                    the install-time repair of a whole game folder (Windows and Linux data alike)
  python -B mipfix.py cache  --src TEXDIR --cache CACHE [--jobs N]          the texmip_all cache: every DDS of TEXDIR without a full chain ->
                                                                    CACHE/<md5 of the game file>.dds + a row in CACHE/index.tsv (src md5, out md5,
                                                                    levels before, after, size before, after, name); files already cached are skipped
Files that already have every level are skipped (never re-encoded). A file whose level 0 cannot be decoded (DX10, cube, PNG inside) is
skipped with a line. Output: one line per file + mipfix.tsv in --out (rel, size before, size after, levels before, after, md5 after)."""
import argparse, hashlib, os, sys, time
from concurrent.futures import ProcessPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import dds
check = None   # check.py (and its mmod reader) only for the files / models / tree modes: the cache mode needs dds.py alone


def fix_one(args):
    src, dst, rel = args
    try:
        data = open(src, 'rb').read(); d = dds.Dds(data)
        if d.kind != 'tex' or not d.levels: return (rel, 'skip', 'not a 2D picture we can read')
        if len(d.levels) >= d.full: return (rel, 'skip', 'complete')
        out = dds.remip(data)
        os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(out)
        return (rel, 'fixed', '%d\t%d\t%d\t%d\t%s' % (len(data), len(out), len(d.levels), dds.Dds(out).mips_said, hashlib.md5(out).hexdigest()))
    except Exception as e:
        return (rel, 'error', str(e)[:200])


def not_a_model(path):
    """skies (HDR numbers in the alpha), sea colour maps of a scene and pictures of the interface lie in models/textures too: not looked at from afar on a model"""
    n = os.path.basename(path).lower(); return n.startswith(('hdr_sky_', 'gui_')) or 'vizszinezes' in n


def need(path):
    """True if this DDS is a 2D picture of a model whose mip chain is short (reads the 128-byte header only)"""
    if not_a_model(path): return False
    with open(path, 'rb') as f: h = f.read(148)
    try: d = dds.Dds(h, header_only=True)
    except Exception: return False
    return d.kind == 'tex' and d.readable and d.mips_said < d.full


def cache_one(args):
    src, cdir = args
    try:
        data = open(src, 'rb').read(); h = hashlib.md5(data).hexdigest(); dst = os.path.join(cdir, h + '.dds')
        d = dds.Dds(data)
        if d.kind != 'tex' or not d.levels or len(d.levels) >= d.full: return None
        if os.path.exists(dst): out = open(dst, 'rb').read()
        else:
            out = dds.remip(data); e = dds.Dds(out)
            want = 128 + sum(e.level_bytes(l) for l in range(d.full))
            if len(out) != want or e.mips_said != d.full or e.levels[0] != d.levels[0]:      # a writer that does not give the same format (Pillow < 13)
                return 'error\t%s\tbad output (%d bytes, %d levels; want %d bytes, %d levels, level 0 unchanged)' % (os.path.basename(src), len(out), e.mips_said, want, d.full)
            tmp = dst + '.%d.tmp' % os.getpid(); open(tmp, 'wb').write(out); os.replace(tmp, dst)
        return '%s\t%s\t%d\t%d\t%d\t%d\t%s' % (h, hashlib.md5(out).hexdigest(), len(d.levels), dds.Dds(out).mips_said, len(data), len(out), os.path.basename(src))
    except Exception as e:
        return 'error\t' + os.path.basename(src) + '\t' + str(e)[:200]


def read_index(cdir):
    idx = {}
    p = os.path.join(cdir, 'index.tsv')
    if os.path.exists(p):
        for l in open(p, encoding='utf-8'):
            c = l.rstrip('\n').split('\t')
            if len(c) >= 7 and c[0] != 'error': idx[c[0]] = c
    return idx


def cache(src_dir, cdir, n, names=None):
    """fill CACHE for the DDS files of src_dir (or only `names`) that lack mips; returns the index {src md5: row}"""
    os.makedirs(cdir, exist_ok=True); t = time.time()
    files = [os.path.join(src_dir, f) for f in (names if names is not None else sorted(os.listdir(src_dir))) if f.lower().endswith('.dds')]
    todo = [f for f in files if need(f)]; rows, errs = [], []
    with ProcessPoolExecutor(max_workers=max(1, n)) as ex:
        for r in ex.map(cache_one, [(f, cdir) for f in todo], chunksize=1):
            if r is None: continue
            (errs if r.startswith('error') else rows).append(r)
    idx = read_index(cdir); new = [r for r in rows if r.split('\t')[0] not in idx]
    if new:
        with open(os.path.join(cdir, 'index.tsv'), 'a', encoding='utf-8') as f: f.write('\n'.join(new) + '\n')
    for e in errs: print(e)
    print('mipfix cache: %d of %d files lack mips, %d new in the cache, %d errors, %.0f s' % (len(rows), len(files), len(new), len(errs), time.time() - t))
    return read_index(cdir)


def run(jobs, out, n):
    rows, t = [], time.time()
    with ProcessPoolExecutor(max_workers=n) as ex:
        for rel, what, info in ex.map(fix_one, jobs, chunksize=1):
            print(what, rel, info.split('\t')[-1] if what == 'fixed' else info, flush=True)
            if what == 'fixed': rows.append(rel + '\t' + info)
    with open(os.path.join(out, 'mipfix.tsv'), 'a', encoding='utf-8') as f:
        for r in rows: f.write(r + '\n')
    print('mipfix: %d fixed of %d in %.0f s' % (len(rows), len(jobs), time.time() - t)); return rows


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('mode', choices=['files', 'models', 'tree', 'cache']); ap.add_argument('items', nargs='*')
    ap.add_argument('--game', default=r'C:\BSP\BSP_Source\out\game'); ap.add_argument('--out'); ap.add_argument('--src'); ap.add_argument('--cache'); ap.add_argument('--overlay')
    ap.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 2) - 2)); ap.add_argument('--limit', type=int, default=0)
    a = ap.parse_args()
    if a.mode == 'cache': cache(a.src, a.cache, a.jobs); return
    global check; import check
    os.makedirs(a.out, exist_ok=True); roots = ([a.overlay] if a.overlay else []) + [a.game]; jobs = []
    if a.mode == 'files':
        for rel in a.items:
            src = check.find_file(rel, roots)
            if not src: print('missing', rel); continue
            rel = os.path.relpath(src, a.overlay if a.overlay and src.startswith(a.overlay) else a.game).replace('\\', '/'); jobs.append((src, os.path.join(a.out, rel), rel))
    elif a.mode == 'models':
        seen = set()
        for m in a.items:
            for n in check.mmod_textures(m):
                src = check.find_file('models/textures/' + n, roots) or check.find_file('models/textures/' + os.path.splitext(n)[0] + '.dds', roots)
                if not src or not src.lower().endswith('.dds') or src.lower() in seen: continue
                seen.add(src.lower()); rel = 'models/textures/' + os.path.basename(src); jobs.append((src, os.path.join(a.out, rel), rel))
    else:
        td = os.path.join(a.game, 'models', 'textures')
        for f in sorted(os.listdir(td)):
            if f.lower().endswith('.dds'): jobs.append((os.path.join(td, f), os.path.join(a.out, 'models', 'textures', f), 'models/textures/' + f))
        if a.limit: jobs = jobs[:a.limit]
    run(jobs, a.out, a.jobs)


if __name__ == '__main__':
    main()
