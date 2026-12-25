# run.py - offline check of V4 rain and lightning (visual_realism_1222.md brief 4). No game, no GPU.
#   python -B src/x64/clean/tests/weather_fx/run.py      exit 0 = all hold (the plants inside must be caught)
# Part 1 (C++, weather_fx_test.cpp): dry = no rings, flash gone within 0.5 s, thunder distance / 343 m/s, cost within the budget; one plant each.
#   rain_streaks_test.cpp: the falling rain (width, length, direction, light, number); three plants.
# Part 2 (sources): the wiring the C++ test cannot see. Each rule is also run on a planted copy that breaks it (must be CAUGHT):
#   sea PS     every ring / rain-sea term sits inside `if (rfRain.x > 0.0)`, the flash inside `if (rfFlash.w > 0.0)` (plant: ring call moved out)
#   game       0xBC0510 runs stepStormDelayed; the thunder goes through ThunderQueue with the flash distance (plant: row back to stepStorm)
#   storm      a storm of pictures reports each bolt and thunders;   rain  the streaks take the light of the scene (plants: noteBolt removed, the game's x 51 back)
#   ring.cpp   frame_end sends OP_WEATHER_FX (plant: call removed);   host: the packet is read, b5 bound by the sea draw, kick restored
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); X64 = os.path.dirname(os.path.dirname(os.path.dirname(HERE))); REPO = os.path.dirname(os.path.dirname(X64))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); 
if os.name == 'nt': import toolchain
def read(rel): return open(os.path.join(X64, rel), encoding='utf-8', errors='replace').read()

def inside(body, guard, at):   # is position `at` within the braces that follow the first `guard` before it?
    g = body.rfind(guard, 0, at)
    if g < 0: return False
    o = body.index('{', g); depth = 0
    for i in range(o, len(body)):
        depth += {'{': 1, '}': -1}.get(body[i], 0)
        if depth == 0: return at < i
    return False
def sea_guarded(hl):
    body = hl[hl.index('PSOUT PS_OceanV5('):]
    i, f = body.find('rfRings('), body.find('rfFlash.w * rfSea.z')
    if i < 0 or f < 0 or not inside(body, 'if (rfRain.x > 0.0)', i) or not inside(body, 'if (rfFlash.w > 0.0)', f): return False
    return 'rfSea.x * rfWet' in body and 'float rfWet = 0.0;' in body   # rain roughness only through rfWet (0 unless the guard set it)
def game_wired(lc): return ('{0xBC0510, "weather_lightning", "stepStorm", GAME_MEMBER(stepStormDelayed)}' in lc and 'sendThunder(storm, length(' in lc
                            and 'g_thunder.push(storm, metres, sound)' in lc and 'g_thunder.due(storm, seconds, sound)' in lc)
def pictures_wired(lc):   # storms without models ("ObsoleteStorm02"): each bolt is noted, becomes a flash and a thunder, and 873C80 plays it
    bolt = lc[lc.index('void addBolt('):]; bolt = bolt[:bolt.index('\n}\n')]; step = lc[lc.index('void stepAndDraw('):]; step = step[:step.index('\n}\n')]
    return ('noteBolt(model, bolt);' in bolt and 'f.count += struck.count;' in step and 'sendThunder(model, kFarAway, sound)' in step
            and '{0x873C80, "weather_lightning", "stepStormPart", GAME_MEMBER(stepStormPart)}' in lc and 'thunderNow(pictures, seconds, &sound)) playThunder(' in lc)
def rain_drawn(h):        # the falling rain: our streaks in the light of the scene, never the game's lightning factor (x 51: white drops)
    return ('GAME_MEMBER(RainModel_SubmitDrawSections)}' in h and 'rain.shower.streak(' in h and 'rain_streaks::lightOf(air' in h
            and 'registerValue(material, kText_cLightningIntensity, &model->parameters.light)' in h and 'ocean::lightning' not in h)
def ring_wired(rc): return re.search(r'void frame_end\(u32 draws\) \{[^}]*\bweather_fx\(\);', rc) is not None and 'begin(OP_WEATHER_FX, sizeof p)' in rc
def host_wired(h, inl):
    return ('rainfx::onRecord(r)' in h and 'rainfx::beforeOcean(simTime)' in h and 'if (rfKick) rainfx::kickAfter();' in h and '|| rfKick ||' in h and h.count('if (flashmeter::pending) flashmeter::draw();') == 2
            and 'ctx->PSSetConstantBuffers(5, 1, g_cb.GetAddressOf())' in inl)

def main():
    hl = read('renderer/src/host_dx11/ocean_v5/ocean_v5_game.hlsl') + read('renderer/src/host_dx11/ocean_v5/rain_fx.hlsli')
    lc, rc = read('clean/own/effects/lightning.cpp'), read('d3d9/ring.cpp')
    rain = read('clean/own/generated_effects/h8023b0_01.cpp')
    h, inl = read('renderer/src/host_dx11/bsp_r4host.cpp'), read('renderer/src/host_dx11/bsp_r4host_rainfx.inl')
    rules = [('sea PS: rings / rain sea / flash only inside their guards', sea_guarded, hl,
              hl.replace('[branch] if (rfRain.y > 0.5) { float2 rs = rfRings(xz, dist);', '} { float2 rs = rfRings(xz, dist);', 1)),
             ('game: stepStorm row delays the thunder by distance', game_wired, lc, lc.replace('GAME_MEMBER(stepStormDelayed)}', 'GAME_MEMBER(stepStorm)}', 1)),
             ('game: bolts of a storm without models flash and thunder', pictures_wired, lc, lc.replace('    noteBolt(model, bolt);\n', '', 1)),
             ('game: falling rain is lit by the scene, not by the lightning factor', rain_drawn, rain, rain.replace('&model->parameters.light)', 'game::exe::var::ocean::lightning)', 1)),
             ('ring.cpp: frame_end sends the weather packet', ring_wired, rc, rc.replace('    weather_fx();\n', '', 1)),
             ('host: packet read, b5 bound with the sea, kick restored', lambda t: host_wired(t, inl), h, h.replace('    if (rfKick) rainfx::kickAfter();', '', 1)),
             ('host: the picture is measured before a flash (its limit)', lambda t: host_wired(t, inl), h, h.replace(' if (flashmeter::pending) flashmeter::draw();', '', 1))]
    bad = 0
    for name, rule, text, planted in rules:
        ok, caught = rule(text), not rule(planted)
        print('%s %s; plant %s' % ('ok  ' if ok else 'FAIL', name, 'CAUGHT' if caught else 'NOT CAUGHT'))
        bad += (not ok) + (not caught)
    out = os.path.join(X64, 'clean', 'obj', 't', 'weather_fx'); os.makedirs(out, exist_ok=True)
    for name in ('weather_fx_test', 'rain_streaks_test'):
        exe = os.path.join(out, name + '.exe'); src = os.path.join(HERE, name + '.cpp')
        if os.name == 'nt': cmd, env = [toolchain.tool('cl.exe'), '/nologo', '/O1', '/EHsc', '/std:c++20', '/W3', '/I' + X64, '/Fo' + out + '\\', '/Fe' + exe, src], toolchain.env()
        else: cmd, env = ['g++', '-O1', '-std=c++20', '-Wall', '-I' + X64, '-o', exe, src], None
        r = subprocess.run(cmd, env=env, capture_output=True, cwd=out)
        if r.returncode: print((r.stdout + r.stderr).decode('mbcs' if os.name == 'nt' else 'utf-8', 'replace')[-3000:]); return 1
        r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip()); bad += r.returncode != 0
    return 1 if bad else 0
if __name__ == '__main__':
    sys.exit(main())
