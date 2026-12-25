# hd_ghost_judge.py ON_FLIGHT CONTROL_FLIGHT [--sheet OUT.png]   |   hd_ghost_judge.py --plant
# shipproof row 13 picture check for hull decals (renderer [v] hull_decals=1 + game [damage_fx] hull_decals=1). B20: every ship hit by a shell
# turned into a see-through white / cyan ghost (the decal pass leaked its depth-EQUAL / no-depth-write / RT0-multiply state into later draws).
# A flight dir = a w4060 result: logs/engine.log (or engine.log) with the sp_tail.lua camera lines 'SPC t <s> <role> <name> .. hp <0..1>', and
# shots/frame_N_clockC.png (C = game time x 10). Each SPC step on a ship already hit (hp < 1) holds the close camera on it for 8 s: its shots
# (t + 0.5 .. t + 8.5) are measured in the middle of the picture (x 20-80 %, y 30-75 %), where the ship is:
#   lum    the median brightness of those boxes; ghost = share of pale cyan / white pixels (G, B > 140, B >= R + 12: sea and foam through the hull)
#   rims   share of magenta pixels (R, B > 70, G < 0.45 min(R, B)): the decal boxes' rims of [v] hull_decals_dbg=2 -> the marks are drawn and
#          visible on the hull (stock pictures have none: 0 in every B20 shot); dark = share of near-black pixels (holes / soot), reported
# PASS = (1) the hit ships look like the control's (decals off): median lum within 14, each mean channel within 18, median ghost share at most
#        control + 0.03, at least 3 hit-ship frames on each side; and (2) marks visible: >= 3 hit-ship frames of ON with rims >= 0.0003 and the
#        control without (the ON flight runs with hull_decals_dbg=2; '--no-rims' skips (2) for a flight without it).
# --plant: the B20 ghost flights D:/BSP_work/shipproof/flights/SP_USN13c and d must FAIL (1) against SP_USN13e; e against itself must pass (1).
import glob, os, re, statistics, sys
import numpy as np
from PIL import Image, ImageDraw
SPC = re.compile(r'SPC t (\d+) (\w+) (\S+) .*? hp ([0-9.eE+-]+)')
def flight(d):
    log = next((p for p in (os.path.join(d, 'logs', 'engine.log'), os.path.join(d, 'engine.log')) if os.path.exists(p)), None)
    if not log: sys.exit('no engine.log in ' + d)
    steps = [(int(m[1]), m[2], m[3], float(m[4])) for m in SPC.finditer(open(log, errors='replace').read())]
    shots = sorted((int(re.search(r'clock(\d+)\.png$', p)[1]) / 10.0, p) for p in glob.glob(os.path.join(d, 'shots', 'frame_*_clock*.png')))
    return steps, shots
def measure(p):                                     # full resolution (a rim is 2-3 px wide in a 1024 x 768 shot): numpy
    im = Image.open(p).convert('RGB'); w, h = im.size
    x = np.asarray(im.crop((int(w * 0.2), int(h * 0.3), int(w * 0.8), int(h * 0.75))), dtype=np.int16); r, g, b = x[..., 0], x[..., 1], x[..., 2]
    return dict(r=float(r.mean()), g=float(g.mean()), b=float(b.mean()), lum=float(x.mean()), ghost=float(((g > 140) & (b > 140) & (b >= r + 12)).mean()),
                dark=float((x.max(axis=2) < 28).mean()), rim=float(((r > 70) & (b > 70) & (g < 0.45 * np.minimum(r, b))).mean()))
def hitFrames(d):
    steps, shots = flight(d)
    return [(t, name, hp, p, measure(p)) for t, role, name, hp in steps if hp < 0.999 for st, p in shots if t + 0.5 <= st < t + 8.5]
def judge(on, ctl, sheet=None, rims=True, quiet=False):
    a, c = hitFrames(on), hitFrames(ctl); why = []
    if len(a) < 3 or len(c) < 3: return ['too few hit-ship frames (on %d, control %d)' % (len(a), len(c))]
    med = lambda fr, k: statistics.median(f[4][k] for f in fr); mean = lambda fr, k: statistics.mean(f[4][k] for f in fr)
    if abs(med(a, 'lum') - med(c, 'lum')) > 14: why.append('median brightness %.0f vs control %.0f' % (med(a, 'lum'), med(c, 'lum')))
    for k in 'rgb':
        if abs(mean(a, k) - mean(c, k)) > 18: why.append('mean %s %.0f vs control %.0f' % (k.upper(), mean(a, k), mean(c, k)))
    if med(a, 'ghost') > med(c, 'ghost') + 0.03: why.append('median ghost share %.3f vs control %.3f' % (med(a, 'ghost'), med(c, 'ghost')))
    rimN = sum(1 for f in a if f[4]['rim'] >= 0.0003); rimC = sum(1 for f in c if f[4]['rim'] >= 0.0003)
    if rims and (rimN < 3 or rimC): why.append('marks: %d hit-ship frames with decal rims (need 3), control %d (need 0)' % (rimN, rimC))
    if not quiet:
        print('hit-ship frames: on %d, control %d' % (len(a), len(c)))
        for lab, fr in (('on     ', a), ('control', c)):
            print('%s median lum %.0f, mean RGB %.0f %.0f %.0f, median ghost %.3f, mean dark %.4f, frames with rims %d'
                  % (lab, med(fr, 'lum'), mean(fr, 'r'), mean(fr, 'g'), mean(fr, 'b'), med(fr, 'ghost'), mean(fr, 'dark'), sum(1 for f in fr if f[4]['rim'] >= 0.0003)))
        for t, nm, hp, p, m in sorted(a, key=lambda f: -f[4]['ghost'])[:3]: print('  most ghost-like ON frame: t %d %s hp %.2f ghost %.3f lum %.0f %s' % (t, nm, hp, m['ghost'], m['lum'], os.path.basename(p)))
    if sheet:
        pick = lambda fr: sorted(fr, key=lambda f: -f[4]['rim'])[:3] + [fr[i * len(fr) // 3] for i in range(3)]
        W, H = 480, 290; S = Image.new('RGB', (6 * W, 2 * H + 30), (20, 20, 20)); dr = ImageDraw.Draw(S)
        dr.text((8, 8), 'hull decals ghost check: %s vs control %s -> %s' % (os.path.basename(on.rstrip('/\\')), os.path.basename(ctl.rstrip('/\\')), 'PASS' if not why else 'FAIL: ' + '; '.join(why)), fill=(255, 255, 255))
        for ri, (lab, fr) in enumerate((('ON', pick(a)), ('CONTROL', pick(c)))):
            for ci, (t, nm, hp, p, m) in enumerate(fr[:6]):
                im = Image.open(p).convert('RGB'); im.thumbnail((W, H - 20)); x, y = ci * W, 30 + ri * H
                S.paste(im, (x, y + 18)); dr.text((x + 4, y + 3), '%s t%d %s hp %.2f lum %.0f ghost %.2f rims %.4f' % (lab, t, nm, hp, m['lum'], m['ghost'], m['rim']), fill=(255, 255, 0))
        S.save(sheet); print('sheet', sheet)
    return why
if __name__ == '__main__':
    if '--plant' in sys.argv:
        F = 'D:/BSP_work/shipproof/flights/'
        bad = [judge(F + x, F + 'SP_USN13e', rims=False, quiet=True) for x in ('SP_USN13c', 'SP_USN13d')]; ok = judge(F + 'SP_USN13e', F + 'SP_USN13e', rims=False, quiet=True)
        print('B20 ghost flights c, d vs control e:', ['FAIL (' + '; '.join(w) + ')' if w else 'PASS' for w in bad]); print('control e vs itself:', 'FAIL (' + '; '.join(ok) + ')' if ok else 'PASS')
        caught = all(bad) and not ok; print('HD GHOST PLANT CAUGHT' if caught else 'HD GHOST PLANT MISSED'); sys.exit(0 if caught else 1)
    args = sys.argv[1:]; sh = None
    if '--sheet' in args: i = args.index('--sheet'); sh = args[i + 1]; del args[i:i + 2]
    rims = '--no-rims' not in args; args = [x for x in args if not x.startswith('--')]
    why = judge(args[0], args[1], sh, rims)
    print('HD GHOST PASS' if not why else 'HD GHOST FAIL: ' + '; '.join(why)); sys.exit(0 if not why else 1)
