"""range_table.py - the table class x angle x speed x order, before and after, from flights of tools/helm/range.sh (judge.py's own reading and limits).
  python3 -B range_table.py --before LOG... --after LOG...     -> markdown on stdout. A turn over a limit is bold; (b) = blocked, judged apart; - = no data."""
import sys
import judge

KINDS = ['DD', 'CL', 'CA', 'BB', 'CV', 'SS', 'AP']


def cells(paths):
    out = {}
    for r in judge.rows_of(judge.read(paths)):
        kind = {'DD2': 'DD', 'BB2': 'BB'}.get(r['kind'], r['kind'])
        out[(kind, r['name'].split('#')[0].replace('globals.unitclass_', '').replace('_class', ''), r['deg'], r['speed'], r['order'])] = r
    return out


def cell(r):
    if r is None: return '-'
    if r['ratio'] is None: return 'no data'
    h = r['h']
    if h['point'] < 0: return '**never**'
    ratio = '%.2f' % r['ratio']; over = '%.1f' % h['over']
    text = '%.0f s %s / %s' % (h['point'], '**%s**' % ratio if r['ratio'] > judge.RATIO else ratio, '**%s**' % over if h['over'] >= judge.OVER else over)
    if h['swings'] > judge.SWINGS: text += ' **%d swings**' % h['swings']
    if h.get('astern', 0) > 5: text += ' astern %.0f s' % h['astern']
    return text + (' (b)' if r['blocked'] > 0 else '')


def best(h):
    """the soonest a rudder of this class lets the bow point: ratio and seconds, marked when even that is over the limit (the limit stays)"""
    x = judge.rudder_ratio(h)
    return '%.2f = %.0f s%s' % (x, x * h['ideal'], ' (over 1.20 by itself)' if x > judge.RATIO else '')


def main(a):
    if '--before' not in a or '--after' not in a: print(__doc__); return 2
    k = a.index('--after'); before, after = cells(a[a.index('--before') + 1:k]), cells(a[k + 1:])
    print('| class | turn | speed | order | rudder s | physical best (rudder time alone) | before: point ratio / over | after: point ratio / over |\n|---|---|---|---|---|---|---|---|')
    keys = sorted(set(before) | set(after), key=lambda q: (KINDS.index(q[0]) if q[0] in KINDS else 99, q[1], q[4], q[3], q[2]))
    for q in keys:
        b, f = before.get(q), after.get(q); r = (f if f and f['ratio'] is not None else b) or {}
        h = r.get('h')
        print('| %s %s | %d | %s | %s | %s | %s | %s | %s |' % (q[0], q[1].replace('_', ' '), q[2], q[3], q[4], '%.1f' % h['rt'] if h and 'rt' in h else '-', best(h) if h and r['ratio'] is not None else '-', cell(b), cell(f)))
    for name, c in (('before', before), ('after', after)):
        o = [r for r in c.values() if r['ratio'] is not None and r['blocked'] <= 0]
        bad = [r for r in o if r['state'] == 'BAD']
        print('\n%s: %d turns judged, %d within all limits, %d over; %d blocked apart, %d without data' % (name, len(o), len(o) - len(bad), len(bad), sum(1 for r in c.values() if r['blocked'] > 0), sum(1 for r in c.values() if r['ratio'] is None)))
    return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
