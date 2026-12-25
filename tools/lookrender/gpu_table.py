"""gpu_table.py - GPU cost of each look effect from the gpuprof CSVs of fly_look.sh runs.

  python -B gpu_table.py [MACHINE=win4060] [--runs D:/BSP_work/lookrender/runs] [--variants off,sea,smoke,terrain,high] [--out FILE.md]

Reads runs/<machine>/<variant>/<MISSION>_gpu.csv (rows frame,pass,gpu_ms,draws,frame_ms,present_ms; one row per frame and group + a 'total' row).
Per variant and mission: mean GPU ms per frame of the groups
    sea       = ocean + ocean_sim + trails      (the sea surface, its wave-tile CS, wakes / water trails)
    particles = particles
    terrain   = terrain
    busy      = the sum of every group of the frame (GPU work, without the gaps between frames)
    total     = the frame's first to last GPU time stamp (with a frame cap - xlive limiter fps=60 on big - this is ~the frame time: use busy)
over the frames of the CSV minus the first 30, up to the frame of the last good target shot in the window (shots.tsv), and minus frames without an ocean draw (result screen after a lost mission; --all-frames keeps them) (shader compiles right after gpu_clock; as tools/gpuprof/gpu_report.py). A group missing in a frame = 0 ms.
Then the mean over the missions (each mission weighs the same) and the delta of each variant against 'off' (same machine).
Caveat: flights are not deterministic (auto-play), so the scenes differ a little between runs: compare deltas larger than the off-vs-off noise
(fly 'off' twice to see it: tag off2). Writes markdown to stdout and to --out (default D:/BSP_work/lookrender/gpu_<machine>.md).
"""
import argparse, collections, csv, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import look_lib as L

SEA_ONLY = True
GROUPS = collections.OrderedDict([('sea', ('ocean', 'ocean_sim', 'trails')), ('particles', ('particles',)), ('terrain', ('terrain',)), ('busy', None), ('total', ('total',))])


def cut_frame(run_dir, mission):
    """the renderer frame of the last good target shot inside the gpuprof window (shots.tsv: mission, target, clock, frame, file, state); the CSV
    counts the same frames. Frames after it are dropped: after a lost mission the clock stops and the paused scene runs on at a very high frame rate."""
    last = L.MISSIONS[mission].get('gpu_last', max(L.MISSIONS[mission]['targets'])); best = None
    try:
        for l in open(os.path.join(run_dir, 'shots.tsv')):
            f = l.rstrip('\n').split('\t')
            if len(f) >= 6 and f[0] == mission and f[5] == 'ok' and int(f[1]) <= last: best = max(best or 0, int(f[3]))
    except (OSError, ValueError): pass
    return best


def load(path, skip=30, cut=None):
    rows = collections.defaultdict(dict)
    with open(path, newline='') as f:
        for r in csv.reader(f):
            if not r or r[0].startswith('#') or r[0] == 'frame' or len(r) < 3: continue
            try: rows[int(r[0])][r[1]] = float(r[2])
            except ValueError: continue
    fr = sorted(rows)[skip:]
    if cut: fr = [f for f in fr if f <= cut]
    if SEA_ONLY: fr = [f for f in fr if rows[f].get('ocean', 0) > 0]   # in-mission frames only: every battle frame of these sea missions draws the ocean;
    if not fr: return None                                              # the result screen / menus after a lost mission do not (and would dilute the means)
    out = {g: sum(sum(rows[f].get(p, 0.0) for p in ps) if ps else sum(v for k, v in rows[f].items() if k != 'total') for f in fr) / len(fr) for g, ps in GROUPS.items()}
    out['frames'] = len(fr); return out


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('machine', nargs='?', default='win4060'); ap.add_argument('--runs', default=L.RUNS)
    ap.add_argument('--variants', default='off,sea,smoke,terrain,high'); ap.add_argument('--base', default='off'); ap.add_argument('--out')
    ap.add_argument('--all-frames', action='store_true', help='keep frames without an ocean draw (menus, result screen)')
    a = ap.parse_args(); global SEA_ONLY; SEA_ONLY = not a.all_frames; vs = [v for v in a.variants.split(',') if v]
    if a.base not in vs: vs.insert(0, a.base)
    data = {}
    for v in vs:
        for m in L.ORDER:
            p = os.path.join(a.runs, a.machine, v, '%s_gpu.csv' % m)
            if os.path.exists(p): data[v, m] = load(p, cut=cut_frame(os.path.dirname(p), m))
    md = ['# GPU ms per frame by look variant - %s' % a.machine, '',
          'Mean GPU ms per frame (gpuprof, first 30 frames skipped). sea = ocean + ocean_sim + trails. Delta = variant minus `%s` on the same machine.' % a.base,
          'Flights are not deterministic: treat deltas below the off-vs-off noise (a second off run) as zero.', '']
    md += ['## Mean over the missions', '', '| variant | missions | frames | ' + ' | '.join('%s ms | d %s' % (g, g) for g in GROUPS) + ' |',
           '|---|---|---:|' + '---:|---:|' * len(GROUPS)]
    mean = {}
    for v in vs:
        got = [data[v, m] for m in L.ORDER if data.get((v, m))]
        if not got: md.append('| %s | (no csv) |' % v); continue
        mean[v] = {g: sum(x[g] for x in got) / len(got) for g in GROUPS}; mean[v]['frames'] = sum(x['frames'] for x in got)
        mean[v]['n'] = len(got)
    for v in vs:
        if v not in mean: continue
        b = mean.get(a.base); cells = []
        for g in GROUPS:
            d = '%+.3f' % (mean[v][g] - b[g]) if b and v != a.base else '-'
            cells.append('%.3f | %s' % (mean[v][g], d))
        md.append('| %s | %d | %d | %s |' % (v, mean[v]['n'], mean[v]['frames'], ' | '.join(cells)))
    md += ['', '## Per mission', '', '| mission | variant | frames | ' + ' | '.join('%s ms | d %s' % (g, g) for g in GROUPS) + ' |', '|---|---|---:|' + '---:|---:|' * len(GROUPS)]
    for m in L.ORDER:
        for v in vs:
            x = data.get((v, m))
            if not x: continue
            b = data.get((a.base, m))
            md.append('| %s | %s | %d | %s |' % (m, v, x['frames'], ' | '.join('%.3f | %s' % (x[g], '%+.3f' % (x[g] - b[g]) if b and v != a.base else '-') for g in GROUPS)))
    missing = ['%s/%s' % (v, m) for v in vs for m in L.ORDER if not data.get((v, m))]
    if missing: md += ['', 'Missing CSVs (not flown or empty): ' + ', '.join(missing)]
    text = '\n'.join(md) + '\n'; print(text)
    out = a.out or os.path.join(os.path.dirname(a.runs.rstrip('/\\')), 'gpu_%s.md' % a.machine)
    with open(out, 'w', encoding='utf-8') as h: h.write(text)
    print('written', out)


if __name__ == '__main__':
    main()
