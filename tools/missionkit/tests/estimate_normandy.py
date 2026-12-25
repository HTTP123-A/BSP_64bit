"""estimate_normandy.py - how the three bot players of missions/ww2_normandy.json fare, over many seeds and the three difficulties. No game runs.

  python -B tests/estimate_normandy.py STAGE [--seeds 20] [--jobs 3] [--set rule=value ...]      STAGE = what `mk.py compile --out` wrote
The bots are times (scenario.bot: when a post, a column, a plane is destroyed), the losses come from the engine's [assault] chance per gun and guessed harm per enemy
unit (mk.mock.landing). So this is an ESTIMATE that shows whether the rules hang together (a careful player wins, a careless one loses, an average one mostly wins
with losses). It does not say how long a real player needs for a post: only flights say that. --set tries another value of a rule without editing the JSON."""
import collections, concurrent.futures as cf, json, os, re, statistics, sys

HERE = os.path.dirname(os.path.abspath(__file__)); KIT = os.path.dirname(HERE); sys.path.insert(0, KIT)
import mk_mock
BOTS = ('win_careful', 'win_average', 'loss_careless')


def script(m, stage, sets):
    t = open(mk_mock.script_of(m, stage), encoding='latin-1').read()
    for k, v in sets:
        t, n = re.subn(r'(?m)(^\s*%s = )(\{[^}]*\}|[-\d.]+)' % re.escape(k), lambda x: x.group(1) + v, t, count=1)
        if n != 1: raise SystemExit('rule %s: not found in the compiled script' % k)
    return t


def one(a):
    m, stage, bot, d, seed, text = a
    log = mk_mock.run(m, stage, bot, d, seed, 4000, text)
    e = re.search(r'NORM end (\w+) (\w+) t (\d+) ashore (\d+) men (\d+) transports (\d+) columns (\d+) posts (\d+)', log)
    err = len(re.findall(r'MOCK ERROR|MK \S+ ERROR', log))
    return bot, d, (e.group(1), e.group(2)) + tuple(int(x) for x in e.groups()[2:]) if e else ('none', '', 0, 0, 0, 0, 0, 0), err


def main():
    if len(sys.argv) < 2: raise SystemExit(__doc__)
    arg = lambda n, d: int(sys.argv[sys.argv.index(n) + 1]) if n in sys.argv else d
    stage = os.path.abspath(sys.argv[1]); seeds, jobs = arg('--seeds', 20), arg('--jobs', 3)
    sets = [x.split('=', 1) for i, x in enumerate(sys.argv) if sys.argv[i - 1] == '--set']
    m = json.load(open(os.path.join(KIT, 'missions', 'ww2_normandy.json'), encoding='utf-8')); text = script(m, stage, sets) if sets else None
    res = collections.defaultdict(list); errs = 0
    with cf.ThreadPoolExecutor(jobs) as ex:
        for b, d, r, e in ex.map(one, [(m, stage, b, d, s, text) for b in BOTS for d in (0, 1, 2) for s in range(1, seeds + 1)]): res[b, d].append(r); errs += e
    print('%-14s %-5s %-6s %-14s %-16s %-6s %-8s %-6s %s' % ('bot', 'diff', 'won', 'craft (min)', 'men (min)', 'ships', 'columns', 'min', 'lost by'))
    med = lambda v: statistics.median(v)
    for (b, d), v in sorted(res.items(), key=lambda x: (BOTS.index(x[0][0]), x[0][1])):
        why = collections.Counter(r[1] for r in v if r[0] != 'won')
        print('%-14s %-5d %3d %%  %4.0f (%d)      %5.0f (%d)       %.1f    %.1f      %4.1f   %s' % (b, d, 100 * sum(r[0] == 'won' for r in v) / len(v), med([r[3] for r in v]), min(r[3] for r in v),
              med([r[4] for r in v]), min(r[4] for r in v), sum(r[5] for r in v) / len(v), sum(r[6] for r in v) / len(v), med([r[2] for r in v]) / 60, dict(why) or '-'))
    print('%d runs, %d with script errors' % (sum(len(v) for v in res.values()), errs))
    share = lambda b, d: sum(r[0] == 'won' for r in res[b, d]) / len(res[b, d])
    bad = [n for n, ok in (('a careful player wins at least 9 of 10 on every difficulty', all(share('win_careful', d) >= 0.9 for d in (0, 1, 2))),
                           ('an average player wins mostly on easy and normal', all(share('win_average', d) >= 0.7 for d in (0, 1))),
                           ('a careless player loses mostly on normal and hard', all(share('loss_careless', d) <= 0.3 for d in (1, 2))), ('no script error', errs == 0)) if not ok]
    print('estimate %s' % ('PASS' if not bad else 'FAIL: ' + '; '.join(bad)))
    return bool(bad)


if __name__ == '__main__': sys.exit(main())
