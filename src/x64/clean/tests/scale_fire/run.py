# run.py - builds and runs the offline test of flat fire and the shell kinds (own/weapons/shots/flat_fire.h, own/weapons/shell_kinds.h)
# on the staged gun table guns.tsv and the mounts of mounts.tsv (scale plan 21.12, k = 0.62). No game, no install.
#   python -B src/x64/clean/tests/scale_fire/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/scale_fire/run.py --plant    the test, then every plant must fail (player.py runs this form)
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['off', 'elev45', 'nogravity', 'noclamp', 'norepitch', 'ai_he', 'cycle_ap', 'mount_low', 'torp50', 'reach50', 'grid_in', 'spawn40', 'sea50', 'far_origin', 'name_none', 'name_any', 'unit_fades', 'prop_kept']
# the bodies that run write the numbers of own/weapons/scale_fire.h themselves (src/game cannot include it): they must agree
SITES = [('src/game/weapons/weapon/src/weapon_more5_f.h', ['? 250000.0f : 50000.0f', '{bitsf(torpedo_world_bound())}']),
         ('src/game/lua_binding/include/lua_binding_t4_stl.h', ['? 300000.0 : 50000.0', 'x.mul(-s, border_cross_reach())', 'x.mul(border_cross_reach(), c)']),
         ('src/x64/clean/own/lanec_shared/xshared84e640_01.cpp', ['::scale_fire::kBigTorpedoBound : ::scale_fire::kTorpedoBound']),
         ('src/x64/clean/own/script/placing.cpp', ['::scale_fire::kBigBorderReach : ::scale_fire::kBorderReach']),
         ('src/x64/clean/own/ai/ship_avoidance.cpp', ['if (::scale_fire::settings().bigMap && outsideGround(c)) { leaveFloat(c, 2, 0.0f); return; }']),
         ('src/x64/clean/own/generated_script/xscript9426d0e_01.cpp', ['const float far = ::scale_fire::spawnFar();', 'floatOf(local2.items_0[3]) * far;', 'far * floatOf(local2.items_0[5]);']),
         ('src/x64/clean/own/script/spawning.cpp', ['const float kFar = ::scale_fire::spawnFar();', 'crossing = ray.from, corner[2];']),
         ('src/x64/clean/own/generated_ocean/hba1400_01.cpp', ['const float kFar = ::scale_fire::oceanExtent();']),
         ('src/x64/clean/own/scene/scene_walk.cpp', ['!unitClip && unitShader(shader), unitClip)', 'parameters.fadeZone, shader);']),
         ('src/x64/clean/own/camera_input/game_apply_camera_display_settings.cpp', ['exe::Camera_SetFarPlane(self->camera, ::scale_fire::settings().displayFar);']),
         ('src/x64/clean/own/weapons/scale_fire.h', ['kTorpedoBound = 50000.0f, kBigTorpedoBound = 250000.0f', 'kBorderReach = 50000.0f, kBigBorderReach = 300000.0f',
                                                     'kSpawnFar = 40000.0f;', 'kOceanExtent = 50000.0f, kBigOceanExtent = 400000.0f;'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
def main():
    out = os.path.join(C, 'obj', 't', 'scale_fire'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'scale_fire_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'scale_fire_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL big_map sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:                                              # the site check sees a number taken back
        if not sites(lambda f: (read(f) or '').replace('torpedo_world_bound()', '50000.0f') if 'weapon_more5_f' in f else read(f)): print('FAIL: site plant not caught'); return 1
    table = [os.path.join(HERE, 'guns.tsv'), os.path.join(HERE, 'mounts.tsv')]
    r = subprocess.run([exe] + table, capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe] + table + [p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-10s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('scale_fire: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
