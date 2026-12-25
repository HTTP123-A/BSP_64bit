"""rocket_paths.py BEFORE AFTER OUT.png - the ways of the rockets of two flights of the rocket scene, side by side (the "RKT event=path" lines, see rocket_judge.py).
Every rocket starts at the left; the right end is its aim point. Above: height; below: how far it is off the straight line to the aim, sideways."""
import sys

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from rocket_judge import read, rows

INK, SOFT = '#191919', '#666666'
KINDS = [('free to turn at will (chance word large)', '#257de0'), ('no homing (chance word 0, tiny or negative)', '#f47230'), ('turn rate of the pilot table, or near it', '#00b894')]


def ways(run):
    rkt = list(rows(read(run)[0], 'RKT ')); flying, done = {}, []
    for r in rkt:
        if r['event'] == 'homing' and r['by'] == 'aim': flying[r['rocket']] = [r, None, []]
        elif r['event'] == 'release':
            for f in flying.values():
                if f[1] is None and f[0]['plane'] == r['plane']: f[1] = r
        elif r['event'] == 'path' and r['rocket'] in flying: flying[r['rocket']][2].append((r['x'], r['y'], r['z']))
        elif r['event'] == 'end' and r['rocket'] in flying:
            f = flying.pop(r['rocket']); f[2].append((r['ex'], r['ey'], r['ez'])); done.append((f, r['onTarget'] == 1))
    return done


fig, ax = plt.subplots(2, 2, figsize=(13, 7.6), sharex=True, sharey='row', facecolor='white')
for col, (name, run) in enumerate((('BEFORE the fix', sys.argv[1]), ('AFTER the fix', sys.argv[2]))):
    all_ = ways(run); used = set()
    for (home, rel, way), hit in all_:
        ax_, az = rel['ax'] - rel['px'], rel['az'] - rel['pz']; n = (ax_ * ax_ + az * az) ** .5; ux, uz = ax_ / n, az / n
        k = 0 if home['value'] > 10 * home['want'] else 2 if home['value'] > 0.1 * home['want'] else 1; used.add(k)
        along = [(x - rel['ax']) * ux + (z - rel['az']) * uz for x, _, z in way]
        for row, v in enumerate(([y for _, y, _ in way], [(z - rel['az']) * ux - (x - rel['ax']) * uz for x, _, z in way])):
            ax[row][col].plot(along, v, color=KINDS[k][1], lw=1.4, alpha=.75, label='_')
            if not hit: ax[row][col].plot(along[-1:], v[-1:], 'x', color=INK, ms=7, mew=1.6)
    ax[0][col].set_title('%s: %d rockets, %d hit the target' % (name, len(all_), sum(h for _, h in all_)), color=INK, loc='left', fontsize=12)
    ax[1][col].set_xlabel('metres to the aim point (0 = aim point)', color=SOFT)
    for row in (0, 1):
        ax[row][col].axvline(0, color=SOFT, lw=.8, ls=':'); ax[row][col].grid(color='#e6e6e6', lw=.6); ax[row][col].set_axisbelow(True); ax[row][col].tick_params(colors=SOFT)
        for s in ax[row][col].spines.values(): s.set_visible(False)
ax[0][0].set_ylabel('height, m', color=SOFT); ax[1][0].set_ylabel('sideways off the line to the aim, m', color=SOFT)
hands = [plt.Line2D([], [], color=c, lw=2, label=n) for n, c in KINDS] + [plt.Line2D([], [], color=INK, marker='x', ls='', label='ended beside the target')]
fig.legend(handles=hands, loc='lower center', ncol=4, frameon=False, labelcolor=INK, fontsize=9.5)
fig.suptitle('Rockets released by the AI rocket attack (state 7B5430), one flight each', x=.06, ha='left', color=INK, fontsize=13)
fig.tight_layout(rect=(0, .05, 1, .97)); fig.savefig(sys.argv[3], dpi=110)
