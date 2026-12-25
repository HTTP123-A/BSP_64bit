# ammo_judge.py ON DBG OFF [--models M] | --plant ON DBG OFF     the judge of the hull decal ammo flight (HD_AMMO.sh, ammo_tail.lua); the same on Windows and Linux.
# A run folder holds guest64.log (damage model lines, Linux: the Lua lines too), engine.log (Windows: the Lua lines), bsp_r4host.log, shots/frame_N_clockC.png (C = game time x 10).
# The lines 'damage model: <t> t <name> ... <kind> <mm> mm' and 'damage model: torpedo <kg> kg on <t> t <name>' say who was hit by what.
#  1 hits    ON and DBG: Takao by >= 3 AP / APHE shells, Mogami by >= 3 HE / SAP shells (the same scorch; >= 1 HE) and no AP, Tone by >= 1 torpedo and fewer shells
#  0 names   Windows: hidden_run.txt and VERDICT.txt name this flight (plant: another name)
#  2 game    ON and DBG: 'hull decals: on' + 'first record', OFF: 'hull decals: off' and no record; no STOP / guest fault / Lua or HDA error, all views reached (all three)
#  3 drawn   renderer summary: ON and DBG >= 3 ships with marks, 0 bad packets, 0 refused targets, > 0 decal draws, body -> hull offset max < 12 m; OFF none;
#           ON: soot streaks grew over a burning ship (>= 1 of >= 2 m; a renderer before 24.12 evening does not log them: said, not failed)
#  4 rims    DBG: every target has >= 2 view pictures with >= RIM magenta pixels (tone-mapped: r and b 30 over g; measured 24.12: DBG 30-9110, ON and OFF 0); ON and OFF none
#  5 dark    DBG: a mark is dark inside its own rim: >= 2 pictures of every target have a mark (>= 1200 px box) whose middle is <= 0.8 x as bright as
#             the plate around it, or >= 6 % of it is black, below 18 (many torpedo rims overlap; 24.12: the old fault 0 %, the tears 7-40 %) (24.12: whole-picture counts ON against OFF had taken a burnt superstructure for a torpedo tear; the program of
#             TRAIN3 has rims at the torpedo's place and nothing dark inside: 161 against 116)
#  6 ghost   ON against OFF: no see-through ghost ship (B20): the median pale share and brightness of the target views as OFF's (gates of hd_ghost_judge.py)
# --plant: OFF in the place of ON, OFF in the place of DBG and ON in the place of DBG must each FAIL a check that ON DBG OFF passes.
import glob, os, re, statistics, sys
import numpy as np
from PIL import Image
RIM = 60; TARGETS = {'AP': 'Takao', 'HE': 'Mogami', 'TORP': 'Tone'}   # as the damage model names them
def text(d, *names):
    out = ''
    for n in names:
        for p in (os.path.join(d, n), os.path.join(d, 'logs', n), os.path.join(d, 'run', n)):
            if os.path.exists(p): out += open(p, errors='replace').read(); break
    return out
class Run:
    def __init__(s, d):
        s.d = d; s.o = text(d, 'd3d9.ini', 'bsp_ultra.ini'); s.g = text(d, 'guest64.log', 'bsp_ultra.log'); s.e = text(d, 'engine.log'); s.r = text(d, 'bsp_r4host.log') + text(d, 'out.txt')
        s.name = os.path.basename(os.path.normpath(d)); h = text(d, 'hidden_run.txt'); m = re.search(r' run (\S+) pkg ', h); v = re.search(r'(?:PASS|FAIL|INCONCLUSIVE) (\S+) ?:', text(d, 'VERDICT.txt'))
        s.names = [x[1] for x in (m, v) if x] if h else None   # Windows: whose results these are (24.12: the kit handed two flights each other's tar)
        lua = s.e + '\n' + s.g; s.views = {}
        for m in re.finditer(r'HDA t ([0-9.]+) view (\w+) (\w+) (.*?) hp', lua): s.views[(m[2], m[3])] = float(m[1])
        s.done = 'HDA done' in lua; s.errors = sorted(set(re.findall(r'HDA ERROR[^\n]*|HDA t [^\n]* ERROR [^\n]*|[Ll]ua error[^\n]*|LUA ERR[^\n]*', lua)))[:4]
        s.faults = sorted(set(re.findall(r'STOP:[^\n]*|guest fault[^\n]*', s.g + s.r)))[:3]
        s.shots = sorted((int(m[1]) / 10.0, p) for p in glob.glob(os.path.join(d, 'shots', '*.*')) for m in [re.search(r'clock(\d+)\.(?:png|jpg)$', p)] if m)
        s.hits = {}
        for m in re.finditer(r'damage model: [0-9.]+ t (\S+) .*?, (APHE|AP|SAP|HE) ([0-9.]+) mm', s.g): s.hits.setdefault(m[1], []).append(m[2])
        for m in re.finditer(r'damage model: torpedo [0-9.]+ kg on [0-9.]+ t (\w+)', s.g): s.hits.setdefault(m[1], []).append('TORP')
        s.mem = {}
    def pics(s, tag, what=None, skip=1.2, last=4.8):      # the pictures of a view: after the camera has settled, before the next one
        return [p for (t, w), at in s.views.items() if t == tag and w != 'attack' and (what is None or w in what) for c, p in s.shots if at + skip <= c <= at + last]
    def im(s, p):
        if p not in s.mem:
            x = np.asarray(Image.open(p).convert('RGB'), dtype=np.int16); h, w = x.shape[:2]; x = x[int(h * .2):int(h * .8), int(w * .1):int(w * .9)]
            r, g, b = x[..., 0], x[..., 1], x[..., 2]; m = np.minimum(r, b)
            s.mem[p] = dict(rim=int(((m > 70) & (m - g > 30) & (abs(r - b) < 60)).sum()), dark=int((x.max(axis=2) < 30).sum()), lum=float(np.median(x.mean(axis=2))), ghost=float(((g > 140) & (b > 140) & (b >= r + 12)).mean()))
        return s.mem[p]
def blobs(m, b=4):      # boxes of the connected rims of a mask, in blocks of b px (gaps of one block are joined)
    H, W = m.shape[0] // b * b, m.shape[1] // b * b; g = m[:H, :W].reshape(H // b, b, W // b, b).any(axis=(1, 3)); left = set(zip(*map(list, np.nonzero(g)))); out = []
    while left:
        st = [left.pop()]; P = list(st)
        while st:
            y, x = st.pop()
            for q in [(i, j) for i in range(y - 2, y + 3) for j in range(x - 2, x + 3)]:
                if q in left: left.discard(q); st.append(q); P.append(q)
        ys, xs = [p[0] for p in P], [p[1] for p in P]
        if len(P) >= 6: out.append((min(ys) * b, (max(ys) + 1) * b, min(xs) * b, (max(xs) + 1) * b))
    return out
def marks(p):           # (width, height, median brightness inside, around, share of black in the box) of every rim of a DBG picture; the sea and the rim itself left out
    x = np.asarray(Image.open(p).convert('RGB'), dtype=np.int16); r, g, b = x[..., 0], x[..., 1], x[..., 2]; m = np.minimum(r, b)
    rim = (m > 70) & (m - g > 30) & (abs(r - b) < 60); free = ~(b > r + 25) & ~rim; lum = x.mean(axis=2); res = []
    for y0, y1, x0, x1 in blobs(rim):
        h, w = y1 - y0, x1 - x0
        if w < 24 or h < 12: continue
        a, c = np.zeros(rim.shape, bool), np.zeros(rim.shape, bool); a[y0 + h // 4:y1 - (0 if h < 0.35 * w else h // 4), x0 + w // 4:x1 - w // 4] = True      # a flat arc = the upper half of a torpedo's rim
        c[max(0, y0 - h // 4):y1 + h // 4, max(0, x0 - w // 4):x1 + w // 4] = True; c[y0:y1, x0:x1] = False; a &= free; c &= free
        if a.sum() >= 60 and c.sum() >= 60: 
            k = free[y0:y1, x0:x1]; res.append((w, h, float(np.median(lum[a])), float(np.median(lum[c])), float((lum[y0:y1, x0:x1][k] < 18).mean())))
    return res
def judge(on, dbg, off, say=print):
    bad = []
    def need(ok, what): say(('ok    ' if ok else 'FAIL  ') + what); ok or bad.append(what)
    for lab, r in (('ON', on), ('DBG', dbg)):
        say('%s hits by ship: %s' % (lab, {t: {k: v.count(k) for k in sorted(set(v))} for t, v in r.hits.items()}))
        T = {tag: sum((v for t, v in r.hits.items() if t.lower().startswith(TARGETS[tag].lower())), []) for tag in TARGETS}
        need(sum(k in ('AP', 'APHE') for k in T['AP']) >= 3, lab + ' 1 Takao hit by >= 3 AP / APHE shells')
        need('HE' in T['HE'] and len(T['HE']) >= 3 and set(T['HE']) <= {'HE', 'SAP'}, lab + ' 1 Mogami hit by >= 3 HE / SAP shells and no AP')
        need(T['TORP'].count('TORP') >= 1 and T['TORP'].count('TORP') * 2 > len(T['TORP']), lab + ' 1 Tone hit by torpedoes, a stray shell at most')
        M = [(int(a), float(y), float(w)) for a, y, w in re.findall(r'hull decals: mark kind (\d+), .*? at \(\S+ (\S+) \S+\) .*?waterline y (\S+),', r.g)]; tp = [y - w for k, y, w in M if k == 3]
        if M: need(tp and all(-0.15 < d < 2 for d in tp), '%s 1 the torn plates start at the waterline: mark centres %s m above it (%d marks logged)' % (lab, ' '.join('%.1f' % d for d in tp), len(M)))
        else: say('--    %s 1 mark places: this program does not log them' % lab)
        need('hull decals: on' in r.g and 'hull decals: first record' in r.g, lab + ' 2 the game keeps and sends marks')
        m = re.search(r'hull decals: \d+ packets \((\d+) bad\).*?(\d+) ships / (\d+) decals at the end; (\d+) decal draws, \d+ beyond lod, (\d+) on a target.*?max ([0-9.]+) m', r.r)
        need(bool(m) and m[1] == '0' and int(m[2]) >= 3 and int(m[4]) > 0 and m[5] == '0', lab + ' 3 renderer: ' + (m[0][:170] if m else 'no summary line'))
        need(bool(m) and float(m[6]) < 12, lab + ' 3 body -> hull offset max %s m (gate 12)' % (m[6] if m else '?'))
    m = re.search(r'soot streaks at most (\d+) on a ship, longest ([0-9.]+) m', on.r)
    if m: need(int(m[1]) >= 1 and float(m[2]) >= 2, 'ON 3 soot over a burning ship: ' + m[0])
    else: say('--    ON 3 soot: this renderer does not log it')
    need(('hull decals: off' in off.g or 'hull_decals=0' in off.o) and 'hull decals: first record' not in off.g and not re.search(r'[1-9]\d* decal draws', off.r), 'OFF 2 no marks kept, sent or drawn')
    for lab, r in (('ON', on), ('DBG', dbg), ('OFF', off)):
        if r.names is not None: need(r.names == [r.name] * 2, '%s 0 the results are this flight\'s own: %s in folder %s' % (lab, r.names, r.name))
        need(r.done and not r.errors and not r.faults, '%s 2 all views, no error or fault %s %s' % (lab, r.errors, r.faults))
    for tag in TARGETS:
        n = {lab: sum(r.im(p)['rim'] >= RIM for p in r.pics(tag)) for lab, r in (('ON', on), ('DBG', dbg), ('OFF', off))}
        need(n['DBG'] >= 2 and n['ON'] == 0 and n['OFF'] == 0, '4 %s pictures with rims: DBG %d of %d (need 2), ON %d, OFF %d (need 0)' % (tag, n['DBG'], len(dbg.pics(tag)), n['ON'], n['OFF']))
        md = lambda q, k: statistics.median(f[k] for f in q)
        a, c = ([r.im(p) for p in r.pics(tag, ('beam', 'close', 'bow', 'late'))] for r in (on, off))      # not the wide view: half of it is drifting cloud
        if not a or not c: need(False, '5 %s: no pictures' % tag); continue
        q = [min([0.8 if k >= 0.06 and i > 0.8 * o else i / max(1.0, o) for w, h, i, o, k in marks(p) if w * h >= 1200] or [9.0]) for p in dbg.pics(tag)]; dk = sorted(x for x in q if x <= 0.8)
        need(len(dk) >= 2, '5 %s marks dark inside their rim: %d of %d pictures (need 2), darkest %.2f of the plate' % (tag, len(dk), len(q), min(q or [9.0])))
        need(abs(md(a, 'lum') - md(c, 'lum')) <= 14 and md(a, 'ghost') <= md(c, 'ghost') + 0.03, '6 %s no ghost: brightness %.0f / %.0f, pale share %.3f / %.3f' % (tag, md(a, 'lum'), md(c, 'lum'), md(a, 'ghost'), md(c, 'ghost')))
    return bad
if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if not x.startswith('--')]; on, dbg, off = (Run(x) for x in a[:3])
    if '--plant' in sys.argv:
        q = lambda *_: None; res = {'OFF as ON': judge(off, dbg, off, q), 'OFF as DBG': judge(on, off, off, q), 'ON as DBG': judge(on, on, off, q)}
        if on.names is not None: n = on.names; on.names = ['OTHER_FLIGHT'] * 2; res['swapped results'] = judge(on, dbg, off, q); on.names = n
        key = lambda b: re.sub(r'[-0-9.]+', '#', b)[:40]; real = {key(b) for b in judge(on, dbg, off, q)}; res = {k: [b for b in v if key(b) not in real] for k, v in res.items()}
        for k, v in res.items(): print('plant %s: %s' % (k, 'caught (%d checks): %s' % (len(v), v[0][:110]) if v else 'MISSED'))
        ok = all(res.values()); print('HD AMMO PLANTS CAUGHT' if ok else 'HD AMMO PLANT MISSED'); sys.exit(0 if ok else 1)
    bad = judge(on, dbg, off); print('HD AMMO PASS' if not bad else 'HD AMMO FAIL (%d): %s' % (len(bad), '; '.join(b[:90] for b in bad))); sys.exit(1 if bad else 0)
