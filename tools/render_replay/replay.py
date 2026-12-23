"""render_replay (17/12 lane B): redraw recorded game frames offline with any renderer build, to judge a shader change under the game's
real light, fog, post-processing and blending before it goes into a build.

Input: a .bsptrace recorded in the game (tools/render_replay/capture.sh: [d3d9] record=..., the renderer's own trace = every resource,
shader, constant, texture upload and draw of N frames) and, optionally, the game's own PNGs of frames inside it (shot_clock=, frame_<N>_*.png).
The replay is renderer/replay/replay.exe (renderer=2): the recorded records go through the same ring into bsp_r4.dll, i.e. the very
renderer the game links in; nothing of the game runs. Pick a DLL per variant (old, new, fixed) and get the same frames from each.

  python replay.py run   --trace T --out D --frames 300,600 --variant v10=path\\bsp_r4.dll --variant off=path\\bsp_r4.dll|ocean_v5_wake=0 ... [--rate 60] [--opt k=v,...]
  python replay.py check --out D --game-dir G [--variant v11]   SSIM of the replay against the game's PNG of the same frame (>= 0.98 to trust)
  python replay.py sheet --out D --crops crops.json --sheet out.png [--title ...]   crops (bow, waterline, stern, trail...) side by side

Frames are counted from the start of the trace (0 = the first frame recorded). The game's PNG frame_<N> is ring frame N; the trace
header has the renderer's frame at the start, and `check` searches +-4 frames around it for the best match (the ring and renderer
counters can differ by a frame or two).
crops.json: {"<frame>": {"<name>": [x0, y0, x1, y1], ...}, ...}  (pixels of the full frame; any number of frames and crops).
"""
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import argparse, glob, json, os, re, shutil, struct, subprocess, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.normpath(os.path.join(HERE, '..', '..'))
REPLAY = os.path.join(TREE, 'src', 'x64', 'renderer', 'replay', 'replay.exe')
# the game's own renderer options (d3d9/ring.cpp start_lib OPT): a replay must use the same, plus what the variant adds
GAME_OPT = 'lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1,thin=2'


def header(trace):
    with open(trace, 'rb') as f:
        h = f.read(64)
    magic, ver, ring, hb, start, frames, w, hh = struct.unpack('<4sIIIIIII', h[:32])
    return dict(start=start, frames=frames, w=w, h=hh)


PLAYING = r'C:\BSP\Battlestation Pacifics\MOD\tools\autotest\helpers\playing.py'


def wait_owner():
    """the replay uses the graphics card: never while the owner plays on this PC (playing.py exit 1 = nobody plays)"""
    import time
    while os.path.exists(PLAYING) and subprocess.run([sys.executable, PLAYING], capture_output=True).returncode != 1:
        print('  the owner plays: waiting', flush=True); time.sleep(60)


def run(a):
    frames = sorted(int(x) for x in a.frames.split(','))
    opt = GAME_OPT + (',ocean_v5_wake_rate=%d' % a.rate if a.rate else '') + (',' + a.opt if a.opt else '')
    an = a.analysis
    for v in a.variant:
        name, dll = v.split('=', 1); dll, _, vopt = dll.partition('|')   # name=dll|k=v,k=v: options of this variant only (later keys win)
        d = os.path.join(a.out, name); os.makedirs(d, exist_ok=True)
        b = os.path.join(a.out, '_bin_' + name); shutil.rmtree(b, ignore_errors=True); os.makedirs(b)
        shutil.copy(REPLAY, b); shutil.copy(dll, os.path.join(b, 'bsp_r4.dll'))   # replay.exe writes its log and dumps beside itself
        args = [os.path.join(b, 'replay.exe'), 'file=' + a.trace, 'renderer=2', 'lib=' + os.path.join(b, 'bsp_r4.dll'), 'analysis=' + an,
                'frames=%d' % (frames[-1] + 2), 'shots=' + ','.join(map(str, frames)), 'shots_to=' + os.path.join(d, 'f'), 'options=' + opt + (',' + vopt if vopt else ''), 'hidden=1', 'sync=0']
        wait_owner()
        print(name, ' '.join(args[1:]), flush=True)
        r = subprocess.run(args, cwd=b, capture_output=True, text=True, errors='replace', timeout=3600)
        log = open(os.path.join(d, 'replay.txt'), 'w'); log.write(r.stdout + r.stderr); log.close()
        got = [f for f in frames if os.path.exists(os.path.join(d, 'f_%d.png' % f))]
        print('  %s: %d / %d frames, exit %d' % (name, len(got), len(frames), r.returncode), flush=True)
        for f in glob.glob(os.path.join(b, 'r4_dump', '*')): os.remove(f)


def grey(p, size=None):
    im = Image.open(p).convert('L')
    if size and im.size != size: im = im.resize(size, Image.BILINEAR)
    return np.asarray(im, np.float64)


def _blur(x, s=1.5):
    r = int(3 * s); k = np.exp(-0.5 * (np.arange(-r, r + 1) / s) ** 2); k /= k.sum()
    x = np.apply_along_axis(lambda v: np.convolve(v, k, 'same'), 0, x)
    return np.apply_along_axis(lambda v: np.convolve(v, k, 'same'), 1, x)


def ssim(a, b):
    """mean SSIM (Wang et al. 2004, Gaussian window 1.5, 8-bit), on a 2x reduced picture (speed)"""
    a = a[::2, ::2]; b = b[::2, ::2]
    c1, c2 = (0.01 * 255) ** 2, (0.03 * 255) ** 2
    ma, mb = _blur(a), _blur(b); va = _blur(a * a) - ma * ma; vb = _blur(b * b) - mb * mb; cab = _blur(a * b) - ma * mb
    m = ((2 * ma * mb + c1) * (2 * cab + c2)) / ((ma * ma + mb * mb + c1) * (va + vb + c2))
    return float(m[8:-8, 8:-8].mean())


def check(a):
    h = header(a.trace); out = []
    d = os.path.join(a.out, a.variant[0].split('=')[0])
    for p in sorted(glob.glob(os.path.join(a.game_dir, 'frame_*.png'))):
        n = int(re.match(r'frame_(\d+)', os.path.basename(p)).group(1)); k = n - h['start']
        cand = [(k + o, os.path.join(d, 'f_%d.png' % (k + o))) for o in range(-4, 5)]
        cand = [c for c in cand if os.path.exists(c[1])]
        if not cand: continue
        g = grey(p); best = max(((ssim(g, grey(q, (g.shape[1], g.shape[0]))), f) for f, q in cand))
        out.append((n, k, best[1], best[0])); print('game frame %d (trace %d): best replay frame %d, SSIM %.4f %s' % (n, k, best[1], best[0], 'OK' if best[0] >= 0.98 else 'LOW'), flush=True)
    if out: print('mean SSIM %.4f over %d frames' % (sum(x[3] for x in out) / len(out), len(out)))


def sheet(a):
    crops = json.load(open(a.crops)); names = [v.split('=')[0] for v in a.variant]
    if a.game_dir: names = ['game'] + names
    W = a.cell; rows = []
    try: font = ImageFont.truetype('arial.ttf', 18)
    except OSError: font = ImageFont.load_default()
    for fr, cs in crops.items():
        for cn, box in cs.items():
            row = []
            for n in names:
                p = os.path.join(a.game_dir, a.game_map[fr]) if n == 'game' else os.path.join(a.out, n, 'f_%s.png' % fr)
                im = Image.open(p).convert('RGB').crop(tuple(box)) if os.path.exists(p) else Image.new('RGB', (box[2] - box[0], box[3] - box[1]), (80, 0, 0))
                im = im.resize((W, int(W * im.size[1] / im.size[0])), Image.LANCZOS); row.append(im)
            rows.append(('%s  %s' % (fr, cn), row))
    hh = sum(max(i.size[1] for i in r) + 26 for _, r in rows) + 34
    S = Image.new('RGB', (W * len(names) + 8 * (len(names) - 1), hh), (24, 24, 24)); dr = ImageDraw.Draw(S)
    dr.text((6, 6), (a.title or '') + '   columns: ' + ' | '.join(names), fill=(255, 255, 255), font=font); y = 34
    for label, r in rows:
        dr.text((6, y + 2), label, fill=(230, 230, 120), font=font); y += 24
        for i, im in enumerate(r): S.paste(im, (i * (W + 8), y))
        y += max(i.size[1] for i in r) + 2
    S.save(a.sheet); print(a.sheet, S.size)


if __name__ == '__main__':
    p = argparse.ArgumentParser(); p.add_argument('cmd', choices=['run', 'check', 'sheet'])
    p.add_argument('--trace'); p.add_argument('--out', required=True); p.add_argument('--frames', default='')
    p.add_argument('--variant', action='append', default=[]); p.add_argument('--rate', type=int, default=0); p.add_argument('--opt', default='')
    p.add_argument('--analysis', default=_OPS + r'\agents\sub\autotrain\obj\trains\B1063\BSP64\bin\renderer\analysis')
    p.add_argument('--game-dir', default=''); p.add_argument('--crops'); p.add_argument('--sheet'); p.add_argument('--title', default=''); p.add_argument('--cell', type=int, default=420)
    p.add_argument('--game-map', type=json.loads, default={})
    a = p.parse_args(); {'run': run, 'check': check, 'sheet': sheet}[a.cmd](a)
