"""feat_common.py - what reef_judge / wake_judge / island_judge share: one run folder of a feature flight (feat_tail.lua), Linux or Windows.
Logs: any of RUN, RUN/run, RUN/logs (guest64.log, engine.log, bsp_r4lib.log | bsp_r4host.log | out.txt). Pictures: RUN/shots/*clockN.png (N = mission clock x 10).
Poses: the lines "FT pose K t T on ENTITY cam x y z tgt x y z" (feat_tail.lua). Settings asked: job.env (RENDER="k=v ..") in RUN, RUN/job."""
import glob, os, re, sys
import numpy as np
from PIL import Image

class Run:
    def __init__(self, d):
        self.dir = d; self.name = os.path.basename(os.path.normpath(d)); self.text = {}
        for n in ('guest64.log', 'engine.log', 'bsp_r4lib.log', 'bsp_r4host.log', 'out.txt'):
            for s in ('run', 'logs', ''):
                p = os.path.join(d, s, n)
                if os.path.exists(p): self.text[n] = open(p, encoding='utf-8', errors='replace').read(); break
        self.r4 = self.text.get('bsp_r4lib.log', '') + self.text.get('bsp_r4host.log', '') or self.text.get('out.txt', '');   # Windows: the renderer writes to out.txt
        self.text.pop('out.txt', None) if 'bsp_r4lib.log' in self.text else None; self.guest = self.text.get('guest64.log', ''); self.all = '\n'.join(self.text.values())
        env = ''.join(open(p).read() for p in (os.path.join(d, 'job.env'), os.path.join(d, 'job', 'job.env')) if os.path.exists(p))
        m = re.search(r'RENDER="([^"]*)"', env); self.asked = dict(kv.split('=', 1) for kv in m.group(1).split()) if m else {}
        self.shots = sorted((int(re.search(r'clock(\d+)', p).group(1)) / 10, p) for p in glob.glob(os.path.join(d, 'shots', '*clock*.png')))
        seen = {}
        for m in re.finditer(r'FT pose (\d+) t ([\d.]+) on (.+?) cam (\S+) (\S+) (\S+) tgt (\S+) (\S+) (\S+) at (\S+) (\S+) (\S+): true', self.all):
            seen[int(m.group(1))] = dict(t=float(m.group(2)), on=m.group(3), cam=tuple(float(m.group(i)) for i in (4, 5, 6)), tgt=tuple(float(m.group(i)) for i in (7, 8, 9)))
        self.poses = [seen[k] for k in sorted(seen)]
        for a, b in zip(self.poses, self.poses[1:] + [dict(t=1e9)]): a['end'] = b['t']
    def at(self, cam, on='nil', tol=2.0):
        """pictures (clock, path) of every pose with this camera, at least 0.8 s after the cut and before the next one"""
        out = []
        for p in self.poses:
            if p['on'] == on and max(abs(a - b) for a, b in zip(p['cam'], cam)) <= tol: out += [(t, f) for t, f in self.shots if p['t'] + 0.8 <= t <= p['end'] - 0.05]
        return out
    def base(self):
        """faults of the run itself; [] = clean"""
        w = []
        if 'MISSION loaded' not in self.all: w.append('mission not loaded')
        n = len(re.findall(r'lua error|LUA ERR|FT ERROR', self.all, re.I)); w += ['%d Lua errors' % n] if n else []
        n = len(re.findall(r'guest fault|STOP:', self.all)); w += ['%d guest fault / STOP lines' % n] if n else []
        if 'MISSION RESULT' not in self.all: w.append('no MISSION RESULT line (the flight did not reach its end)')
        return w

def rgb(path, reduce=1):
    im = Image.open(path).convert('RGB')
    if im.size != (1280, 720): im = im.resize((1280, 720), Image.BOX)       # the boxes below are in 1280 x 720
    return np.asarray(im.reduce(reduce) if reduce > 1 else im, np.float32)
def box(a, b): x0, y0, x1, y1 = b; return a[y0:y1, x0:x1].reshape(-1, 3)
def say(name, run, inc, bad, facts):
    v = 'INCONCLUSIVE' if inc else 'FAIL' if bad else 'PASS'
    print('%s %s %s | %s | %s' % (name, v, run.name, '; '.join(inc + bad) or 'all gates hold, 0 Lua errors, no fault, mission loaded', facts)); sys.exit({'PASS': 0, 'FAIL': 1}.get(v, 2))
