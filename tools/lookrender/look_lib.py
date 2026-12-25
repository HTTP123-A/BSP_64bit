"""look_lib.py - shared data + small helpers of the lookrender test tools (fly_look.sh, make_sheet.py, gpu_table.py, off_pixels.py).

  python -B look_lib.py keys VARIANT            -> the [v] render keys of a variant ("ocean_v5_look=2,look_smoke=0,look_terrain=0")
  python -B look_lib.py opt EXE                  -> the shipped OPT string found in the exe (ring.cpp start_lib's static OPT), exit 1 if none
  python -B look_lib.py tail MISSION TAIL_LUA    -> the NEWMIS flight tail (NMA = {...} + newmis_tail.lua) to append to the mission's script
  python -B look_lib.py file MISSION             -> the script name of the mission (scripts/missions/newmis/<file>.lua)
  python -B look_lib.py wait MISSION SPEED       -> real seconds to stay in the mission after MISSION start (last target clock + 60 s of game time)
  python -B look_lib.py maxclock MISSION          -> last game second of the gpuprof window (gpu_until = +20 s); WW2SAVO 661 (the auto-play often loses later)
  python -B look_lib.py play MISSION             -> game seconds to play (last target clock + 40 s), for the Linux G64_TEST play=
  python -B look_lib.py pick SHOTS_DIR MISSION      -> the shot files nearest the target clocks (fly_look.sh pctest fetches only these)
  python -B look_lib.py collect RUN_DIR MISSION DEST   -> picks the shots nearest the target clocks: DEST/<MISSION>_clock<c>.png, gpu csv, logs, shots.tsv lines
  python -B look_lib.py judge VARIANT MISSION LOG_DIR  -> did the looks of the variant run (and none of the others), the fixed scene start, no shader missing; exit 1
  python -B look_lib.py selftest                 -> the judge's plants
"""
import glob, os, re, shutil, sys

# variant -> (ocean_v5_look, look_smoke, look_terrain); 0 Off / 1 Low / 2 High. sea/smoke/terrain = only that one at High.
VARIANTS = {'off': (0, 0, 0), 'low': (1, 1, 1), 'high': (2, 2, 2), 'sea': (2, 0, 0), 'smoke': (0, 2, 0), 'terrain': (0, 0, 2)}
KEYS = ('ocean_v5_look', 'look_smoke', 'look_terrain')

# NEWMIS flight data (tools/win4060/flights/NEWMIS.sh, kept equal) + the target clocks (tenths of a game second, as the shot names have them).
# The targets are the clocks of the stock shots D:/BSP_work/b208/newmis_shots/<M>_frame_<n>_clock<c>.png (same flight, same shot_clock=20 phase).
# 'ref' = the stock shot the reference render was built on (WW2SAVO, WW2RPLT: their *_notes.txt) / the closest one by eye (PW02: own Blender camera;
# clock4809 = Juneau broadside, coast on the left, as in PW02_2x.png).
# 'optional': the auto-play often LOSES Savo (Chokai sunk -> mission over at 711-850 s in 3 of 4 flights of 23.12), so 1182.3 is often never reached:
# 6610 (661.0 s, no stock b208 shot) was added as a target every flight reaches; a missing optional target is reported, not counted as a failure.
# The camera: WW2SAVO and WW2RPLT keep the mission's start camera for the whole flight (auto-play gives orders, it never selects a unit): open sea
# + horizon (Savo island on the left), ships only far and small (WW2RPLT ~260-300 s). The reference renders WW2SAVO_2x / WW2RPLT_2x used these shots
# only as BACKPLATES (ships rendered in Blender), so no game shot shows their ships. PW02 follows the player's ship (Juneau): smoke and coast visible.
MISSIONS = {
    'WW2SAVO': dict(file='ww2_savo_island', think='luaSavo_think',
                    own='"Chokai","Aoba","Kako","Kinugasa","Furutaka","Tenryu","Yubari","Yunagi"',
                    foe='"Canberra","Chicago","Bagley","Patterson","Vincennes","Quincy","Astoria","Helm","Wilson","Blue","RalphTalbot"',
                    prio='"Canberra","Chicago","Vincennes","Quincy","Astoria"', stand=3000, targets=(801, 5812, 6610, 11823), ref=5812, optional=(11823,), gpu_last=6610),
    'WW2RPLT': dict(file='ww2_river_plate', think='luaPlate_think', own='"Exeter","Ajax","Achilles"', foe='"GrafSpee"', prio='', stand=5000,
                    targets=(600, 2205, 3808), ref=600),
    'PW02': dict(file='pw_p02_chumonchin_chan', think='luaP02_think', own='"Juneau","Jamaica","BlackSwan"',
                 foe='"G5_1","G5_2","G5_3","G5_4","Gunboat_1","Gunboat_2","Ammo_1","Ammo_2","Ammo_3","Ammo_4","Ammo_5","Ammo_6"',
                 prio='"G5_1","G5_2","G5_3","G5_4"', stand=2500, targets=(200, 2805, 4809), ref=4809),
}
# LOOK_SCENE=day|night (look_dlss 24/12): PW02 with look_scene.lua instead of the auto-play: a burning cruiser before the coast, fixed camera poses,
# shots in the middle of each pose. For the before / after pictures the owner judges; the hour is the mission's SetDayTime argument.
SCENE = {'day': 9, 'night': 23}.get(os.environ.get('LOOK_SCENE', ''))
# 24.12 (first flights, A40): SetDayTime moves only the game's clock, the sky and light come from the scene file: PW02 at 23 h was drawn as by day.
# So night = Savo, whose scene file has the dark sky and sea (moonlit; day_clock still calls it 'a day scene', horizon 0.247).
SCENE_M = {9: 'PW02', 23: 'WW2SAVO'}.get(SCENE); SCENE_SHIPS = {'PW02': ('Juneau', 'Jamaica'), 'WW2SAVO': ('Chokai', 'Kako')}
if SCENE is not None: MISSIONS[SCENE_M].update(targets=(800, 1200, 1600, 2000), ref=800, optional=(), gpu_last=2000)
elif os.environ.get('LOOK_SCENE'): sys.exit('LOOK_SCENE: day or night')
ORDER = ('WW2SAVO', 'WW2RPLT', 'PW02')
STOCK_SHOTS = 'D:/BSP_work/b208/newmis_shots'
REF_DIR = 'D:/BSP_work/newmis_pics'
RUNS = os.environ.get('LOOK_RUNS', 'D:/BSP_work/lookrender/runs')


def keys(variant):
    v = VARIANTS[variant]
    return ','.join('%s=%d' % (k, x) for k, x in zip(KEYS, v))


def opt(exe):
    d = open(exe, 'rb').read()
    m = [x.group().decode() for x in re.finditer(rb'lean=2,white_guard=0,[a-z0-9_=,]*', d)]
    m = sorted(set(m), key=len, reverse=True)
    return m[0] if m else None


def tail(mission, tail_lua):
    m = MISSIONS[mission]
    if SCENE is not None and mission == SCENE_M:
        return ('\n-- ==== LOOK scene ====\nLKS = { think = "%s", ship = "%s", burning = "%s", hour = %d, own = { %s }, foe = { %s } }\n'
                % ((m['think'],) + SCENE_SHIPS[mission] + (SCENE, m['own'], m['foe']))) + open(os.path.join(os.path.dirname(os.path.abspath(tail_lua)), 'look_scene.lua')
                                                                  if os.path.exists(os.path.join(os.path.dirname(os.path.abspath(tail_lua)), 'look_scene.lua'))
                                                                  else os.path.join(os.path.dirname(os.path.abspath(__file__)), 'look_scene.lua'), encoding='utf-8').read()
    return ('\n-- ==== NEWMIS flight tail ====\nNMA = { think = "%s", own = { %s }, foe = { %s }, prio = { %s }, stand = %s }\n'
            % (m['think'], m['own'], m['foe'], m['prio'], m['stand'])) + open(tail_lua, encoding='utf-8').read()


def shot_clock(name):
    m = re.search(r'frame_(\d+)_clock(\d+)\.png$', name)
    return (int(m.group(1)), int(m.group(2))) if m else None


def stock_shot(mission, clock):
    f = glob.glob('%s/%s_frame_*_clock%d.png' % (STOCK_SHOTS, mission, clock))
    return f[0] if f else None


def find_run_shot(run_dir, mission, clock):
    """a collected shot of a run folder runs/<machine>/<variant>"""
    f = os.path.join(run_dir, '%s_clock%d.png' % (mission, clock))
    return f if os.path.exists(f) else None


def collect(run, mission, dest):
    """run = the flight's result folder (out/w4060/<N> or the Linux run folder): shots/*.png, logs/gpu.csv (or gpu.csv), *.log, VERDICT.txt"""
    os.makedirs(dest, exist_ok=True)
    shots = [(shot_clock(f), f) for f in glob.glob(os.path.join(run, 'shots', '*.png'))]
    shots = [(c, f) for c, f in shots if c]
    lines, bad = [], 0
    for t in MISSIONS[mission]['targets']:
        if not shots: lines.append('%s\t%d\t-\t-\t-\tMISSING (no shots)' % (mission, t)); bad += 1; continue
        (fr, c), f = min(shots, key=lambda s: abs(s[0][1] - t))
        ok = abs(c - t) <= 30          # 3 s of game time: shot_clock=20 has the same phase as the stock flight, a bigger gap = the mission ran differently
        opt = t in MISSIONS[mission].get('optional', ())
        if ok: shutil.copyfile(f, os.path.join(dest, '%s_clock%d.png' % (mission, t)))   # a FAR shot is not copied: the sheet / pixel checks then say 'no shot'
        lines.append('%s\t%d\t%d\t%d\t%s\t%s' % (mission, t, c, fr, os.path.basename(f), 'ok' if ok else 'FAR (%+.1f s), not taken%s' % ((c - t) / 10, ' (optional target: mission ended earlier)' if opt else '')))
        bad += not ok and not opt
    for g in (os.path.join(run, 'logs', 'gpu.csv'), os.path.join(run, 'gpu.csv')):
        if os.path.exists(g): shutil.copyfile(g, os.path.join(dest, '%s_gpu.csv' % mission)); break
    else: lines.append('%s\t-\t-\t-\t-\tNO gpu.csv' % mission); bad += 1
    ld = os.path.join(dest, 'logs', mission); os.makedirs(ld, exist_ok=True)
    for f in glob.glob(os.path.join(run, '*.txt')) + glob.glob(os.path.join(run, '*.log')) + glob.glob(os.path.join(run, 'run', '*.log')) + glob.glob(os.path.join(run, 'run', 'logs', '*.log')):
        if os.path.getsize(f) < 200 * 1024 * 1024: shutil.copyfile(f, os.path.join(ld, os.path.basename(f)))
    with open(os.path.join(dest, 'shots.tsv'), 'a') as h:
        for l in lines: h.write(l + '\n')
    print('\n'.join(lines)); return bad


LOOK_LOG = {'ocean_v5_look': r'V5 ocean pass: .*ocean_v5_look (Low|High)', 'look_smoke': r'look_smoke: \S+ patched \((Low|High)\)', 'look_terrain': r'look_terrain: \S+\.pso\S* patched \(level (\d)\)'}   # .pso: the VS of trees and houses have one text for both levels and always log level 1
BAD_LOG = (r'look_smoke: \S+ left stock', r'look_terrain: \S+ not patched', r'lookrender: .* did not compile', r'SHADER CACHE MISS \S+', r'LOOKSCENE ERROR.*', r'lua64: Lua error.*')


def judge(variant, text, scene):
    """faults of one flight's logs: every look of the variant ran at its level, the Off ones left no line, the scene (LOOK_SCENE) started with smoke, fire and camera"""
    bad = []
    for k, v in zip(KEYS, VARIANTS[variant]):
        got = {{'Low': '1', 'High': '2'}.get(x, x) for x in re.findall(LOOK_LOG[k], text)}
        if v and got != {str(v)}: bad.append('%s=%d: %s' % (k, v, 'no line of it (a build without the looks, or nothing of it drawn)' if not got else 'ran at level ' + ','.join(sorted(got))))
        if not v and got: bad.append('%s is Off but ran at level %s' % (k, ','.join(sorted(got))))
    for b in BAD_LOG:
        m = sorted(set(re.findall(b, text)))
        if m: bad.append('%s%s' % (m[0][:110], ' (+%d)' % (len(m) - 1) if len(m) > 1 else ''))
    if scene:
        if not re.search(r'LOOKSCENE start hour \d+ smoke true fire true', text): bad.append('no "LOOKSCENE start ... smoke true fire true"')
        if 'LOOKSCENE camera true' not in text: bad.append('no "LOOKSCENE camera true"')
    return bad


def selftest():
    sea = 'V5 ocean pass: a.pso -> PS_OceanV5 (5 bytes), ocean_v5_look High\n'; smoke = 'look_smoke: s.pso patched (High)\n'; land = 'look_terrain: t.pso.hlsl patched (level 2)\nlook_terrain: bush.vso.hlsl patched (level 1)\n'
    sc = 'lua: LOOKSCENE start hour 23 smoke true fire true\nlua: LOOKSCENE camera true nil\n'; full = sea + smoke + land + sc
    good = [('high', full), ('off', sc + 'V5 ocean pass: a.pso -> PS_OceanV5 (5 bytes)\noptions ocean_v5_look=0,look_smoke=0\n'), ('sea', sea + sc)]
    plants = [('look missing', 'high', sea + smoke + sc), ('wrong level', 'low', full), ('land PS at the wrong level', 'high', full.replace('(level 2)', '(level 1)')), ('Off but on', 'off', full), ('left stock', 'high', full + 'look_smoke: b.pso left stock: text differs\n'),
              ('not patched', 'high', full + 'look_terrain: b.pso not patched (x): stock shader\n'), ('did not compile', 'high', full + 'lookrender: b.pso level 2 did not compile: stock shader\n'),
              ('cache miss', 'high', full + 'SHADER CACHE MISS flags (entry vs)\n'), ('no fire', 'off', sc.replace('fire true', 'fire false')), ('no camera', 'off', sc.split('\n')[0]),
              ('Lua error', 'off', sc + 'lua64: Lua error outside of a protected call: x\n')]
    bad = ['good case %s: %s' % (v, judge(v, t, True)) for v, t in good if judge(v, t, True)]
    for n, v, t in plants:
        j = judge(v, t, True); print('  plant %-16s %s' % (n, 'caught: ' + j[0] if j else 'MISSED')); bad += [] if j else [n]
    print('look_lib selftest: %d plants, %d good cases: %s' % (len(plants), len(good), 'FAIL ' + '; '.join(bad) if bad else 'PASS')); return bool(bad)


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[0] == 'keys': print(keys(a[1]))
    elif a[0] == 'opt':
        o = opt(a[1]); print(o or ''); sys.exit(0 if o else 1)
    elif a[0] == 'tail': sys.stdout.write(tail(a[1], a[2]))
    elif a[0] == 'scene': print(SCENE_M or '')   # the mission of LOOK_SCENE
    elif a[0] == 'file': print(MISSIONS[a[1]]['file'])
    elif a[0] == 'wait': print(int((max(MISSIONS[a[1]]['targets']) / 10 + 60) / float(a[2])) + 30)
    elif a[0] == 'play': print(int(max(MISSIONS[a[1]]['targets']) / 10 + 40))
    elif a[0] == 'maxclock':   # the last game second the gpuprof window must cover (gpu_until = this + 20): before a likely loss (the clock stops at the end prompt
        m = MISSIONS[a[1]]; print(int(m.get('gpu_last', max(m['targets'])) / 10))   # and the CSV would fill with result-screen frames)
    elif a[0] == 'collect': sys.exit(1 if collect(a[1], a[2], a[3]) else 0)
    elif a[0] == 'judge':
        fs = [f for f in glob.glob(os.path.join(a[3], '**', '*'), recursive=True) if f.endswith(('.log', '.txt')) and os.path.isfile(f)]
        b = judge(a[1], '\n'.join(open(f, encoding='latin1').read() for f in fs), SCENE is not None and a[2] == SCENE_M)
        print('  JUDGE %s %s %s (%d logs)%s' % (a[2], a[1], 'FAIL' if b else 'PASS', len(fs), ''.join('\n    ' + x for x in b))); sys.exit(bool(b))
    elif a[0] == 'selftest': sys.exit(selftest())
    elif a[0] == 'pick':   # pick SHOTS_DIR MISSION: the shot files nearest the target clocks (Linux: only these come back)
        sh = [(shot_clock(f), f) for f in os.listdir(a[1])]; sh = [(c, f) for c, f in sh if c]
        print(' '.join(sorted({min(sh, key=lambda s: abs(s[0][1] - t))[1] for t in MISSIONS[a[2]]['targets']})) if sh else '')
    else: print(__doc__); sys.exit(2)
