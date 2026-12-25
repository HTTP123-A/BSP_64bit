"""rt_fly_judge.py - judge of rt_fly_win.sh: the renderer's own log lines (bsp_r4lib.log), faults in guest64.log, frame times, picture sheet.

  python -B rt_fly_judge.py OUT_W4060_DIR TAG RUNS      last line RT WINDOWS FLIGHTS PASS | FAIL
  python -B rt_fly_judge.py --selftest                  the rules against made-up logs; each plant must be caught
"""
import glob, os, re, sys

FAULT = re.compile(r'\bSTOP\b|guest fault')
def judge(kind, lib, guest):   # -> list of what is wrong
    bad = []; need = lambda rx, what: re.search(rx, lib) or bad.append('no line: ' + what)
    count = lambda rx: len(re.findall(rx, lib))
    if not lib: return ['no bsp_r4lib.log']
    if not guest: bad.append('no guest64.log')
    if FAULT.search(guest): bad.append('fault: ' + FAULT.search(guest)[0])
    if 'MISSION RESULT' not in guest: bad.append('mission did not end')
    need(r'RT probe: ', 'RT probe')
    if kind in ('off', 'on') and not re.search(r'RT probe: .*\(code 0\) -> available', lib): bad.append('probe does not say available')
    if kind == 'off' and re.search(r'RT on: |RT shadows on', lib): bad.append('RT runs with rt=0')
    if kind in ('on', 'lost'): need(r'RT shadows on: quality 1', 'RT shadows on: quality 1')
    if kind == 'on':
        per = re.findall(r'RT shadows: last 600 frames: GPU blas [\d.]+ \+ tlas [\d.]+ \+ trace ([\d.]+) ms.*?(\d+) instances', lib)
        if len(per) < 2: bad.append('fewer than 2 lines "RT shadows: last 600 frames"')
        elif not all(float(t) > 0 and int(n) > 0 for t, n in per[1:]): bad.append('no trace time or no instances')
        if re.search(r'RT D3D12 error|RT unavailable|RT setup failed|-> rt=off', lib): bad.append('RT gave up')
        if re.search(r'RT RACE CHECK FAIL|RT RACE CHECK: .*-> FAIL', lib): bad.append('race check')
    if kind == 'noext':
        if count(r'RT unavailable: .*lacks DXR 1\.1.*\(plant\) -> rt=off') != 1 or count('-> rt=off') != 1: bad.append('not exactly one line "RT unavailable: ... -> rt=off"')
        if re.search(r'RT shadows on', lib): bad.append('RT runs although the probe refused')
    if kind == 'lost' and (count(r'RT D3D12 error: plant .*-> rt=off') != 1 or count('-> rt=off') != 1): bad.append('not exactly one line "RT D3D12 error: plant ... -> rt=off"')
    return bad

def rows(guest):   # (fps, ms) of the mission between 43 and 99 s
    out = []
    for l in guest.splitlines():
        m = re.search(r'ring: frame \d+: ([\d.]+) frames a second, ([\d.]+) ms a frame.*mission clock ([\d.]+)', l)
        if m and 43 <= float(m[3]) <= 99: out.append((float(m[1]), float(m[2])))
    return out
read = lambda p: open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else ''

def sheet(root, tag, path):
    try: from PIL import Image
    except ImportError: print('no picture sheet: PIL missing'); return
    lines = []
    for name in ('1080_off_1', '1080_on_1', '1440_off_1', '1440_on_1', '1080_lost_1'):
        lines.append([Image.open(f).convert('RGB').resize((640, 360)) for f in sorted(glob.glob('%s/RTW_%s_%s/shots/*.png' % (root, tag, name)))[:3]])
    if not any(lines): print('no pictures'); return
    im = Image.new('RGB', (640 * 3, 360 * len(lines)))
    for y, l in enumerate(lines):
        for x, p in enumerate(l): im.paste(p, (640 * x, 360 * y))
    im.save(path); print('sheet (rows: 1080 off, 1080 on, 1440 off, 1440 on, device lost): ' + path)

def main(root, tag, runs):
    fail = 0; ms = {}
    for name in ['%s_%s_%d' % (res, k, r) for r in range(1, runs + 1) for res in ('1080', '1440') for k in ('off', 'on')] + ['1080_noext_1', '1080_lost_1']:
        d = '%s/RTW_%s_%s' % (root, tag, name); res, kind, _ = name.split('_'); guest = read(d + '/guest64.log')
        bad = judge(kind, read(d + '/analysis/bsp_r4lib.log'), guest); fail += bool(bad); r = rows(guest)
        if r: ms.setdefault((res, kind), []).append(sum(x[1] for x in r) / len(r))
        print('%-14s %s%s' % (name, 'ok' if not bad else 'FAIL: ' + '; '.join(bad), '  %.2f ms a frame' % ms[(res, kind)][-1] if r else '  no frame times'))
    for res in ('1080', '1440'):
        a, b = ms.get((res, 'off')), ms.get((res, 'on'))
        if a and b: print('%s: off %.2f ms (%.0f fps), on %.2f ms (%.0f fps), RT costs %+.2f ms; runs off %s on %s' % (res, sum(a) / len(a), 1000 * len(a) / sum(a), sum(b) / len(b), 1000 * len(b) / sum(b),
                          sum(b) / len(b) - sum(a) / len(a), ' '.join('%.2f' % x for x in a), ' '.join('%.2f' % x for x in b)))
        else: fail += 1; print(res + ': no frame times to compare')
    sheet(root, tag, '%s/RTW_%s_sheet.png' % (root, tag))
    print('RT WINDOWS FLIGHTS ' + ('FAIL (%d)' % fail if fail else 'PASS')); return 1 if fail else 0

def selftest():
    P = 'RT probe: RTX 4060 (code 0) -> available\n'; ON = 'log RT on: shadows, quality 1\nRT shadows on: quality 1 + temporal\n'; G = 'MISSION RESULT 1\n'
    PER = 'RT shadows: last 600 frames: GPU blas 0.010 + tlas 0.030 + trace 0.560 ms, CPU 0.2 ms a frame (x), 900 instances, 80 meshes\nRT RACE CHECK: 600 traces checked, 0 with a list of another frame or records not processed -> ok\n'
    NO = 'RT unavailable: RTX 4060: GPU/driver lacks DXR 1.1 (tier 0.0) (plant) -> rt=off\n'; LOST = 'RT D3D12 error: plant (hr 0x887A0005, device removed reason 0x00000000) -> rt=off\n'
    good = [('off', P, G), ('on', P + ON + PER * 3, G), ('noext', 'RT probe: x (code 8) -> unavailable\n' + NO, G), ('lost', P + ON + LOST, G)]
    plants = [('off', P + ON, G), ('off', P.replace('code 0', 'code 7'), G), ('on', P + ON + PER, G), ('on', P + ON + PER * 3 + LOST, G), ('on', P + ON + PER.replace('900 inst', '0 inst') * 3, G),
              ('on', P + ON + PER.replace('-> ok', '-> FAIL') * 3, G), ('on', P + ON + PER * 3, G + 'guest fault at 0'), ('on', P + ON + PER * 3, ''), ('on', '', G),
              ('noext', P + NO * 2, G), ('noext', P + NO + ON, G), ('lost', P + ON, G), ('lost', P + ON + LOST * 2, G)]
    fail = 0
    for k, l, g in good: b = judge(k, l, g); fail += bool(b); print('good %s: %s' % (k, b or 'ok'))
    for n, (k, l, g) in enumerate(plants, 1): b = judge(k, l, g); fail += not b; print('plant %d (%s): %s' % (n, k, 'caught: ' + b[0] if b else 'MISSED'))
    print('rt_fly_judge selftest: ' + ('FAIL' if fail else 'ok')); return 1 if fail else 0

if __name__ == '__main__': sys.exit(selftest() if '--selftest' in sys.argv else main(sys.argv[1], sys.argv[2], int(sys.argv[3])))
