"""mk_diff.py - what changed between two missionkit/1 missions (orig -> redesign).

  python -B mk_diff.py old.json new.json [--md] [--out file]

Lists: units moved (distance, heading change), hidden flag changes, removed / added units, regroups, groups added / removed / changed,
counts per side and type before / after (start / hidden), stages and waves added / removed, objectives added / removed / changed,
paths / points added / removed.
"""
import argparse, collections, json, math, sys
from pathlib import Path


def live(js):
    return {u['name']: u for u in js.get('units', []) if not u.get('removed')}


def counts(js):
    c = collections.Counter()
    for u in js.get('units', []):
        if u.get('removed'): continue
        c[(u.get('side') or '?', u.get('cat') == 'plane' and 'Plane' or u.get('type') or '?', 'hidden' if u.get('hidden') else 'start')] += 1
    return c


def waves(js):
    out = collections.OrderedDict()
    for st in js.get('stages', []):
        for w in st.get('waves', []):
            out[(w.get('group'), json.dumps(w.get('at'), sort_keys=True))] = dict(stage=st.get('n'), **w)
    return out


def hdiff(a, b):
    return (b - a + 180) % 360 - 180


def diff(old, new):
    A, B = live(old), live(new)
    Ua = {u['name']: u for u in old.get('units', [])}
    d = collections.OrderedDict()
    d['ids'] = (old.get('id'), new.get('id'))
    d['removed'] = [dict(name=n, cls=A[n].get('class'), side=A[n].get('side'), group=A[n].get('group')) for n in A if n not in B]
    d['added'] = [dict(name=n, cls=B[n].get('class'), side=B[n].get('side'), group=B[n].get('group'), copy_of=B[n].get('copy_of'))
                  for n in B if n not in A]
    mv, hid, rg = [], [], []
    for n in A:
        if n not in B: continue
        a, b = A[n], B[n]
        dist = math.hypot(b['x'] - a['x'], b['z'] - a['z'])
        dh = hdiff(a.get('hdg') or 0, b.get('hdg') or 0)
        if dist >= 1 or abs(dh) >= 1:
            mv.append(dict(name=n, cls=a.get('class'), side=a.get('side'), dist=round(dist), dhdg=round(dh), frm=(a['x'], a['z']), to=(b['x'], b['z']),
                           hdg=(a.get('hdg'), b.get('hdg'))))
        if bool(a.get('hidden')) != bool(b.get('hidden')): hid.append(dict(name=n, frm=bool(a.get('hidden')), to=bool(b.get('hidden'))))
        if a.get('group') != b.get('group'): rg.append(dict(name=n, frm=a.get('group'), to=b.get('group')))
    mv.sort(key=lambda x: -x['dist'])
    d['moved'], d['hidden'], d['regrouped'] = mv, hid, rg
    Ga = {g['id']: g for g in old.get('groups', [])}
    Gb = {g['id']: g for g in new.get('groups', [])}
    d['groups_added'] = [dict(id=k, side=g.get('side'), role=g.get('role'), n=len(g.get('units', [])), leader=g.get('leader')) for k, g in Gb.items() if k not in Ga]
    d['groups_removed'] = [dict(id=k, side=g.get('side'), role=g.get('role'), n=len(g.get('units', []))) for k, g in Ga.items() if k not in Gb]
    ch = []
    for k in Ga:
        if k not in Gb: continue
        a, b = Ga[k], Gb[k]
        c = {}
        for f in ('role', 'leader', 'stage', 'spawn', 'path', 'side'):
            if a.get(f) != b.get(f): c[f] = (a.get(f), b.get(f))
        sa, sb = set(a.get('units', [])), set(b.get('units', []))
        if sa != sb: c['units'] = ('-' + ','.join(sorted(sa - sb)), '+' + ','.join(sorted(sb - sa)))
        if c: ch.append(dict(id=k, changes=c))
    d['groups_changed'] = ch
    ca, cb = counts(old), counts(new)
    keys = sorted(set(ca) | set(cb))
    d['counts'] = [dict(side=s, type=t, when=w, before=ca[(s, t, w)], after=cb[(s, t, w)]) for s, t, w in keys]
    sa = {s.get('n'): s for s in old.get('stages', [])}
    sb = {s.get('n'): s for s in new.get('stages', [])}
    d['stages'] = (len(sa), len(sb))
    d['stages_added'] = [dict(n=n, title=s.get('title'), start=s.get('start'), objectives=s.get('objectives'), waves=len(s.get('waves', [])))
                         for n, s in sb.items() if n not in sa]
    d['stages_removed'] = [dict(n=n, title=s.get('title')) for n, s in sa.items() if n not in sb]
    wa, wb = waves(old), waves(new)
    d['waves_added'] = [dict(stage=w['stage'], group=w.get('group'), side=w.get('side'), at=w.get('at')) for k, w in wb.items() if k not in wa]
    d['waves_removed'] = [dict(stage=w['stage'], group=w.get('group'), side=w.get('side'), at=w.get('at')) for k, w in wa.items() if k not in wb]
    Oa = {(o['level'], o['n']): o for o in old.get('objectives', [])}
    Ob = {(o['level'], o['n']): o for o in new.get('objectives', [])}
    d['objectives_added'] = [dict(ref='%s/%d' % k, kind=o.get('kind'), text=o.get('text') or o.get('text_key'), stage=o.get('stage'),
                                  targets=len(o.get('targets', []))) for k, o in Ob.items() if k not in Oa]
    d['objectives_removed'] = [dict(ref='%s/%d' % k, kind=o.get('kind'), text=o.get('text')) for k, o in Oa.items() if k not in Ob]
    oc = []
    for k in Oa:
        if k not in Ob: continue
        a, b = Oa[k], Ob[k]
        c = {}
        for f in ('kind', 'text', 'text_key', 'stage', 'id'):
            if a.get(f) != b.get(f): c[f] = (a.get(f), b.get(f))
        ta, tb = set(a.get('targets', [])), set(b.get('targets', []))
        if ta != tb: c['targets'] = ('-' + ','.join(sorted(ta - tb)), '+' + ','.join(sorted(tb - ta)))
        if c: oc.append(dict(ref='%s/%d' % k, changes=c))
    d['objectives_changed'] = oc
    for k in ('paths', 'points'):
        na = {p['name'] for p in old.get(k, [])}; nb = {p['name'] for p in new.get(k, [])}
        d[k + '_added'] = sorted(nb - na); d[k + '_removed'] = sorted(na - nb)
    d['strings_added'] = sorted(set(new.get('strings') or {}) - set(old.get('strings') or {}))
    return d


def summary(d):
    """one-line counts"""
    return ('%d moved, %d hidden-flag changes, %d removed, %d added, %d regrouped; groups +%d -%d ~%d; stages %d -> %d; waves +%d -%d; '
            'objectives +%d -%d ~%d' % (len(d['moved']), len(d['hidden']), len(d['removed']), len(d['added']), len(d['regrouped']),
                                         len(d['groups_added']), len(d['groups_removed']), len(d['groups_changed']), d['stages'][0], d['stages'][1],
                                         len(d['waves_added']), len(d['waves_removed']), len(d['objectives_added']), len(d['objectives_removed']),
                                         len(d['objectives_changed'])))


def render(d, md=False, limit=60):
    L = []
    h = (lambda t: L.append('\n## ' + t)) if md else (lambda t: L.append('\n' + t + '\n' + '-' * len(t)))

    def table(head, rows):
        if not rows: L.append('(none)'); return
        if md:
            L.append('| ' + ' | '.join(head) + ' |'); L.append('|' + '---|' * len(head))
            for r in rows[:limit]: L.append('| ' + ' | '.join(str(x) for x in r) + ' |')
        else:
            w = [max(len(str(x)) for x in [hh] + [r[i] for r in rows[:limit]]) for i, hh in enumerate(head)]
            L.append('  '.join(str(hh).ljust(w[i]) for i, hh in enumerate(head)))
            for r in rows[:limit]: L.append('  '.join(str(x).ljust(w[i]) for i, x in enumerate(r)))
        if len(rows) > limit: L.append('... %d more' % (len(rows) - limit))
    L.append(('# ' if md else '') + 'mk_diff %s -> %s' % d['ids'])
    L.append(summary(d))
    h('Counts per side / type (start / hidden)')
    agg = collections.OrderedDict()
    for c in d['counts']:
        k = (c['side'], c['type'])
        a = agg.setdefault(k, [0, 0, 0, 0])
        i = 0 if c['when'] == 'start' else 1
        a[i] += c['before']; a[2 + i] += c['after']
    table(['side', 'type', 'before start/hidden', 'after start/hidden', 'delta'],
          [[s, t, '%d/%d' % (a[0], a[1]), '%d/%d' % (a[2], a[3]), '%+d' % (a[2] + a[3] - a[0] - a[1])] for (s, t), a in agg.items()])
    h('Units moved (%d)' % len(d['moved']))
    table(['unit', 'class', 'side', 'moved m', 'heading', 'from', 'to'],
          [[m['name'], m['cls'], m['side'], m['dist'], '%s -> %s (%+d)' % (m['hdg'][0], m['hdg'][1], m['dhdg']), '%d,%d' % m['frm'], '%d,%d' % m['to']]
           for m in d['moved']])
    h('Hidden flag changes (%d)' % len(d['hidden']))
    table(['unit', 'before', 'after'], [[x['name'], x['frm'], x['to']] for x in d['hidden']])
    h('Removed units (%d)' % len(d['removed']))
    table(['unit', 'class', 'side', 'group'], [[x['name'], x['cls'], x['side'], x['group']] for x in d['removed']])
    h('Added units (%d)' % len(d['added']))
    table(['unit', 'class', 'side', 'group', 'copy_of'], [[x['name'], x['cls'], x['side'], x['group'], x['copy_of']] for x in d['added']])
    h('Regrouped units (%d)' % len(d['regrouped']))
    table(['unit', 'from', 'to'], [[x['name'], x['frm'], x['to']] for x in d['regrouped']])
    h('Groups')
    table(['change', 'group', 'detail'], [['added', g['id'], '%s %s, %d units, leader %s' % (g['side'], g['role'], g['n'], g['leader'])] for g in d['groups_added']] +
          [['removed', g['id'], '%s %s, %d units' % (g['side'], g['role'], g['n'])] for g in d['groups_removed']] +
          [['changed', g['id'], '; '.join('%s: %s -> %s' % (k, v[0], v[1]) for k, v in g['changes'].items())] for g in d['groups_changed']])
    h('Stages %d -> %d, waves' % d['stages'])
    table(['change', 'stage', 'detail'], [['stage added', s['n'], '%s start %s, objectives %s, %d waves' % (s['title'], json.dumps(s['start']), s['objectives'], s['waves'])]
                                         for s in d['stages_added']] + [['stage removed', s['n'], s['title']] for s in d['stages_removed']] +
          [['wave added', w['stage'], '%s (%s) at %s' % (w['group'], w['side'], json.dumps(w['at']))] for w in d['waves_added']] +
          [['wave removed', w['stage'], '%s (%s) at %s' % (w['group'], w['side'], json.dumps(w['at']))] for w in d['waves_removed']])
    h('Objectives')
    table(['change', 'objective', 'detail'], [['added', o['ref'], '%s %r stage %s, %d targets' % (o['kind'], o['text'], o['stage'], o['targets'])] for o in d['objectives_added']] +
          [['removed', o['ref'], '%s %r' % (o['kind'], o['text'])] for o in d['objectives_removed']] +
          [['changed', o['ref'], '; '.join('%s: %s -> %s' % (k, v[0], v[1]) for k, v in o['changes'].items())] for o in d['objectives_changed']])
    h('Paths / points / strings')
    L.append('paths +%s -%s; points +%s -%s; strings +%d' % (d['paths_added'] or '[]', d['paths_removed'] or '[]', d['points_added'] or '[]',
                                                           d['points_removed'] or '[]', len(d['strings_added'])))
    return '\n'.join(L) + '\n'


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('old'); ap.add_argument('new')
    ap.add_argument('--md', action='store_true')
    ap.add_argument('--out')
    ap.add_argument('--limit', type=int, default=60)
    a = ap.parse_args(argv)
    old = json.load(open(a.old, encoding='utf-8')); new = json.load(open(a.new, encoding='utf-8'))
    t = render(diff(old, new), a.md, a.limit)
    if a.out: open(a.out, 'w', encoding='utf-8', newline='\n').write(t)
    else: sys.stdout.write(t)
    return 0


if __name__ == '__main__':
    sys.exit(main())
