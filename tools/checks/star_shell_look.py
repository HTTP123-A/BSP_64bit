# star_shell_look.py - how bright a night gets under N star shells (renderer host_dx11/night_light.hlsl, night_light_packet.h flareExposure), drawn on the GPU off screen on the made-up
# night of searchlight_look.py (night_light_gpu.cpp + night_light_scene.hlsl) and measured. Flights of 24.12 (IJN37): with many shells up the picture burnt out to
# grey with white hulls, because every flare added its whole light to the finished picture. Now the eye closes: night_light_packet.h flareExposure.
#   python -B tools/checks/star_shell_look.py [--pics DIR]        exit 0 = the shader passes AND every plant is caught. Needs Windows (fxc, D3D11); Linux uses the same bytes
# Judges, per pose (the player's camera; close to the lit ship) with 1, 2, 4, 8 shells against none and one:
#   one      one shell looks as it did (the shader before, night_light_old.hlsl): 99 % of the pixels within ONE_MAX / 255; and it lights the ship (LIT_MIN x)
#   mean     the mean of the picture rises by at most MEAN_MAX x what one shell adds
#   veil     the darkest tenth of the picture (night sky and sea, percentile 10) rises by at most VEIL_MAX of the range 0..1: no grey sheet
#   ship     the ship stands out against the sea around it as well as under one shell (SHIP_MIN x that contrast)
#   hull     the ship's bright paint (percentile 95) stays below HULL_MAX: not white
#   more     eight shells are not darker than one
# Plants: open = the eye stays open (as before): mean, veil, hull, ship; none = no light of a flare: one.
import concurrent.futures as F, os, sys
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import searchlight_look as S
J = S.J
KINDS = {'new': (S.HL, 0), 'open': (S.HL, 1), 'none': (S.HL, 0), 'old': (S.OLD, 1)}   # shader, OPEN of night_light_gpu
MUST = {'open': ['mean', 'veil', 'hull', 'ship'], 'none': ['one']}
POSES, COUNTS = ('bow', 'target'), (1, 2, 4, 8)
ONE_MAX, LIT_MIN, MEAN_MAX, VEIL_MAX, HULL_MAX, SHIP_MIN = 3, 1.9, 4.0, 0.07, 0.60, 0.5

def draw(tmp):
    exe = tmp + '/night_light_gpu.exe'; jobs = S.tools(tmp, exe) + [lambda f=f, o=o: S.compiled(f, 'PS_NightLight', 'ps_5_0', '%s/shell_%s.cso' % (tmp, o)) for f, o in ((S.HL, 0), (S.OLD, 1))]
    with F.ThreadPoolExecutor(4) as pool: [f.result() for f in [pool.submit(j) for j in jobs]]
    lines = ''.join('off_%s none copy %s 0 12 0 0 1 1\n' % (p, p) for p in POSES)
    lines += ''.join('%s_%s_%d %s/shell_%d.cso %s %s %d 12 0 0 1 1 %d\n' % (k, p, n, tmp, f == S.OLD, 'add' if k == 'old' else 'copy', p, 0 if k == 'none' else -n, o) for k, (f, o) in KINDS.items() for p in POSES for n in COUNTS)
    return {name: v[0] for name, v in S.answers(S.run([exe, str(S.W), str(S.H), tmp], input=lines.encode(), timeout=100))[0].items()}
SITE = (S.R + '/src/host_dx11/bsp_r4host_night.inl', ['nl::flareExposure(g_lights, n)', '* (l.kind ? 1.f : exposure)'])
def sites(text): return ['the pass does not ask: ' + w for w in SITE[1] if w not in text]
def judge(got, k):
    """(failed judges, text) of shader k"""
    fails, text = set(), []
    for p in POSES:
        pic = lambda name: J.gray(got[name][..., :3].astype(np.float32)); off = pic('off_' + p); ship = got['off_' + p][..., 3] == 255; one = pic('%s_%s_1' % (k, p))
        shift = float(np.percentile(np.abs(got['%s_%s_1' % (k, p)][..., :3].astype(np.float32) - got['old_%s_1' % p][..., :3]).max(-1), 99)); lit = float(one[ship].mean() / max(off[ship].mean(), 1e-4))
        if shift > ONE_MAX or lit < LIT_MIN: fails.add('one')
        ring = J.grow(ship, 25) & (got['off_' + p][..., 3] == 76); stands = lambda x: abs(float(x[ship].mean() - x[ring].mean())) / float(x[ship].mean() + x[ring].mean()); row = []
        for n in COUNTS:
            now = pic('%s_%s_%d' % (k, p, n)); mean = float((now.mean() - off.mean()) / max(one.mean() - off.mean(), 1e-5)); veil = float(np.percentile(now, 10) - np.percentile(off, 10)); hull = float(np.percentile(now[ship], 95))
            row.append('%d: mean %.3f (x %.2f) p10 +%.3f hull p95 %.2f ship/sea %.2f' % (n, now.mean(), mean, veil, hull, stands(now)))
            fails |= {w for w, bad in (('mean', mean > MEAN_MAX), ('veil', veil > VEIL_MAX), ('hull', hull > HULL_MAX), ('more', mean < 0.99), ('ship', stands(now) < SHIP_MIN * stands(one))) if bad}
        text.append('  %-6s one shell: %.0f / 255 from before, ship x %.1f | none: mean %.3f | %s' % (p, shift, lit, off.mean(), ' | '.join(row)))
    return fails, '\n'.join(text)
def main():
    a = sys.argv[1:]
    if a and (a[0] != '--pics' or len(a) != 2): sys.exit('usage: star_shell_look.py [--pics DIR]')
    tmp = S.REPO + '/out/star_shell_look'; os.makedirs(tmp, exist_ok=True); got = draw(tmp); inl = open(SITE[0], encoding='utf-8').read(); bad = sites(inl) + ['plant not caught: ' + w for w in SITE[1] if not sites(inl.replace(w, ''))]
    for k in KINDS:
        if k == 'old': continue
        fails, text = judge(got, k); print('%-6s fails: %s\n%s' % (k, ' '.join(sorted(fails)) or 'none', text))
        bad += sorted(fails) if k == 'new' else ['plant %s not caught by %s' % (k, w) for w in MUST[k] if w not in fails]
    if a:
        from PIL import Image
        os.makedirs(a[1], exist_ok=True); sheet = Image.new('RGB', (4 * 640, len(POSES) * 2 * 360))
        for j, p in enumerate(POSES):
            for i, n in enumerate(COUNTS):
                for r, k in enumerate(('old', 'new')): sheet.paste(Image.fromarray(got['%s_%s_%d' % (k, p, n)][..., :3].copy()).resize((640, 360)), (i * 640, (2 * j + r) * 360))
        sheet.save(a[1] + '/star_shell_look.png'); print('pictures (1, 2, 4, 8 shells; rows: before, now): %s/star_shell_look.png' % a[1])
    print('STAR_SHELL_LOOK %s' % ('FAIL: ' + '; '.join(bad) if bad else 'PASS, %d plants caught' % (len(MUST) + len(SITE[1])))); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
