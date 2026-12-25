#!/usr/bin/env python3
"""aa_replay.py - what MSAA costs the GPU alone (lxmsaa 23.12, pctest): one recorded battle (.rec of clean/linux/trace_unpack.py) replayed with 1 / 2 / 4 / 8
samples by renderer/linux/replay_linux, as fast as the card goes. The game itself is limited by the CPU there (IJN11: 14 ms a frame, card 31 % busy, clocked
down), so its frame time says nothing about the card. Same frames every time; the order of the cases turns round each round.
  aa_replay.py unpack IN.bsptrace OUT.rec       a recording made on Linux (d3d9.ini record=, stored blocks; a Windows one needs clean/linux/trace_unpack.py)
  aa_replay.py prep IN.rec OUT.rec [FROM TO]    every surface that asks samples asks 8; the GPU profile runs over frames FROM..TO (default 100 .. last)
  aa_replay.py run OUT.rec REPLAY PKG DIR ROUNDS [CASES]    cases 1,fxaa,2,4,8 (default) -> table with spread; waits for other games on the card
GPU ms = share of the time the card is busy (nvidia-smi, every 0.2 s of a loop of AA_LOOPS x 160 frames, default 30) x ms a frame of the loop, brought to one clock
(x clock / AA_CLOCK, default 1950 MHz). The D3D11 stamps are not used for the total: they hold the waits for the CPU, which makes 6 ms a frame here.
"""
import os, re, statistics, struct, subprocess, sys, time
WRAP, FRAME_END, RESET, CREATE_TEX = 1, 2, 3, None
def ops(ipc):
    """op numbers from r4_ipc.h beside this tree"""
    t = open(ipc, encoding='latin1').read(); body = t[t.index('OP_WRAP = 1'):]; body = re.sub(r'//[^\n]*', '', body[:body.index('};')]); n = 0; out = {}
    for m in re.finditer(r'(OP_\w+)\s*(?:=\s*(0x[0-9A-Fa-f]+|\d+))?\s*(?:,|$)', body): n = int(m.group(2), 0) if m.group(2) else n + 1; out[m.group(1)] = n
    return out
def note(op, text):
    p = text.encode() + b'\0'; p += b'\0' * (-len(p) % 8); return struct.pack('<HHI', op, 0, 8 + len(p)) + p
def unpack(src, dst):
    with open(src, 'rb') as f, open(dst, 'wb') as o:
        head = f.read(64); assert head[:4] == b'BSPT', 'not a .bsptrace'; f.seek(struct.unpack_from('<I', head, 12)[0])
        while True:
            h = f.read(8)
            if len(h) < 8: break
            raw, packed = struct.unpack('<2I', h); assert not packed, 'a compressed block (recorded on Windows): use trace_unpack.py'; o.write(f.read(raw))
def prep(src, dst, a=100, b=0):
    O = ops(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'r4_ipc.h')); size = os.path.getsize(src); frames = resets = tex = 0
    with open(src, 'rb') as f:
        while f.tell() < size:
            h = f.read(8)
            if len(h) < 8: break
            op, _, n = struct.unpack('<HHI', h); f.seek(n - 8, 1); frames += op == O['OP_FRAME_END']
    b = b or frames - 2; k = 0
    with open(src, 'rb') as f, open(dst, 'wb') as o:
        while True:
            h = f.read(8)
            if len(h) < 8: break
            op, _, n = struct.unpack('<HHI', h); p = f.read(n - 8)
            if op == O['OP_RESET']: v = list(struct.unpack_from('<8I', p)); print('reset %ux%u, asked msaa %u' % (v[0], v[1], v[6])); v[6] = 8; p = struct.pack('<8I', *v) + p[32:]; resets += 1
            if op == O['OP_CREATE_TEX']:
                v = list(struct.unpack_from('<10I', p))
                if v[9] > 1: v[9] = 8; p = struct.pack('<10I', *v) + p[40:]; tex += 1
            o.write(h + p)
            if op == O['OP_FRAME_END']:
                k += 1
                if k == a: o.write(note(O['OP_NOTE'], 'gpuprof gpu.csv'))
                if k == b: o.write(note(O['OP_NOTE'], 'gpuprof end'))
    print('%d frames, %d resets, %d surfaces -> 8 samples, profile over frames %d .. %d' % (frames, resets, tex, a, b))
def others(): return subprocess.run(['pgrep', '-x', 'bsp_native'], capture_output=True).stdout.strip() != b''
def run(rec, exe, pkg, out, rounds, cases):
    opt = re.search(r'^    OPT="([^"]*)"', open(pkg + '/bsp.sh').read(), re.M).group(1); os.makedirs(out, exist_ok=True); rows = {c: [] for c in cases}; exe, pkg, rec = map(os.path.abspath, (exe, pkg, rec))
    for r in range(rounds):
        for c in (cases if r % 2 == 0 else cases[::-1]):
            for attempt in range(6):
                while others(): time.sleep(3)
                d = os.path.join(os.path.abspath(out), '%s_%d' % (c, r + 1)); os.makedirs(d, exist_ok=True); log = d + '/r4.log'
                if os.path.exists(log): os.remove(log)
                n = 1 if c in ('1', 'fxaa') else int(c)
                env = dict(os.environ, LD_LIBRARY_PATH=pkg + '/lib', BSP_SHADER_CACHE_DIR=pkg + '/shader_cache', VK_ICD_FILENAMES='/usr/share/vulkan/icd.d/nvidia_icd.json', SDL_VIDEODRIVER='x11', DXVK_WSI_DRIVER='SDL2'); env.pop('DISPLAY', None)
                shot = ['shots=150', 'shots_to=' + d + '/shot'] if r == 0 else []
                j = subprocess.Popen(['nice', '-n', '10', 'xvfb-run', '-a', exe, 'file=' + rec, 'analysis=' + pkg + '/game/analysis', 'msaa=8', 'options=%s,msaa=%d,aa=%d' % (opt, n, c == 'fxaa'), 'log=' + log,
                                      'loops=' + os.environ.get('AA_LOOPS', '30'), 'loop_from=30', 'loop_to=190'] + shot, cwd=d, env=env, stdout=open(d + '/out.txt', 'w'), stderr=subprocess.STDOUT)
                smp, shared = [], False
                while j.poll() is None:
                    s = subprocess.run(['nvidia-smi', '--query-gpu=clocks.gr,utilization.gpu', '--format=csv,noheader,nounits'], capture_output=True, text=True).stdout.split(',')
                    if len(s) == 2: smp.append((float(s[0]), float(s[1])))
                    shared |= others(); time.sleep(0.2)
                if not shared: break
            t = open(log, errors='replace').read(); u = re.findall(r'AA in use: x(\d+)', t); L = re.findall(r'LOOP frames=(\d+) seconds=([\d.]+) ms=([\d.]+)', open(d + '/out.txt', errors='replace').read())
            x = re.findall(r'exit: frames \d+, draws (\d+), skipped (\d+)', t)
            if not x or int(x[-1][0]) < 100000 or int(x[-1][1]) * 100 > int(x[-1][0]): print('AA REPLAY FAIL %s round %d: the battle is not drawn: draws, skipped = %s' % (c, r + 1, x[-1:])); return 1
            if not L or not u or int(u[-1]) != n or len(smp) < 20: print('AA REPLAY FAIL %s round %d: in use %s, loop %s, %d samples' % (c, r + 1, u[-1:], L, len(smp))); return 1
            hot = smp[len(smp) // 4: -3]; mhz = statistics.mean(q[0] for q in hot); busy = statistics.mean(q[1] for q in hot); ms = float(L[0][2]); g = busy / 100 * ms * mhz / float(os.environ.get('AA_CLOCK', '1950'))
            rows[c].append((g, ms, busy, mhz, 0, shared))
            print('AA replay %-4s round %d: x%s in use, GPU %.2f ms, frame %.2f ms, busy %.1f %%, clock %.0f MHz, %d samples%s' % (c, r + 1, u[-1], g, ms, busy, mhz, len(hot), ', SHARED' if shared else ''), flush=True)
    for c in cases:   # median and the difference inside a round: another program on the card spoils single runs
        ok = [k for k, x in enumerate(rows[c]) if not x[5]]; g = [rows[c][k][0] for k in ok] or [0]; d = [rows[c][k][0] - rows[cases[0]][k][0] for k in ok if not rows[cases[0]][k][5]] or [0]
        print('AA COST %-4s GPU median %.2f ms (%.2f .. %.2f, %d runs), %+.2f ms over %s (median of the rounds)' % (c, statistics.median(g), min(g), max(g), len(ok), statistics.median(d), cases[0]))
    return 0
if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['unpack']: unpack(a[1], a[2])
    elif a[:1] == ['prep']: prep(a[1], a[2], *map(int, a[3:5]))
    elif a[:1] == ['run']: sys.exit(run(a[1], a[2], a[3], a[4], int(a[5]), a[6].split(',') if len(a) > 6 else ['1', 'fxaa', '2', '4', '8']))
    else: sys.exit(__doc__)
