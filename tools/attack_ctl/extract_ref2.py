"""extract_ref2.py GUEST64.LOG OUT.csv - the attack samples of the REF scene's own planes (flight ATK_REF2, attack_trace=1) at 0.2 s,
one row per plane and tick: t, plane, class, task, x, z, h (above the target), range, speed, pitch, released (1 from the tick of the
rack's 'ordnance' event on). The Midway wave (classes 150/158/162 spawned by the mission at t 13) is left out: its target ships move."""
import csv
import sys

STEP = 0.2


def main(log, out):
    rows, last, release, first = [], {}, {}, {}
    for line in open(log, encoding='utf-8', errors='replace'):
        _, m, p = line.partition('ATTACK ')
        if not m:
            continue
        r = dict(tok.split('=', 1) for tok in p.split() if '=' in tok)
        if 'plane' not in r or 't' not in r:
            continue
        t, pl = float(r['t']), r['plane']
        if r.get('event') == 'rack' and r.get('result') == 'ordnance':
            release.setdefault(pl, t)
        if r.get('event') != 'sample':
            continue
        first.setdefault(pl, t)
        if first[pl] < 14.0:
            continue
        rows.append(dict(t=round(t, 2), plane=pl, cls=r['class'], task=r['task'], x=r['x'], z=r['z'], h=r['height'], range=r['range'],
                         speed=r['speed'], pitch=r['pitch']))
    # thin to STEP; the release tick (the rack event follows the sample of the same tick) and each plane's last row stay
    kept, final = [], {r['plane']: i for i, r in enumerate(rows)}
    for i, r in enumerate(rows):
        pl, t = r['plane'], r['t']
        r['released'] = int(pl in release and t >= release[pl] - 1e-3)
        flip = r['released'] and pl not in last
        if t - last.get(pl + 's', -9) >= STEP - 1e-3 or flip or final[pl] == i:
            kept.append(r)
            last[pl + 's'] = t
            if r['released']:
                last[pl] = t
    rows = kept
    with open(out, 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    print(len(rows), 'rows,', len({r['plane'] for r in rows}), 'planes; releases', {k: round(v, 1) for k, v in release.items()})


if __name__ == '__main__':
    main(*sys.argv[1:3])
