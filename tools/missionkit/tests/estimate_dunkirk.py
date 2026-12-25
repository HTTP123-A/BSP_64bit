"""estimate_dunkirk.py STAGE [--runs 6] [--jobs 2] [--log DIR] [--harsh 1.6] - WW2DUNK offline with the flight bot in its three styles and the rough fight of fight_dunkirk.lua.
STAGE = what mk.py compile --out wrote. Prints per style and difficulty: won, men home (lowest, middle, highest), medal, ships lost, player's minutes per stage.
An ESTIMATE of how the mission answers to better and worse play; the hit chances are assumptions. The real measure is the bot flown in the game."""
import argparse, concurrent.futures as cf, json, os, re, statistics as st, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE); FLY = os.path.join(os.path.dirname(KIT), 'bigmap', 'fly')
sys.path.insert(0, KIT); sys.path.insert(0, FLY)
import mk_mock, tail                                                              # noqa: E402
STYLES = ('careful', 'average', 'careless')
def text(m, stage, style, harsh=None):
    own = open(mk_mock.script_of(m, stage), encoding='latin-1').read()
    return own + '\n' + tail.text(m, style, 1, KIT) + ('\nFIGHT = { harsh = %g }\n' % harsh if harsh else '\n') + open(os.path.join(HERE, 'fight_dunkirk.lua'), encoding='latin-1').read()
def minutes(log):
    """player's minutes per stage: the mission clock with each compressed stretch divided by its factor"""
    ev = [(float(t), 'c', float(f) if w == 'on' else 1.0) for t, f, w in re.findall(r'([\d.]+) MK \S+ timecomp x([\d.]+) (on|off)', log)]
    ev += [(float(t), 's', int(n)) for t, n in re.findall(r'([\d.]+) MK \S+ stage (\d+) start', log)]
    e = re.search(r'([\d.]+) MK \S+ (?:won|lost)', log); end = float(e[1]) if e else float(re.search(r'([\d.]+) MOCK END', log)[1])
    out, f, s, t0 = {}, 1.0, 0, 0.0
    for t, k, v in sorted(ev, key=lambda x: (x[0], x[1] == 's')) + [(end, 'e', 0)]:
        out[s] = out.get(s, 0) + (t - t0) / f / 60; t0 = t
        if k == 'c': f = v
        elif k == 's': s = v
    out.pop(0, None); return out
def one(a):
    m, stage, style, diff, seed, logdir, harsh = a
    for k in (1, 2):                                                               # a run that ends without its last line is a crash of the Lua program itself: said, and run once more
        log = mk_mock.run(m, stage, 'idle', diff, seed, 7000, text(m, stage, style, harsh))
        if 'MOCK END' in log: break
        print('BROKE OFF %s %d %d (run %d): %s' % (style, diff, seed, k, log.strip()[-120:]), flush=True)
    else: return dict(style=style, diff=diff, seed=seed, end=None, why=None, home=-1, lost=-1, down=0, medal=None, sunk=[], min={}, errors=['broke off twice'], sum=[], route='-', tail=log[-400:])
    if logdir: os.makedirs(logdir, exist_ok=True); open('%s/%s_%d_%d.log' % (logdir, style, diff, seed), 'w', encoding='latin-1', errors='replace').write(log)
    e = re.search(r'DUNK end (\w+) (\w+) home (\d+) lost (\d+) beach (\d+) aboard (\d+) down (\d+) (?:subs \d+ ferries \d+ )?medal (\w+)', log)
    errs = re.findall(r'(?:MOCK ERROR|OKT ERROR|MK \S+ ERROR|STDERR).*', log)
    return dict(style=style, diff=diff, seed=seed, end=e and e[1], why=e and e[2], home=int(e[3]) if e else -1, lost=int(e[4]) if e else -1, down=int(e[7]) if e else -1, medal=e and e[8],
                sunk=re.findall(r'DUNK sunk (\w+) with (\d+)', log), min=minutes(log), errors=errs[:3], sum=[float(x) for x in re.findall(r' sum (\d+) ', log)], route=(re.findall(r'DUNK route (\w)', log) or ['-'])[0], tail=log[-400:] if not e else '')
def runs(m, stage, styles, diffs, seeds, jobs=2, logdir=None, harsh=None):
    with cf.ThreadPoolExecutor(jobs) as ex: return list(ex.map(one, [(m, stage, s, d, k, logdir, harsh) for s in styles for d in diffs for k in seeds]))
def show(R):
    print('%-9s %-5s %5s  %-19s %-22s %5s %5s  %s' % ('player', 'level', 'won', 'men home min/mid/max', 'medals', 'ships', 'down', 'minutes: S1 S2 S3 S4 S5 = all'))
    for s in STYLES:
        for d in sorted({r['diff'] for r in R}):
            x = [r for r in R if r['style'] == s and r['diff'] == d]
            if not x: continue
            h = sorted(r['home'] for r in x); md = {k: sum(r['medal'] == k for r in x) for k in ('gold', 'silver', 'bronze', 'none')}
            mm = [st.median(r['min'].get(n, 0) for r in x) for n in range(1, 6)]
            print('%-9s %-5s %d/%d   %5d %5d %5d   %-22s %5.1f %5.1f  %s = %.0f' % (s, ('easy', 'mid', 'hard')[d], sum(r['end'] == 'won' for r in x), len(x), h[0], st.median(h), h[-1], ' '.join('%s%d' % (k[0:2], v) for k, v in md.items() if v),
                  st.mean(len(r['sunk']) for r in x), st.mean(r['down'] for r in x), ' '.join('%.1f' % v for v in mm), st.median(sum(r['min'].values()) for r in x)))
def main():
    ap = argparse.ArgumentParser(description=__doc__); ap.add_argument('stage'); ap.add_argument('--runs', type=int, default=6); ap.add_argument('--jobs', type=int, default=2); ap.add_argument('--log'); ap.add_argument('--harsh', type=float, help='a world where the enemy hits that many times as often and the guns bring down as many times fewer'); ap.add_argument('--styles', default=','.join(STYLES)); ap.add_argument('--levels', default='0,1,2')
    a = ap.parse_args(); m = json.load(open(os.path.join(KIT, 'missions', 'ww2_dunkirk.json'), encoding='utf-8'))
    R = runs(m, a.stage, a.styles.split(','), [int(x) for x in a.levels.split(',')], range(1, a.runs + 1), a.jobs, a.log, a.harsh); show(R)
    for r in R:
        if r['errors'] or not r['end']: print('FAULT', r['style'], r['diff'], r['seed'], r['errors'], r['tail'][-300:])
    return any(r['errors'] or not r['end'] for r in R)
if __name__ == '__main__': sys.exit(main())
