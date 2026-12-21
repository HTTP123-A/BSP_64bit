"""tune.py OUTDIR [--quick] [--gens=N] [--roles=dive,torpedo] [--procs=N] - tunes the rule controller of sim.py per class inside its historical box (bounds.tsv) and compares it with the
exe as recorded (sim.OriginalDive / OriginalTorpedo, validate.py) on held-out scenarios.

Search: a small evolution strategy (diagonal CMA-like: 12 samples per generation, the best 4 weighted, step size from their spread) over
the box scaled to [0, 1], 15 generations, on 200 training scenarios (common random numbers, seed 11). Score = mean(hit x survival at
release) - 0.5 x crash rate (sim.evaluate). Report: 1000 test scenarios (seed 99) for the exe, the exe with the B20 ceiling (dive), the
box centre (untuned rule controller) and the tuned controller.
Writes OUTDIR/params.tsv (one row per class and parameter, with the box and its historical source) and OUTDIR/results.tsv."""
import csv
import math
import sys
from multiprocessing import Pool
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).parent))
import classes   # noqa: E402
import sim       # noqa: E402

BOUNDS = Path(__file__).with_name('bounds.tsv')
TRAIN, TEST = (200, 11), (1000, 99)
GENS, POP, ELITE = 15, 12, 4


def boxes():
    out, common = {}, {}
    for line in open(BOUNDS):
        if line.startswith('#') or not line.strip():
            continue
        role, cid, plane, param, lo, hi, src = line.rstrip('\n').split('\t')
        if cid == '*':
            common.setdefault(role, []).append((param, float(lo), float(hi), src))
        else:
            out.setdefault((role, int(cid), plane), []).append((param, float(lo), float(hi), src))
    for k in out:
        out[k] += common.get(k[0], [])
    return out


def controller(role, plane, prm, hmin=0.0):
    if role in ('dive', 'glide'):
        full = dict(prm, h_cruise=1300.0, h_min=hmin)
        return (lambda: sim.NewDiveGlide(plane, full)) if role == 'glide' else (lambda: sim.NewDive(plane, full))
    return lambda: sim.NewTorpedo(plane, prm)


def decode(box, u):
    return {p: lo + float(np.clip(x, 0, 1)) * (hi - lo) for (p, lo, hi, _), x in zip(box, u)}


def tune_one(job):
    (role, cid, name), box, gens = job          # gens travels with the job: Pool workers on Windows re-import this module
    C = classes.read()
    plane = sim.Plane(C[cid], cid)
    d = len(box)
    rng = np.random.default_rng(cid * 7 + (role == 'dive'))
    mean, sig = np.full(d, 0.5), np.full(d, 0.3)
    best = (-1e9, mean.copy())

    hmin = next((lo for p, lo, hi, _ in box if p == 'h_rel'), 0.0)     # release no lower than the historical box

    def f(u):
        return sim.evaluate(plane, controller(role, plane, decode(box, u), hmin), role, n=TRAIN[0], seed=TRAIN[1])['score']

    for g in range(gens):
        U = np.clip(mean + sig * rng.standard_normal((POP, d)), 0, 1)
        U[0] = mean
        S = np.array([f(u) for u in U])
        order = np.argsort(-S)
        if S[order[0]] > best[0]:
            best = (S[order[0]], U[order[0]].copy())
        w = np.log(ELITE + 0.5) - np.log(np.arange(1, ELITE + 1))
        w /= w.sum()
        el = U[order[:ELITE]]
        mean = w @ el
        sig = np.clip(0.7 * sig + 0.3 * np.sqrt(w @ (el - mean) ** 2) * 1.5, 0.02, 0.4)
    prm = decode(box, best[1])
    centre = decode(box, np.full(d, 0.5))
    res = {}
    if role in ('dive', 'glide'):
        res['exe'] = sim.evaluate(plane, lambda: sim.OriginalDive(plane, b20=False), role, *TEST)
        res['b20'] = sim.evaluate(plane, lambda: sim.OriginalDive(plane, b20=True), role, *TEST)
        res['b20_aim25'] = sim.evaluate(plane, lambda: sim.OriginalDive(plane, b20=True, aim25=True), role, *TEST)
    else:
        res['exe'] = sim.evaluate(plane, lambda: sim.OriginalTorpedo(plane), role, *TEST)
    res['centre'] = sim.evaluate(plane, controller(role, plane, centre, hmin), role, *TEST)
    res['new'] = sim.evaluate(plane, controller(role, plane, prm, hmin), role, *TEST)
    return role, cid, name, prm, box, res, best[0]


def main(av):
    out = Path(av[0])
    out.mkdir(parents=True, exist_ok=True)
    global GENS
    if '--quick' in av:
        GENS = 3
    GENS = int(next((a.split('=')[1] for a in av if a.startswith('--gens=')), GENS))
    jobs = sorted(boxes().items(), key=lambda kv: (kv[0][0], kv[0][1]))
    # role glide = step 1 (own 9C5180 only): the dive box, entered where the exe's glide state starts
    jobs += [(('glide',) + k[1:], v) for k, v in jobs if k[0] == 'dive']
    roles = next((a.split('=')[1].split(',') for a in av if a.startswith('--roles=')), None)
    if roles:
        jobs = [j for j in jobs if j[0][0] in roles]
    with Pool(int(next((a.split('=')[1] for a in av if a.startswith('--procs=')), 4))) as pool:
        done = pool.map(tune_one, [(k, v, GENS) for k, v in jobs])
    with open(out / 'params.tsv', 'w', newline='') as fp, open(out / 'results.tsv', 'w', newline='') as fr:
        fp.write('role\tclass\tplane\tparam\tvalue\tlo\thi\tsource\n')
        fr.write('role\tclass\tplane\tlogic\thit\treleased\tsurvival\tcrash\texposure_s\trelease_h\trelease_r\tscore\n')
        for role, cid, name, prm, box, res, train in done:
            for p, lo, hi, src in box:
                fp.write('%s\t%d\t%s\t%s\t%.3f\t%g\t%g\t%s\n' % (role, cid, name, p, prm[p], lo, hi, src))
            for logic, r in res.items():
                fr.write('%s\t%d\t%s\t%s\t%.3f\t%.3f\t%.3f\t%.3f\t%.1f\t%.0f\t%.0f\t%.3f\n' % (
                    role, cid, name, logic, r['hit'], r['released'], r['surv'], r['crashed'], r['exposure'], r['rel_h'], r['rel_r'], r['score']))
            line = '  '.join('%s hit %.0f%% rel %.0f%%' % (k, 100 * v['hit'], 100 * v['released']) for k, v in res.items())
            print('%-7s %-4s %s | %s' % (role, name, line, ' '.join('%s=%.3g' % kv for kv in prm.items())))


if __name__ == '__main__':
    main(sys.argv[1:])
