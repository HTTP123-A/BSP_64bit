"""m4_check.py BOOT.txt [--expect-fail] - plan M4 headless (sound on, no sound card): verdict of one m4_sound.sh run.
PASS needs: the mixer on without a sound card; the event project read and >= 1 event group loaded, no event bank error; >= 4 sound meter lines;
event starts and channels started > 0; sound in the mix (rms > 1e-4 in some 5 s window, more than one distinct hash among the windows with sound);
during gunfire (a 5 s window whose input meter saw shells in the world) the mix is not silent; the peak after the master limiter <= 1.0 in every window; the mission ran (MISSION loaded), no fault, QUIT code 0.
--expect-fail (the plants: event banks refused, M4_PLANT=1; limiter off, M4_PLANT=limiter): prints M4 PLANT CAUGHT when the verdict is FAIL, MISSED when PASS."""
import re
import sys


def ts(line):
    m = re.match(r'\[\s*([\d.]+)', line)
    return float(m.group(1)) if m else None


def verdict(text):
    lines = text.splitlines(); why, facts = [], []
    if not any('sound: mixer on, no sound card' in l for l in lines): why.append('mixer not on (no sound card mode)')
    ev = [l for l in lines if 'FMOD events ' in l and ' events, ' in l]
    ok = sum('loadEventData ok' in l for l in lines); bad = [l for l in lines if 'loadEventData error' in l or 'FMOD event bank' in l]
    facts.append('%d event groups loaded, %d bank errors' % (ok, len(bad)))
    if not ev: why.append('no event project')
    if ok < 1: why.append('no event group loaded')
    if bad: why.append('bank errors: ' + bad[0].strip()[-90:])
    met = []
    for l in lines:
        m = re.search(r'sound meter: ([\d.]+) s mixed, rms ([\d.]+), peak ([\d.]+), hash (\w+), (\d+) event starts, (\d+) channels started', l)
        if m:
            k = re.search(r'before the limiter peak ([\d.]+), limited frames (\d+)', l)
            met.append(dict(t=ts(l), rms=float(m.group(2)), peak=float(m.group(3)), hash=m.group(4), ev=int(m.group(5)), ch=int(m.group(6)), pre=float(k.group(1)) if k else None, hits=int(k.group(2)) if k else 0))
    if len(met) < 4: why.append('%d sound meter lines' % len(met))
    if met:
        loud = [x for x in met if x['rms'] > 1e-4]
        facts.append('%d meter windows, %d with sound, rms up to %.4f, peak %.3f, %d event starts, %d channels' % (len(met), len(loud), max(x['rms'] for x in met), max(x['peak'] for x in met), met[-1]['ev'], met[-1]['ch']))
        over = [x for x in met if x['peak'] > 1.0]
        pre = [x['pre'] for x in met if x['pre'] is not None]
        facts.append('peak after the limiter %.4f, before %.3f, %d limited frames' % (max(x['peak'] for x in met), max(pre) if pre else -1, met[-1]['hits']))
        if over: why.append('%d windows peak above full scale after the limiter (highest %.3f)' % (len(over), max(x['peak'] for x in over)))
        if not pre: why.append('no limiter figures in the meter')
        if met[-1]['ev'] < 1: why.append('no event started')
        if met[-1]['ch'] < 1: why.append('no channel started')
        if not loud: why.append('the mix is silent')
        elif len({x['hash'] for x in loud}) < 2: why.append('one hash for every window with sound')
        shots = [(ts(l), int(re.search(r'shells (\d+)', l).group(1))) for l in lines if 'INPUT meter' in l and 'shells' in l]
        fire = [x for x in met if any(x['t'] - 5 <= t <= x['t'] and n > 0 for t, n in shots)]
        facts.append('%d windows with shells in the world' % len(fire))
        if not fire: why.append('no gunfire window (no shells seen)')
        elif not any(x['rms'] > 1e-4 for x in fire): why.append('silent during gunfire')
    if not any('MISSION loaded' in l for l in lines): why.append('mission not loaded')
    f = [l for l in lines if re.search(r'guest fault|STOP:|unhandled', l)]
    if f: why.append('fault: ' + f[0].strip()[:100])
    if not any('QUIT: code 0' in l for l in lines): why.append('QUIT not 0')
    return not why, facts, why


def main():
    if len(sys.argv) < 2: print(__doc__); return 2
    ok, facts, why = verdict(open(sys.argv[1], encoding='utf-8', errors='replace').read())
    print(('M4 PASS ' if ok else 'M4 FAIL ') + '; '.join(facts) + ('' if ok else ' | ' + '; '.join(why)))
    if '--expect-fail' in sys.argv:
        print('M4 PLANT CAUGHT (the check fails)' if not ok else 'M4 PLANT MISSED'); return 0 if not ok else 1
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
