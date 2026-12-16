# objcmp.py [N] : .text$mn bytes of the recompiled module objects (clean/obj) vs the same members of G25's clean.lib (dumpbin /summary). Read only, writes k3/oldobj.
import os, re, subprocess, sys, random
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(W)
env = dict(l.rstrip('\n').split('=', 1) for l in open('proto/env64.txt', errors='replace') if '=' in l); P = env[next(x for x in env if x.upper() == 'PATH')].split(';')
tool = lambda n: next(p + '\\' + n for p in P if os.path.exists(p + '\\' + n))
mem = [l.strip() for l in subprocess.run([tool('lib.exe'), '/nologo', '/list', 'clean\\clean.lib'], env=env, capture_output=True).stdout.decode('mbcs').split('\n') if l.strip()]
by = {os.path.basename(m).lower(): m for m in mem}
mods = [l.strip() for l in open('k3/modules_touched.txt') if l.strip() and l.strip() != 'k3_direct']
N = int(sys.argv[1]) if len(sys.argv) > 1 else len(mods); random.seed(1); mods = random.sample(mods, min(N, len(mods)))
os.makedirs('k3/oldobj', exist_ok=True)
def text(o):
    t = subprocess.run([tool('dumpbin.exe'), '/nologo', '/summary', o], env=env, capture_output=True).stdout.decode('mbcs')
    return sum(int(a, 16) for a, s in re.findall(r'^\s*([0-9A-F]+) (\.text\S*)\s*$', t, re.M))
tot = [0, 0]; rows = []
for n in mods:
    o = 'k3\\oldobj\\' + n + '.obj'
    if not os.path.exists(o): subprocess.run([tool('lib.exe'), '/nologo', '/EXTRACT:' + by[n.lower() + '.obj'], '/OUT:' + o, 'clean\\clean.lib'], env=env, capture_output=True)
    a, b = text(o), text('clean\\obj\\' + n + '.obj'); tot[0] += a; tot[1] += b; rows.append((b - a, n, a, b))
rows.sort()
print('modules %d: .text old %d new %d diff %+d' % (len(mods), tot[0], tot[1], tot[1] - tot[0]))
for r in rows[-8:] + rows[:3]: print('  %+7d %s %d -> %d' % r)
