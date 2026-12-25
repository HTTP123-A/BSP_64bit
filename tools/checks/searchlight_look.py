# searchlight_look.py - the searchlight beam of the night lights pass (renderer host_dx11/night_light.hlsl), drawn on the GPU off screen on a made-up
# night scene (renderer/tests/night_light_gpu.cpp + night_light_scene.hlsl) and judged with the measures the flights use (win4060/flights/searchlight_judge.py).
# Owner 24.12 (Zao, IJN11): "foggy, the ship in front cannot be seen, coarse squares".
#   python -B tools/checks/searchlight_look.py [--pics DIR] [--no-cost]        exit 0 = the shader passes AND every plant is caught
# Judges: contrast (ship against the beam around it), lit (ship against no beam), detail (its own paint stays), veil (ceiling of the air's light),
#   burnt (six lamps on one ship do not add up to white), grain (no stripes / squares on the ship in the binoculars), steps / rough (border of the cone against the sky), thin (the beam from the side gets weaker with distance), cost (GPU ms of the pass against the
#   old one), header (night_light_ps.h is the compile of night_light.hlsl: Linux has no fxc and uses the header).
# Plants, each must fail its judge: old = the shader before 24.12 (tests/night_light_old.hlsl, additive): contrast, veil, grain, steps, rough, thin;
#   lit0 = no light on surfaces: lit; noceil = no ceiling and thick air: contrast, veil; white = flat white light on the ship: detail; even = air as thick far away as at the lamp: thin;
#   sum = no ceiling over the lamps: burnt; slow = 96 steps: cost; no flare, old pass 47 km from the world's middle: flare; stale = a header of other bytes: header.
import concurrent.futures as F, glob, hashlib, os, re, subprocess, sys, tempfile
import numpy as np
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [REPO + '/tools/build', REPO + '/tools/win4060/flights']
import toolchain, searchlight_judge as J
R = REPO + '/src/x64/renderer'; HL = R + '/src/host_dx11/night_light.hlsl'; HEAD = R + '/src/host_dx11/night_light_ps.h'; OLD = R + '/tests/night_light_old.hlsl'
W, H = 1920, 1080
SHADERS = {'new': (HL, []), 'old': (OLD, []), 'lit0': (HL, ['LIT_GAIN=0', 'LIT_ADD=0']), 'noceil': (HL, ['AIR_MAX=50', 'AIR_K=40']), 'even': (HL, ['AIR_POW=0', 'AIR_K=0.08']), 'white': (HL, ['LIT_GAIN=0', 'LIT_ADD=1.5']), 'sum': (HL, ['LIT_MAX=50'])}
MANY = 'new old sum'  # these also draw pose target with six lamps on the ship (job NAME_many), as the cruisers of IJN11 do
POSES = {'new': 'along bow side target plane glass far', 'old': 'along bow side target plane glass far', 'lit0': 'far', 'noceil': 'far', 'white': 'target', 'slow': 'far glass', 'even': 'side', 'sum': '', 'off': 'along bow side target plane glass far'}
THIN_MAX = 0.75          # the beam 600 m away from the lamp against 250 m, from the side
FLARE_MAX = 3            # of 255: a star shell drawn by the new pass against the old one
COST_MAX = 1.25          # x the old pass, sum over the poses: median of the rounds, each new pass against the old one drawn next to it (best times of different moments gave 1.14 .. 1.29 for the same shader, the card's clock moves; the rounds agree within 0.04)
ROUNDS = 7

def fxc(): return sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]
def run(cmd, **kw):
    r = subprocess.run(cmd, capture_output=True, **kw)
    if r.returncode: sys.exit('searchlight_look: %s\n%s' % (' '.join(cmd)[:200], (r.stdout + r.stderr).decode('mbcs', 'replace')[-2000:]))
    return r.stdout
def kept(out, inputs, make):
    """out made from these files / words is still there: nothing to compile (key = their contents)"""
    key = hashlib.sha256(b'|'.join(open(i, 'rb').read() if os.path.isfile(i) else i.encode() for i in inputs)).hexdigest()
    if not (os.path.exists(out) and os.path.exists(out + '.key') and open(out + '.key').read() == key): make(); open(out + '.key', 'w').write(key)
    return out
def compiled(src, entry, target, out, defs=(), head=False):
    return kept(out, [src, entry, target, *defs], lambda: run([fxc(), '/nologo', '/T', target, '/O3', '/E', entry] + [x for d in defs for x in ('/D', d)] + (['/Vn', 'g_psNightLight', '/Fh', out] if head else ['/Fo', out]) + [src]))
def code(path): return bytes(int(x) & 255 for x in re.findall(r'-?\d+', re.search(r'g_psNightLight\[\]\s*=\s*\{(.*?)\}', open(path).read(), re.S).group(1)))

def tools(tmp, exe):
    """what every picture check of this pass needs: the shaders of the scene, the fresh header, the program (jobs that may run at the same time)"""
    return [lambda: compiled(R + '/tests/night_light_scene.hlsl', 'VS_Full', 'vs_5_0', tmp + '/vs.cso'), lambda: compiled(R + '/tests/night_light_scene.hlsl', 'PS_Scene', 'ps_5_0', tmp + '/scene.cso'),
            lambda: compiled(HL, 'PS_NightLight', 'ps_5_0', tmp + '/fresh.h', head=True),
            lambda: kept(exe, [R + '/tests/night_light_gpu.cpp', R + '/src/host_dx11/night_light_packet.h'], lambda: run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++20', '/EHsc', '/W3', '/Fo' + tmp + '\\', '/Fe' + exe, R + '/tests/night_light_gpu.cpp', '/link', 'd3d11.lib'], env=toolchain.env()))]
def answers(out):
    """name -> (rgba, best ms, median ms) of what night_light_gpu wrote, and the device"""
    got = {}; at = out.index(b'\n') + 1; device = out[:at].decode().split()[-1]
    while at < len(out):
        end = out.index(b'\n', at); _, name, best, med, n = out[at:end].decode().split(); at = end + 1 + int(n)
        got[name] = (np.frombuffer(out[end + 1:at], np.uint8).reshape(-1, W, 4), float(best), float(med))
    return got, device
def draw(tmp, timed):
    """all shaders and the program at the same time, then every picture in one run: name -> (rgba, ms)"""
    exe = tmp + '/night_light_gpu.exe'
    jobs = tools(tmp, exe)
    jobs += [lambda k=k, v=v: compiled(v[0], 'PS_NightLight', 'ps_5_0', '%s/%s.cso' % (tmp, k), v[1]) for k, v in SHADERS.items()]
    with F.ThreadPoolExecutor(5) as pool: [f.result() for f in [pool.submit(j) for j in jobs]]
    lines = ''.join('%s_%s %s %s %s %d %d %d\n' % (k, p, 'none' if k == 'off' else '%s/%s.cso' % (tmp, 'new' if k == 'slow' else k), 'add' if k == 'old' else 'copy', p, k != 'off', 96 if k == 'slow' else 12, 40 if k == 'slow' and timed else 0) for k, ps in sorted(POSES.items()) for p in ps.split())
    lines += ''.join('%s_many %s/%s.cso %s target 6 12 0\n' % (k, tmp, k, 'add' if k == 'old' else 'copy') for k in MANY.split())
    # the star shells use the same pass: they must look as before. The old pass is right only in the world's middle (NEAR 1); 47 km out its light was speckled (plant far)
    lines += ''.join('%s %s/%s.cso %s target -1 12 0 0 1 %d\n' % (n, tmp, k, b, near) for n, k, b, near in (('new_flare', 'new', 'copy', 0), ('old_flare', 'old', 'add', 1), ('far_flare', 'old', 'add', 0)))
    lines += ''.join('%s_%s_%d %s/%s.cso %s %s 1 12 -40\n' % (k, p, i, tmp, k, 'add' if k == 'old' else 'copy', p) for i in range(ROUNDS if timed else 0) for p in POSES['new'].split() for k in ('new', 'old'))   # the time: the two passes in turns
    return answers(run([exe, str(W), str(H), tmp], input=lines.encode(), timeout=100))

def ship_masks(got, pose, half):
    """the middle of the enemy ship (the core of the beam), the sky and the sea close to it, cut out of the picture: (slices, ship, sky, sea)"""
    a = got['off_' + pose][0][..., 3]; ys, xs = np.where(a == 255); mid = (xs.min() + xs.max()) // 2
    cut = np.s_[max(ys.min() - 40, 0):ys.max() + 40, max(mid - half - 60, 0):mid + half + 60]; a = a[cut]; x = np.arange(W)[cut[1]]
    ship = (a == 255) & (np.abs(x - mid) < half); near = J.grow(ship, 30); return cut, ship, near & (a < 10), near & (a == 76)
def measures(got, k):
    """name -> value of shader k (what its poses allow)"""
    g = lambda s, p, cut=np.s_[:, :]: J.gray(got['%s_%s' % (s, p)][0][cut][..., :3].astype(np.float32)); v = {}; poses = POSES[k].split()
    if 'far' in poses:                                                    # through the whole beam at a ship at the end of its reach: where the old beam hid it
        cut, ship, sky, sea = ship_masks(got, 'far', 80); pic, off = g(k, 'far', cut), g('off', 'far', cut)
        v['contrast'] = J.contrast(pic, ship, sky); v['lit'] = J.lit(pic, off, ship, sky); v['veil'] = J.veil(pic, off, sky)
    if 'target' in poses:                                                 # close to the lit ship: its paint
        cut, ship, sky, sea = ship_masks(got, 'target', 120); v['detail'] = J.paint_kept(g(k, 'target', cut), g('off', 'target', cut), ship, sky)
    if k in MANY.split():                                                 # six lamps on one ship: not burnt white
        cut, ship, sky, sea = ship_masks(got, 'target', 120); v['burnt'] = J.burnt(got[k + '_many'][0][cut][..., :3], ship)
    if 'glass' in poses:                                                  # the ship in the binoculars: no stripes or squares the ship does not have
        cut, ship, sky, sea = ship_masks(got, 'glass', 150); v['grain'] = J.grain(g(k, 'glass', cut), g('off', 'glass', cut), ship)
    if 'plane' in poses:                                                  # the raised beam against the sky: its borders, near the lamp and at its end
        m = [J.border(g(k, 'plane', np.s_[y0:y1, x0:x1])) for x0, y0, x1, y1 in ACROSS]; v['steps'] = max(q[0] for q in m); v['rough'] = max(q[1] for q in m)
        if min(q[2] for q in m) < 0.03: v['steps'] = float('nan')         # no beam in the box: nothing was judged
    if 'side' in poses:
        c = lambda x: float(J.blur(np.maximum(g(k, 'side', np.s_[:THIN_ROWS, x - 12:x + 13]) - g('off', 'side', np.s_[:THIN_ROWS, x - 12:x + 13]), 0).mean(1, keepdims=True), 3).max())
        v['thin'] = c(THIN_X[1]) / max(c(THIN_X[0]), 1e-4)
    return v
ACROSS = [(800, 380, 1160, 480), (820, 480, 1100, 600), (800, 640, 1060, 760), (780, 800, 1000, 960)]   # pose plane: boxes across the beam
THIN_X, THIN_ROWS = (1500, 800), 560                                      # pose side: the lamp is on the right; rows above the lit strip of the sea

def pictures(got, folder):
    from PIL import Image
    os.makedirs(folder, exist_ok=True); names = 'far glass bow target plane side'.split(); sheet = Image.new('RGB', (3 * 640, len(names) * 360))
    for j, p in enumerate(names):
        for i, k in enumerate(('off', 'old', 'new')): sheet.paste(Image.fromarray(got['%s_%s' % (k, p)][0][..., :3].copy()).resize((640, 360)), (i * 640, j * 360))
    sheet.save(folder + '/searchlight_look.png'); print('pictures (no beam | old | new; %s): %s/searchlight_look.png' % (', '.join(names), folder))

def main():
    a = sys.argv[1:]; timed = '--no-cost' not in a; a = [x for x in a if x != '--no-cost']   # --no-cost: the build's own run, other programs use the card then
    if a and (a[0] != '--pics' or len(a) != 2): sys.exit('usage: searchlight_look.py [--pics DIR] [--no-cost]')
    tmp = REPO + '/out/searchlight_look'; os.makedirs(tmp, exist_ok=True); got, device = draw(tmp, timed); bad = []
    kinds = ('new', 'old', 'lit0', 'noceil', 'white', 'even', 'sum')
    with F.ThreadPoolExecutor(4) as pool: values = list(pool.map(lambda k: measures(got, k), kinds))
    for k, v in zip(kinds, values):
        failed, text = J.judge(v)
        if 'thin' in v: text += ', thin %.3f (max %.2f)' % (v['thin'], THIN_MAX); failed += ['thin'] if not v['thin'] <= THIN_MAX else []
        print('%-7s %s | fails: %s' % (k, text.lstrip(', '), ' '.join(failed) or 'none'))
        if k == 'new': bad += failed
        else: bad += ['plant %s not caught by %s' % (k, w) for w in MUST[k] if w not in failed]
    if timed:
        med = lambda x: float(np.median(list(x))); one = lambda k, p, i: got['%s_%s_%d' % (k, p, i)][1]; ps = POSES['new'].split()
        cost = {k: {p: med(one(k, p, i) for i in range(ROUNDS)) for p in ps} for k in ('new', 'old')}; ratio = [sum(one('new', p, i) for p in ps) / sum(one('old', p, i) for p in ps) for i in range(ROUNDS)]
        print('cost    %s %dx%d, GPU ms of the pass: new %s | old %s | mean %.2f / %.2f | ratio %.3f (max %.2f), rounds %.2f .. %.2f' % (device, W, H, ' '.join('%s %.2f' % q for q in cost['new'].items()), ' '.join('%s %.2f' % q for q in cost['old'].items()),
              sum(cost['new'].values()) / len(ps), sum(cost['old'].values()) / len(ps), med(ratio), COST_MAX, min(ratio), max(ratio)))
        slow = lambda new, old: not new <= COST_MAX * old
        if slow(med(ratio), 1): bad.append('cost')
        ps = POSES['slow'].split(); part = {'slow': sum(got['slow_' + p][1] for p in ps) / len(ps), 'old': sum(cost['old'][p] for p in ps) / len(ps)}
        print('slow    %.2f ms against %.2f' % (part['slow'], part['old']))
        if not slow(part['slow'], part['old']): bad.append('plant slow not caught by cost')
    fresh = code(tmp + '/fresh.h'); same = lambda b: b == fresh
    if not same(code(HEAD)): bad.append('header: night_light_ps.h is not the compile of night_light.hlsl (fxc /T ps_5_0 /O3 /E PS_NightLight /Vn g_psNightLight /Fh)')
    if same(open(tmp + '/old.cso', 'rb').read()): bad.append('plant stale header not caught')
    print('header  night_light_ps.h %s, %d bytes' % ('is the compile of night_light.hlsl' if same(code(HEAD)) else 'IS STALE', len(fresh)))
    pix = lambda n: got[n][0][..., :3].astype(np.float32); flare, none, far = (float(np.percentile(np.abs(pix(n) - pix('old_flare')).max(-1), 99)) for n in ('new_flare', 'off_target', 'far_flare'))
    print('flare   new against old: 99 %% of the pixels within %.0f / 255 (max %d); plants, no flare: %.0f, the old pass 47 km out: %.0f' % (flare, FLARE_MAX, none, far))
    if flare > FLARE_MAX: bad.append('flare')
    bad += ['plant %s not caught by flare' % n for n, x in (('no flare', none), ('old pass 47 km out', far)) if x <= FLARE_MAX]
    if a: pictures(got, a[1])
    print('SEARCHLIGHT_LOOK %s' % ('FAIL: ' + '; '.join(bad) if bad else 'PASS, %s' % ('10/10 plants caught' if timed else '9/9 plants caught, time not judged'))); return 1 if bad else 0
MUST = {'old': ['burnt', 'contrast', 'veil', 'grain', 'steps', 'rough', 'thin'], 'lit0': ['lit'], 'noceil': ['contrast', 'veil'], 'white': ['detail'], 'even': ['thin'], 'sum': ['burnt']}
if __name__ == '__main__': sys.exit(main())
