"""cloud_judge.py thick|light|clear RUN --old OLD --ref REF - the sun behind cloud: glare on the screen (view g, camera at the sun) and glitter on the sea (view h, camera at the
sun's mirror place on the sea). Runs are tools/sky flights of one mission, same views (ONLY=g+h+..), same size and upscaler. One line a view, then PASS / FAIL / INCONCLUSIVE.
  OLD = the same flight with a program from before 25.12 (its sun ignores the cloud)
  REF = thick, light: RUN's program without any sun effect (post_sun=0 ocean_v5_sun=0); clear: OLD flown a second time = what two flights differ by themselves
Measure: sun(X) = mean brightness (0..255) X - REF in the half of the picture's width round the middle: the pictures are blurred over 1/40 of the height, waves are not compared.
  thick  RUN has nothing left of the sun: |sun| <= 0.7 levels in g and h      light  RUN keeps a part: 0.1 .. 0.65 of OLD's, in the views where OLD's is 1.5 levels or more
  clear  RUN = OLD: whole picture, mean |difference| <= 1.5 x noise + 0.4 levels (the limit of sky_judge.py --same)
Proof that the judge sees: OLD is judged as if it were RUN and must FAIL (thick, light); clear: RUN with the glare part of 2 levels added must FAIL. Else INCONCLUSIVE."""
import os, re, sys
import numpy as np
from PIL import Image, ImageFilter
W3 = np.array([.299, .587, .114], np.float32)


def view(d, v):
    m = Image.open(os.path.join(d, 'shots', v + '.png')).convert('RGB'); return np.asarray(m.filter(ImageFilter.BoxBlur(m.height // 80)), np.float32) @ W3


def healthy(d):
    log = lambda n: open(os.path.join(d, 'run', n), errors='replace').read() if os.path.isfile(os.path.join(d, 'run', n)) else ''
    g, e = log('guest64.log'), log('engine.log')
    return [w for w, b in (('not loaded', 'MISSION loaded' not in g), ('no result', 'MISSION RESULT' not in g), ('Lua or view error', re.search(r'SKY ERROR|LUA ERR', g + e)), ('stop or fault', re.search(r'STOP:|guest fault', g))) if b]


def judge(kind, run, old, ref):
    """(faults, lines, views that say something)"""
    bad, say, seen = [], [], 0
    for v in 'gh':
        r, o, z = run[v], old[v], ref[v]
        if kind == 'clear':
            a, n = float(abs(r - o).mean()), float(abs(z - o).mean()); lim = 1.5 * n + .4; seen += 1; say.append('%s: new - old %.2f, old - old %.2f, limit %.2f' % (v, a, n, lim)); bad += ['%s changed' % v] * (a > lim); continue
        w = r.shape[1]; mid = np.s_[:, w // 4:w - w // 4]; s, so = float((r - z)[mid].mean()), float((o - z)[mid].mean())
        say.append('%s: sun %.2f levels, old program %.2f' % (v, s, so))
        if kind == 'thick': seen += 1; bad += ['%s: sun left' % v] * (abs(s) > .7)
        elif so >= 1.5: seen += 1; bad += ['%s: %.2f of the old sun' % (v, s / so)] * (not .1 <= s / so <= .65)
    return bad, say, seen


def main():
    kind, run = sys.argv[1:3]; opt = lambda k: sys.argv[sys.argv.index(k) + 1]; dirs = [run, opt('--old'), opt('--ref')]
    sick = ['%s: %s' % (os.path.basename(os.path.normpath(d)), w) for d in dirs for w in healthy(d)]
    if sick: print('CLOUD INCONCLUSIVE', '; '.join(sick)); return 2
    p = [{v: view(d, v) for v in 'gh'} for d in dirs]; bad, say, seen = judge(kind, *p); print('\n'.join(say))
    planted = judge(kind, {v: p[0][v] + 2 for v in 'gh'} if kind == 'clear' else p[1], p[1], p[2])[0]; print('plant (%s): %s' % ('2 levels of light added' if kind == 'clear' else 'the old program', '; '.join(planted) or 'NOT CAUGHT'))
    res = 'FAIL' if bad else 'PASS' if planted and seen else 'INCONCLUSIVE'
    print('CLOUD %s %s %s %s' % (res, kind, os.path.basename(os.path.normpath(run)), '; '.join(bad))); return {'PASS': 0, 'FAIL': 1}.get(res, 2)


if __name__ == '__main__':
    sys.exit(main())
