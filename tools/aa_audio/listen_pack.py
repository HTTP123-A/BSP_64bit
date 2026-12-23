# listen_pack.py - AAMIX_1222 listening pack for the owner: the same scenes in the old mix (aa_mix=0), the first AA mix (057d670b0, "v1",
# needs aa_render_v1.exe built from that commit) and the revised one (v2), each loudness-matched to -18 LUFS-I (integrated, BS.1770, as
# aa_render measures it). Out: out\listen\ (not in git) + README.txt. python -B tools/aa_audio/listen_pack.py [seconds]
import os, re, subprocess, sys
import numpy as np
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H); import aa_ab
OUT = os.path.normpath(H + '/../../out/listen'); TMP = os.path.join(OUT, '_raw'); TARGET = -18.0
SCENES = [('distant', 'background fire only: 4 ships 0.45-0.95 km away, 20/25 mm guns (loop sound) and Bofors - the "rain shower" case'),
          ('fletcher', 'Fletcher and 2 more destroyers: 5 twin Bofors, 7 Oerlikons, 5 x 5"/38 each, a 25 mm land battery at 1.5 km'),
          ('tengo', 'Yamato (Ten-Go): 24 triple 25 mm mounts, 12.7 cm HA guns, 4 escorts')]
VERS = [('A_old', aa_ab.EXE, '0', 'the old mix (before AAMIX, aa_mix=0)'), ('B_v1', aa_ab.OBJ + r'\aa_render_v1.exe', '1', 'first AA mix (22.12, 057d670b0): quiet "rain shower" background'),
        ('C_v2b', aa_ab.OBJ + r'\aa_render_v2b.exe', '1', 'v2b (a83f2ca59): real cadence, stereo mounts, brighter (compared with Midway 1942); guns fire on their own timers'),
        ('D_v3', aa_ab.EXE, '1', 'v3: decisive bursts - a ship\'s light AA fires in runs (a plane\'s pass) and stops together, the background layer only while guns really fire (60/100 ms on/off), magazine / clip pauses, short shots')]
# note: A_old and D_v3 use the v3 firing model of the renderer (runs per ship); B_v1 and C_v2b are rendered by their own renderer (guns on independent timers)
def main(sec):
    os.makedirs(TMP, exist_ok=True); rows = []
    for k, (s, what) in enumerate(SCENES, 1):
        for tag, exe, mix, _ in VERS:
            r = subprocess.run([exe, aa_ab.GAME, TMP, s, mix, str(sec)], capture_output=True, text=True, creationflags=0x40)
            m = re.search(r'LUFS-I\s+(-?[\d.]+)', r.stdout); lufs = float(m.group(1)); src = os.path.join(TMP, '%s_%s.wav' % (s, 'new' if mix == '1' else 'old'))
            b = bytearray(open(src, 'rb').read()); x = np.frombuffer(bytes(b[44:]), dtype='<i2').astype(np.float64) * 10 ** ((TARGET - lufs) / 20)
            pk = np.abs(x).max() / 32767; x = x / max(1.0, pk / 0.98)   # never clip: turn down instead (noted in the README)
            b[44:] = np.clip(np.round(x), -32768, 32767).astype('<i2').tobytes(); name = '%02d_%s_%s.wav' % (k, s, tag); open(os.path.join(OUT, name), 'wb').write(bytes(b))
            rows.append((name, lufs, pk)); print(name, lufs, '%.2f' % pk, flush=True)
    for f in os.listdir(TMP): os.remove(os.path.join(TMP, f))
    os.rmdir(TMP); return rows
if __name__ == '__main__':
    rows = main(float(sys.argv[1]) if len(sys.argv) > 1 else 20)
    with open(os.path.join(OUT, 'README.txt'), 'w', encoding='utf-8') as f:
        f.write('AA gunfire listening pack (AAMIX_1222), made %s by tools/aa_audio/listen_pack.py\n' % __import__('time').strftime('%Y-%m-%d %H:%M'))
        f.write('Rendered offline through the game\'s 64-bit mixer with the game\'s own sounds. Camera 170 m behind own ship, 45 m up. 48 kHz stereo, 16 bit.\n')
        f.write('Every file is loudness-matched to %.0f LUFS (so louder never sounds "better"); the column shows the level before matching.\n\n' % TARGET)
        f.write('Versions:\n'); [f.write('  %s = %s\n' % (t, d)) for t, _, _, d in VERS]
        f.write('\nScenes:\n'); [f.write('  %02d %s: %s\n' % (k, s, d)) for k, (s, d) in enumerate(SCENES, 1)]
        f.write('\nFiles (level before matching, LUFS-I; peak after matching would be):\n'); [f.write('  %-28s %6.1f LUFS  %s\n' % (n, l, '(turned down to avoid clipping)' if p > 0.98 else '')) for n, l, p in rows]
        f.write('\nBed waves alone (the background layer, before the mix): bed_<gun>_v1_rain.wav (first version) and bed_<gun>_v2.wav (revised).\n')
        f.write('Reference recordings from the internet: see ref\\README / credits (only after the owner OKs the download list).\n')
