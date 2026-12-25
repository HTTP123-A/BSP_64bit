"""estimate_truk.py STAGE [--runs 6] [--jobs 3] [--log DIR] [--harsh 1.4] [--plan ships,fields] [--set rule=value ...] - WW2TRUK offline with the flight bot in its three styles and the rough fight of fight_truk.lua.
STAGE = what mk.py compile --out wrote. Prints per style and difficulty: won, ships sunk, airfields out, player's minutes per stage. --plan: the order of the main targets of the bot.
An ESTIMATE of how the mission answers to better and worse play; the hit chances are assumptions. The real measure is the bot flown in the game."""
import argparse, concurrent.futures as cf, json, os, re, statistics as st, sys
HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE); sys.path.insert(0, KIT); sys.path.insert(0, HERE)
import mk_mock                                                                    # noqa: E402
from estimate_dunkirk import minutes                                              # noqa: E402
STYLES = ('careful', 'average', 'careless', 'passive')
rd = lambda *p: open(os.path.join(KIT, *p), encoding='latin-1').read()
def text(m, stage, style, harsh=None, plan=None, sets=()):
    own = open(mk_mock.script_of(m, stage), encoding='latin-1').read()
    for s in sets:
        k, v = s.split('=', 1); own, n = re.subn(r'((?:\["%s"\]|\b%s)\s*=\s*)(\{[^}]*\}|[\w.\-]+)' % (k, k), lambda x: x[1] + v, own, 1)
        if not n: raise SystemExit('no rule ' + k)
    p = 'plan = { %s }, ' % ', '.join('"%s"' % x for x in plan) if plan else ''
    return '%s\nMKT = { mode = "%s", %sthink = "%s" }\n%s%s\n%s' % (own, style, p, m['mk']['think'], rd('flights', 'bot_ww2_truk.lua'), '\nFIGHT = { harsh = %g }' % harsh if harsh else '', rd('tests', 'fight_truk.lua'))
def one(a):
    m, stage, style, diff, seed, logdir, harsh, plan, sets = a
    for k in (1, 2):                                                               # a run without its last line is a crash of the Lua program itself: said, and run once more
        log = mk_mock.run(m, stage, 'idle', diff, seed, 6000, text(m, stage, style, harsh, plan, sets))
        if 'MOCK END' in log: break
        print('BROKE OFF %s %d %d (run %d): %s' % (style, diff, seed, k, log.strip()[-120:]), flush=True)
    if logdir: os.makedirs(logdir, exist_ok=True); open('%s/%s_%d_%d.log' % (logdir, style, diff, seed), 'w', encoding='latin-1', errors='replace').write(log)
    e = re.search(r'TRUK end (\w+) (\w+) t (\d+) sunk (\d+) escaped (\d+) fields (\d+) tanks (\d+) base (\w+) carriers (\d+) saved (\d+) hit (\w+)', log)
    return dict(style=style, diff=diff, seed=seed, end=e and e[1], why=e and e[2], sunk=int(e[4]) if e else -1, esc=int(e[5]) if e else -1, fields=int(e[6]) if e else -1, tanks=int(e[7]) if e else -1, base=bool(e and e[8] == 'true'), cv=int(e[9]) if e else -1,
                saved=int(e[10]) if e else -1, hit=bool(e and e[11] == 'true'), min=minutes(log) if e else {}, errors=re.findall(r'(?:MOCK ERROR|BOT ERROR|MK \S+ ERROR|STDERR).*', log)[:3], agano='TRUK sunk Agano' in log, katori='TRUK sunk Katori' in log, log=log)
def runs(m, stage, styles=STYLES, diffs=(0, 1, 2), seeds=range(1, 7), jobs=3, logdir=None, harsh=None, plan=None, sets=()):
    with cf.ThreadPoolExecutor(jobs) as ex: return list(ex.map(one, [(m, stage, s, d, k, logdir, harsh, plan, sets) for s in styles for d in diffs for k in seeds]))
def show(R):
    print('%-9s %-5s %5s  %-12s %5s %5s %5s %5s %5s %6s %4s %4s  %s' % ('player', 'level', 'won', 'sunk l/m/h', 'field', 'tanks', 'base', 'cv', 'rafts', 'hit CV', 'Aga', 'Kat', 'minutes: S1 .. S7 = all'))
    for s in STYLES:
        for d in sorted({r['diff'] for r in R}):
            x = [r for r in R if r['style'] == s and r['diff'] == d]
            if not x: continue
            h = sorted(r['sunk'] for r in x); av = lambda k: st.mean(float(r[k]) for r in x); mm = [st.median(r['min'].get(n, 0) for r in x) for n in range(1, 8)]
            print('%-9s %-5s %2d/%-2d  %3d %3d %3d  %5.1f %5.1f %5.1f %5.1f %5.1f %6.1f %4.1f %4.1f  %s = %.0f' % (s, ('easy', 'mid', 'hard')[d], sum(r['end'] == 'won' for r in x), len(x), h[0], st.median(h), h[-1], av('fields'), av('tanks'), av('base'), av('cv'), av('saved'), av('hit'), av('agano'), av('katori'),
                  ' '.join('%.1f' % v for v in mm), st.median(sum(r['min'].values()) for r in x)))
def main():
    ap = argparse.ArgumentParser(description=__doc__); ap.add_argument('stage'); ap.add_argument('--runs', type=int, default=6); ap.add_argument('--jobs', type=int, default=3); ap.add_argument('--log'); ap.add_argument('--harsh', type=float)
    ap.add_argument('--plan'); ap.add_argument('--set', nargs='*', default=[]); ap.add_argument('--styles', default=','.join(STYLES)); ap.add_argument('--levels', default='0,1,2')
    a = ap.parse_args(); m = json.load(open(os.path.join(KIT, 'missions', 'ww2_truk.json'), encoding='utf-8'))
    R = runs(m, a.stage, a.styles.split(','), [int(x) for x in a.levels.split(',')], range(1, a.runs + 1), a.jobs, a.log, a.harsh, a.plan and a.plan.split(','), a.set); show(R)
    bad = [r for r in R if r['errors'] or not r['end']]
    for r in bad[:6]: print('FAULT', r['style'], r['diff'], r['seed'], r['errors'], '' if r['end'] else r['log'][-300:])
    return bool(bad)
if __name__ == '__main__': sys.exit(main())
