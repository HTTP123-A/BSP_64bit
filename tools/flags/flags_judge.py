# flags_judge.py - judge of a flight with GPU flags (flaggpu2 24/12): flags the renderer drew on the picture / flags the game had in its main view.
# Reads the renderer's lines (out.txt, bsp_r4lib.log, ...) of a Windows or a Linux run:
#   BSPCHECK flags_coverage ok|FAIL|few: S of N flags in view drawn ...      one line every 10 s (bsp_r4host_flags.inl logLine)
#   BSPCHECK flags_draws_per_frame=D ...                                     at most 2 (one draw per level of detail)
#   BSPCHECK flags_texture FAIL ...                                          a flag texture that was not found (plain grey cloth)
#   python -B tools/flags/flags_judge.py FILE|RUNFOLDER ...    exit 0 = PASS, 1 = FAIL, 2 = nothing to judge (no coverage line or fewer than LEAST flags)
#   python -B tools/flags/flags_judge.py --selftest            a good log passes, every planted fault is caught
import os, re, sys
LEAST, RATIO, DRAWS = 300, 0.8, 2.0                                       # flag_wave.h kCoverageLeast, kCoverageRatio; the row's 'at most 2 draws a frame'
COVER = re.compile(r'BSPCHECK flags_coverage (\w+): (\d+) of (\d+) flags in view drawn')
PER = re.compile(r'BSPCHECK flags_draws_per_frame=([\d.]+) flags_game_draws_per_frame=([\d.]+)')
NAMES = ('out.txt', 'bsp_r4lib.log', 'engine.log')


def text_of(paths):
    out = []
    for p in paths:
        if os.path.isdir(p):                                              # the same lines may lie in several logs of a run: the first file that has them
            for n in NAMES:
                f = os.path.join(p, n)
                if os.path.exists(f):
                    t = open(f, encoding='utf-8', errors='replace').read()
                    if 'BSPCHECK flags_' in t: out.append(t); break
        else: out.append(open(p, encoding='utf-8', errors='replace').read())
    return '\n'.join(out)


def judge(t):
    """(exit code, line)"""
    cover = [(v, int(s), int(n)) for v, s, n in COVER.findall(t)]
    per = [(float(d), float(g)) for d, g in PER.findall(t)]
    bad = []
    shown, view = sum(c[1] for c in cover), sum(c[2] for c in cover)
    low = [c for c in cover if c[2] >= LEAST and c[1] < RATIO * c[2]]
    if view >= LEAST and shown < RATIO * view: bad.append('flags drawn / flags in view %.2f' % (shown / view))
    if low: bad.append('%d of %d windows below %.1f (worst %.2f)' % (len(low), len(cover), RATIO, min(c[1] / c[2] for c in low)))
    if any(d > DRAWS for d, g in per): bad.append('%.2f flag draws a frame' % max(d for d, g in per))
    if cover and any(g > 0 for d, g in per): bad.append('the game drew flags of its own')
    tex = len(re.findall(r'BSPCHECK flags_texture FAIL', t))
    if tex: bad.append('%d flag textures not found' % tex)
    facts = '%d of %d flags in view drawn%s, %d windows, at most %.2f draws a frame' % (shown, view, ' (%.2f)' % (shown / view) if view else '', len(cover), max((d for d, g in per), default=0))
    if bad: return 1, 'FLAGS FAIL: %s | %s' % ('; '.join(bad), facts)
    if view < LEAST: return 2, 'FLAGS NOT JUDGED: %s' % facts
    return 0, 'FLAGS PASS: %s' % facts


def selftest():
    def log(shown, view, draws=1.2, game=0.0, extra='', word='ok'):
        return '[1] BSPCHECK flags_draws_per_frame=%.2f flags_game_draws_per_frame=%.2f\n[1] BSPCHECK flags_coverage %s: %d of %d flags in view drawn (x)\n%s' % (draws, game, word, shown, view, extra)
    good = log(2900, 3000) + log(990, 1000)
    cases = [('good', good, 0), ('records dropped', good + log(260, 1000, word='FAIL'), 1), ('all lost', log(0, 3000, draws=0), 1), ('one draw per flag', good + log(3000, 3000, draws=5), 1),
             ('texture missing', good + 'BSPCHECK flags_texture FAIL: slot 0: cannot read japanflag.tga\n', 1), ('the game draws too', good + log(1000, 1000, game=3), 1),
             ('no flag in view', log(0, 0, draws=0), 2), ('no line at all', 'nothing', 2)]
    bad = 0
    for name, t, want in cases:
        rc, line = judge(t); ok = rc == want; bad += not ok
        print('%-20s -> %d %s%s' % (name, rc, 'as wanted' if ok else 'WRONG, wanted %d' % want, '' if ok else ' | ' + line))
    print('flags_judge selftest: %s' % ('PASS' if not bad else '%d WRONG' % bad)); return 1 if bad else 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['--selftest']: sys.exit(selftest())
    if not a: sys.exit('flags_judge.py FILE|RUNFOLDER ... | --selftest')
    rc, line = judge(text_of(a)); print(line); sys.exit(rc)
