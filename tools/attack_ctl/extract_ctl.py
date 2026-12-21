"""extract_ctl.py GUEST64.LOG OUT.csv - the glide ticks our rules flew (attack_trace=1, gate=ctl of own 9C5180) of a flight, one row per
plane and sample (0.1-0.2 s): t, plane, class, tx, tz (the target, a still ship: fitted to the range of all the plane's samples against
that target), x, z, h (above the target, the ctl gate's height), range (to the target), speed, pitch, miss
(the ctl gate's predicted miss), pitch_cmd, released (1 on the tick of the rack's 'ordnance' event and after). Flight ATK_B20 (step 1 as
built in B20.0, 250119e4e: the throw not yet x kThrowShare) -> b20_ctl_tracks.csv, replayed by validate.py check 5."""
import collections
import csv
import sys

import numpy as np


def main(log, out):
    rows, release, seen, table = [], {}, collections.defaultdict(list), ''
    for line in open(log, encoding='utf-8', errors='replace'):
        _, m, p = line.partition('ATTACK ')
        if not m:
            continue
        if 'event=table' in p:                   # B20.4: the attack_ctl table the build flies (attack_ctl_table.h kTableHash)
            table = dict(tok.split('=', 1) for tok in p.split() if '=' in tok)['attack_ctl']
            continue
        if 'event=rack' in p and 'result=ordnance' in p:
            r = dict(tok.split('=', 1) for tok in p.split() if '=' in tok)
            release.setdefault(r['plane'], float(r['t']))
            continue
        if 'event=sample' not in p:
            continue
        head, _, ctl = p.partition('gate=ctl')
        r = dict(tok.split('=', 1) for tok in head.split() if '=' in tok)
        seen[(r['plane'], r['target'])].append((float(r['x']), float(r['z']), float(r['range'])))
        if not ctl:
            continue
        c = dict(tok.split('=', 1) for tok in ctl.split() if '=' in tok)
        if 'miss' not in c:               # B20.3: a glide that extends / turns back in (phase 1 / 2) has no release test
            continue
        rows.append(dict(t=round(float(r['t']), 2), plane=r['plane'], cls=c['class'], target=r['target'], x=r['x'], z=r['z'], h=c['height'], range=r['range'],
                         speed=r['speed'], pitch=r['pitch'], miss=c['miss'], pitch_cmd=c['pitch_cmd'],
                         h_rel=c['h_rel'], tol=c['tol']))
    fit = {}
    for key, s in seen.items():                  # (x - tx)^2 + (z - tz)^2 = range^2, linear in tx, tz, tx^2 + tz^2
        a = np.array(s)
        sol = np.linalg.lstsq(np.c_[2 * a[:, 0], 2 * a[:, 1], np.ones(len(a))], a[:, 0] ** 2 + a[:, 1] ** 2 - a[:, 2] ** 2, rcond=None)[0]
        resid = np.abs(np.hypot(a[:, 0] - sol[0], a[:, 1] - sol[1]) - a[:, 2]).max()
        fit[key] = (round(sol[0], 2), round(sol[1], 2)) if resid < 1.0 else None     # a moving ship: no fit
    for r in rows:
        r['table'] = table                       # '' before B20.4 (no table line in the trace)
        r['tx'], r['tz'] = fit[(r['plane'], r.pop('target'))] or ('', '')
        r['released'] = int(r['plane'] in release and r['t'] >= release[r['plane']] - 0.15)
    with open(out, 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=['t', 'plane', 'cls', 'tx', 'tz'] + [k for k in rows[0] if k not in ('t', 'plane', 'cls', 'tx', 'tz')])
        w.writeheader()
        w.writerows(rows)
    print(len(rows), 'rows,', len({r['plane'] for r in rows}), 'planes; releases', len(release))


if __name__ == '__main__':
    main(*sys.argv[1:3])
