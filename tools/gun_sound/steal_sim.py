# steal_sim.py - GUNSND_1217: which playback FMOD's "max playbacks" drops when one AA mount fills an event by itself (fmod_events.h ev_get).
# Model: shots of a mount at `rate` per second, barrels a few metres apart (random 0..4 m around the mount), camera `dist` m away; each one-shot lasts `length` s
# and decays about 20 dB per second after its 0.1 s crack. Counted: a drop of a playback younger than 0.5 s = an audible cut of a fresh shot.
import random, sys

def run(policy, rate, dist, length=3.57, cap=30, seconds=20.0, seed=1):
    rnd = random.Random(seed)
    live, t, cuts, drops, dropped_age = [], 0.0, 0, 0, []
    while t < seconds:
        live = [v for v in live if t - v[0] < length]                       # ended ones leave by themselves
        while len(live) >= cap:
            worst, most = None, -1.0
            for v in live:                                                  # oldest first, like e.live
                d = v[1] * v[1]
                if policy == 'old' and d > most: worst, most = v, d
                if policy == 'new' and (worst is None or d > most * 1.21 + 100.0): worst, most = v, d
            live.remove(worst); drops += 1; age = t - worst[0]; dropped_age.append(age)
            if age < 0.5: cuts += 1
        live.append((t, dist + rnd.uniform(-2.0, 2.0)))
        t += 1.0 / rate
    mean = sum(dropped_age) / len(dropped_age) if dropped_age else 0.0
    return drops, cuts, mean

if __name__ == '__main__':
    bad = 0
    for rate, dist in ((4.0, 30.0), (10.0, 30.0), (15.4, 30.0), (10.0, 300.0), (4.0, 5.0)):
        o, n = run('old', rate, dist), run('new', rate, dist)
        print('%5.1f shots/s at %4.0f m: drops %4d | cuts of a fresh shot (<0.5 s) farthest-only %4d, oldest-when-as-far %4d | mean age dropped %.2f s -> %.2f s' % (
            rate, dist, o[0], o[1], n[1], o[2], n[2]))
        bad += n[1] > 0
    sys.exit(1 if bad else 0)
