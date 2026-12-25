"""training_judge.py RUN_DIR LOOK_DIR PAGES_FILE  |  --ref LOOK_DIR  |  --plant RUN_DIR LOOK_DIR PAGES_FILE
Judges a TRAINING.sh flight (training_steps.txt) from its pictures (1024 x 768) and logs. One line "TRAINING PASS|FAIL <run> | ...".
PASS: the known title plates held (menu_mouse.py, PAGES PASS); Single Player: every step has the expected row highlighted, the rows Training and Challenges show their
  own label and help text; the Training page (plate TRAINING) shows 14 different ranges and no 15th; quit and the end of a range lead to the MAIN MENU (stock exe), from there Training opens again; the Challenges
  page (plate CHALLENGES) shows 8 different missions and no 9th; the range started, was played and ended ("TRE end"); no STOP / guest fault / K2_DEAD_CALL.
training_ref/*.png: cut with --ref from flight TRN_3 (24.12) after a person looked at its pictures. --plant: the judge must catch every planted change of a good flight."""
import glob, os, re, sys
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__)); RD = os.path.join(HERE, 'training_ref')
PLATE, NAME, HELP, SHOT = (365, 112, 662, 142), (105, 448, 575, 472), (82, 578, 310, 618), (66, 164, 460, 428)
ROW = lambda i: (400, int(392 + 34.15 * (i - 5)), 695, int(417 + 34.15 * (i - 5)))
TRN, CHG = 5, 6
# step -> highlighted row of Single Player
ROWS = dict(row1_usc=1, row2_sja=2, row3_sal=3, row4_pw=4, row5_trn=5, trn_back=5, trn_back_park=5, again_trn=5, trn_ret_back=5, ret_park=5, row6_chg=6, chg_back=6, chg_back_park=6, row7_skirmish=7)
REFS = dict(P_training=('trn_open', PLATE), P_challenges=('chg_open', PLATE), L_training=('row5_trn', ROW(TRN)), L_challenges=('row6_chg', ROW(CHG)),
            H_training=('row5_trn', HELP), H_challenges=('row6_chg', HELP))
FAULT = re.compile(r'STOP:|guest fault|K2_DEAD_CALL')


def text(im, box):
    """the lettering of a crop: bright strokes against the smoothed surroundings (the film behind the menu moves)"""
    a = np.asarray(im.convert('L').crop(box)).astype(float); k = 9; p = np.pad(a, k // 2, mode='edge'); c = np.pad(p.cumsum(0).cumsum(1), ((1, 0), (1, 0)))
    return np.clip(a - (c[k:, k:] - c[:-k, k:] - c[k:, :-k] + c[:-k, :-k]) / k ** 2, 0, None)


def like(a, b):
    a, b = a - a.mean(), b - b.mean(); d = np.sqrt((a * a).sum() * (b * b).sum()); return float((a * b).sum() / d) if d else 0.0


def row_of(im):
    """the highlighted row of Single Player: the light frame lines above and below it"""
    a = np.asarray(im.convert('RGB')).astype(float); s = []
    for i in range(8):
        t = 234 + 34.15 * i; v = 0
        for y in (int(round(t - 16.5)), int(round(t + 15))):
            v += max(a[q, 372:425].mean() - (a[q - 3, 372:425].mean() + a[q + 3, 372:425].mean()) / 2 for q in range(y - 2, y + 3))
        s.append(v / 2)
    return int(np.argmax(s))


def load(look):
    return {re.sub(r'^\d+_', '', os.path.basename(f)[:-4]): Image.open(f).convert('RGB') for f in sorted(glob.glob(look + '/*.png'))}


def judge(P, pages, guest, engine):
    why = []; R = {k: text(Image.open('%s/%s.png' % (RD, k)), None) for k in REFS}
    def is_(step, ref, box):
        if step not in P: why.append(step + ': no picture'); return
        v = like(text(P[step], box), R[ref])
        if v < 0.7: why.append('%s: %s not seen (%.2f)' % (step, ref, v))
    l = [x for x in pages.splitlines() if x.startswith('PAGES')]
    if not l: why.append('the steps did not run to the end')
    elif not l[0].startswith('PAGES PASS'): why.append(l[0][11:])
    for s, i in ROWS.items():
        if s not in P: why.append(s + ': no picture'); continue
        if row_of(P[s]) != i: why.append('%s: row %d highlighted, not %d' % (s, row_of(P[s]), i))
        if i in (TRN, CHG): n = 'training' if i == TRN else 'challenges'; is_(s, 'L_' + n, ROW(i)); is_(s, 'H_' + n, HELP)
    for key, n, ref in (('trn', 14, 'P_training'), ('chg', 8, 'P_challenges')):
        S = [key + '_open'] + ['%s_m%02d' % (key, i) for i in range(2, n + 1)]
        for s in S + [key + '_past_top']: is_(s, ref, PLATE)
        T = [text(P[s], NAME) for s in S if s in P]
        for i in range(len(T)):
            for j in range(i):
                if like(T[i], T[j]) > 0.95: why.append('%s and %s show the same mission name' % (S[j], S[i]))
        if S[-1] in P and key + '_past_top' in P and like(T[-1], text(P[key + '_past_top'], NAME)) < 0.95: why.append('%s: one more mission above the %dth' % (key, n))
    for s in ('trn_open2', 'end_open', 'trn_ret'): is_(s, 'P_training', PLATE)
    if 'trn_open' in P and 'trn_ret' in P and like(text(P['trn_ret'], NAME), text(P['trn_open'], NAME)) < 0.9: why.append('trn_ret: not the range just played is selected')
    if 'end_main' in P and 'quit_yes' in P: v = like(text(P['end_main'], PLATE), text(P['quit_yes'], PLATE)); why += ['end_main: not the main menu (%.2f)' % v] if v < 0.7 else []
    else: why.append('end_main or quit_yes: no picture')
    m = re.search(r'TRE end of the range[^\r\n]*', engine)
    if not m: why.append('no "TRE end" line: the range did not end by itself')
    why += [x.strip()[:160] for x in guest.splitlines() if FAULT.search(x)][:3]
    if not guest: why.append('no guest64.log')
    return why


def files(a):
    r = lambda f: open(f, encoding='utf-8', errors='replace').read() if os.path.exists(f) else ''
    return load(a[1]), r(a[2]), r(a[0] + '/guest64.log'), r(a[0] + '/engine.log')


def plants(P, pages, g, e):
    w = lambda **k: {**P, **{a: P[b] for a, b in k.items()}}
    yield 'BACK selects Post-War instead of Training', w(trn_back_park='row4_pw'), pages, g, e
    yield 'the row Training shows the Challenges help', {**P, 'row5_trn': mix(P['row5_trn'], P['row6_chg'], HELP)}, pages, g, e
    yield 'the row Training has another label', {**P, 'row5_trn': mix(P['row5_trn'], P['row4_pw'], ROW(4), ROW(TRN))}, pages, g, e
    yield 'the Training row opens Challenges', w(trn_open='chg_open'), pages, g, e
    yield 'two ranges are the same', w(trn_m07='trn_m06'), pages, g, e
    yield 'only 13 ranges', w(trn_m14='trn_m13', trn_past_top='trn_m13'), pages, g, e
    yield 'only 7 challenges', w(chg_m08='chg_m07', chg_past_top='chg_m07'), pages, g, e
    yield 'a range in the Challenges list', w(chg_m03='trn_m03'), pages, g, e
    yield 'an ended range hangs in the mission', w(end_main='fight1'), pages, g, e
    yield 'after an ended range Training opens Challenges', w(trn_ret='chg_open'), pages, g, e
    yield 'BACK after the range selects Challenges', w(ret_park='chg_back_park'), pages, g, e
    yield 'a picture is missing', {k: v for k, v in P.items() if k != 'trn_m09'}, pages, g, e
    yield 'a title plate failed', P, pages.replace('PAGES PASS', 'PAGES FAIL'), g, e
    yield 'a STOP line', P, pages, g + '\nSTOP: 005966F0 planted', e
    yield 'the range never ended', P, pages, g, e.replace('TRE end', 'TRE xxx')


def mix(a, b, box, to=None):
    a = a.copy(); a.paste(b.crop(box), (to or box)[:2]); return a


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['--ref']:
        os.makedirs(RD, exist_ok=True); P = load(a[1])
        for k, (s, box) in REFS.items(): P[s].crop(box).save('%s/%s.png' % (RD, k))
        print('references cut:', ' '.join(REFS)); sys.exit(0)
    if a[:1] == ['--plant']:
        F = files(a[1:]); why = judge(*F); print('good flight:', '; '.join(why) or 'passes'); miss = 0
        for n, *x in plants(*F): w = [y for y in judge(*x) if y not in why]; miss += not w; print('  %-45s %s' % (n, 'caught: ' + w[0][:110] if w else 'NOT CAUGHT'))
        print('TRAINING_JUDGE plants', 'FAIL' if miss or why else 'all caught'); sys.exit(bool(miss or why))
    if len(a) != 3: print(__doc__); sys.exit(2)
    why = judge(*files(a)); print('TRAINING', 'FAIL' if why else 'PASS', os.path.basename(a[0].rstrip('/\\')), '|', '; '.join(why) or '14 ranges, 8 challenges, rows and help texts right; quit and an ended range lead to the main menu (as the stock exe)'); sys.exit(bool(why))
