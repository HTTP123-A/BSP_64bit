# aa_ab.py - AAMIX_1222: build tools/aa_audio/aa_render.cpp (MSVC x64, src/x64/proto/env64.txt), render the A/B barrages, report.
#   python -B tools/aa_audio/aa_ab.py build | ab [seconds] | check | spectrum
# Game data read only (C:\BSP\BSP_Source\out\game). WAVs to out\ab\ (16-bit 48 kHz stereo, not in git).
import os, subprocess, sys, struct, json
import numpy as np
H = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.normpath(H + '/../..'); X = ROOT + '/src/x64'
GAME = r'C:\BSP\BSP_Source\out\game'; OUT = ROOT + r'\out\ab'; OBJ = os.environ.get('AA_OBJ', os.path.join(os.environ.get('TEMP', '.'), 'aa_render_obj')); EXE = OBJ + r'\aa_render.exe'
SCENES = ['fletcher', 'tengo', 'bofors']
def env():
    p = X + '/proto/env64.txt'
    if not os.path.exists(p): subprocess.run(['cmd', '/c', X + r'\proto\env.cmd', '64'], check=True)
    return dict(l.rstrip('\n').split('=', 1) for l in open(p, errors='replace') if '=' in l)
def tool(e, n): return next(p + '\\' + n for p in e[next(x for x in e if x.upper() == 'PATH')].split(';') if os.path.exists(p + '\\' + n))
def build():
    e = env(); CL, LINK = tool(e, 'cl.exe'), tool(e, 'link.exe'); os.makedirs(OBJ, exist_ok=True); inc = ['/I' + X + '/imports/audio', '/I' + X + '/imports']
    srcs = [H + '/aa_render.cpp', X + '/imports/audio/au_engine.cpp']; objs = []
    for s in srcs:
        o = OBJ + '/' + os.path.basename(s) + '.obj'; objs.append(o)
        r = subprocess.run([CL, '/nologo', '/c', '/O2', '/EHsc', '/std:c++20', '/W3', '/MT', *inc, s, '/Fo' + o], env=e, capture_output=True, text=True)
        if r.returncode: sys.exit(r.stdout[-3000:])
    o = OBJ + '/miniaudio_impl.obj'
    if not os.path.exists(o):
        r = subprocess.run([CL, '/nologo', '/c', '/O2', '/MT', *inc, X + '/imports/audio/miniaudio_impl.c', '/Fo' + o], env=e, capture_output=True, text=True)
        if r.returncode: sys.exit(r.stdout[-3000:])
    objs.append(o)
    r = subprocess.run([LINK, '/nologo', '/OUT:' + EXE, *objs, 'ole32.lib', 'user32.lib', 'advapi32.lib'], env=e, capture_output=True, text=True)
    if r.returncode: sys.exit(r.stdout[-3000:])
    print('built', EXE)
def run(*a):
    r = subprocess.run([EXE, GAME, *a], capture_output=True, text=True, creationflags=0x40); sys.stdout.write(r.stdout); return r
def wav(p):
    b = open(p, 'rb').read(); return np.frombuffer(b[44:], dtype='<i2').astype(np.float64).reshape(-1, 2) / 32767.0
BANDS = [63, 125, 250, 500, 1000, 2000, 4000, 8000, 16000]
def spectrum(p):   # octave band levels (dBFS, power), mono sum
    x = wav(p).mean(axis=1); n = 1 << 15; win = np.hanning(n); acc = np.zeros(n // 2 + 1); k = 0
    for a in range(0, len(x) - n, n // 2): acc += np.abs(np.fft.rfft(x[a:a + n] * win)) ** 2; k += 1
    acc /= max(k, 1); f = np.fft.rfftfreq(n, 1 / 48000.0); tot = acc.sum(); out = []
    for c in BANDS:
        m = (f >= c / 2 ** 0.5) & (f < c * 2 ** 0.5); out.append(10 * np.log10(acc[m].sum() / tot + 1e-12))
    hf = acc[f >= 2000].sum() / tot
    return out, 10 * np.log10(hf + 1e-12)
if __name__ == '__main__':
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'ab'
    if cmd == 'build': build()
    elif cmd == 'ab':
        os.makedirs(OUT, exist_ok=True); sec = sys.argv[2] if len(sys.argv) > 2 else '30'
        for s in SCENES:
            for m in '01': run(OUT, s, m, sec)
    elif cmd == 'check': sys.exit(run('--check').returncode)
    elif cmd == 'spectrum':
        print('octave bands, dB relative to the whole mix (more negative = less of it); share above 2 kHz')
        print('%-16s' % 'file' + ''.join('%7d' % b for b in BANDS) + '   >2k')
        for s in SCENES:
            for m in ('old', 'new'):
                p = os.path.join(OUT, '%s_%s.wav' % (s, m))
                if os.path.exists(p): b, hf = spectrum(p); print('%-16s' % ('%s_%s' % (s, m)) + ''.join('%7.1f' % v for v in b) + '%7.1f' % hf)
    elif cmd == 'matched':   # the old mix turned down to the new one's integrated loudness (argv: scene dB pairs), so A/B is not "louder = better"
        for s, db in zip(sys.argv[2::2], sys.argv[3::2]):
            p = os.path.join(OUT, '%s_old.wav' % s); b = bytearray(open(p, 'rb').read()); x = np.frombuffer(bytes(b[44:]), dtype='<i2').astype(np.float64) * 10 ** (float(db) / 20)
            b[44:] = np.clip(np.round(x), -32768, 32767).astype('<i2').tobytes(); open(os.path.join(OUT, '%s_old_loudness_matched.wav' % s), 'wb').write(bytes(b)); print('wrote', s, db)
