"""Hitches of one session by cause, from the host log's 'hitch: frame' lines (auto-test 13/12, coordinator's request).
shader = shader creation is >= 40 % of the frame; host opN = the host's own work is >= 50 %, with its largest op; game = the host was waiting (game side).
python hitches.py bsp_r4host.log [HH:MM:SS from] [to]"""
import re, sys, collections
RX = re.compile(r'\[(\d\d:\d\d:\d\d)[\d.]*\] hitch: frame (\d+) ([\d.]+) ms \(game frame \d+\) create ([\d.]+) ms \(shaders (\d+)[^)]*\) cpu ([\d.]+) ms(?: top (op\d+) ([\d.]+))?')
def parse(text, t0='00:00:00', t1='24:00:00'):
    i = text.rfind('hitch: host lines for frames')   # only the last start of the host in this log
    out = []
    for m in RX.finditer(text[max(i, 0):]):
        t, fr, ms, cr, sh, cpu, op, _ = m.groups(); ms, cr, cpu = float(ms), float(cr), float(cpu)
        if t0 <= t < t1: out.append((t, int(fr), ms, 'shader' if cr >= .4 * ms else f'host {op}' if cpu >= .5 * ms else 'game', cr, int(sh), cpu))
    return out
def lines(text, t0='00:00:00', t1='24:00:00'):
    R = parse(text, t0, t1)
    if not R: return ['- hitches: none in the host log']
    lim = re.findall(r'hitch: host lines for frames >= (\d+) ms', text); C = collections.Counter(r[3] for r in R)
    L = [f'- hitches (frames >= {lim[-1] if lim else "?"} ms): {len(R)} -> ' + ', '.join(f'{k} {n} ({sum(r[2] for r in R if r[3] == k):.0f} ms, worst {max(r[2] for r in R if r[3] == k):.0f})' for k, n in C.most_common()) + f'; shader creation {sum(r[4] for r in R):.0f} ms in {sum(r[5] for r in R)} shaders', '', '## Hitches per minute (shader / host / game)', '']
    M = collections.OrderedDict()
    for r in R: M.setdefault(r[0][:5], collections.Counter())[r[3].split()[0]] += 1
    L += [f'    {k}  {c["shader"]} / {c["host"]} / {c["game"]}' for k, c in M.items()]
    return L + ['', '## Ten longest', ''] + [f'    {r[0]} {r[2]:.0f} ms {r[3]} (create {r[4]:.0f} ms, {r[5]} shaders; host cpu {r[6]:.0f} ms)' for r in sorted(R, key=lambda r: -r[2])[:10]]
if __name__ == '__main__': print('\n'.join(lines(open(sys.argv[1], errors='replace').read(), *sys.argv[2:4])))
