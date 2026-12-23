# run.py - builds and runs the offline test of the realism C++ items (own/weapons/realism.h, scale_fire.h torpedo_lead_cap) on the staged
# torpedo table torpedoes.tsv (MOD agents/sub/wave_2012/realism_stage, 22.12). No game, no install.
#   python -B src/x64/clean/tests/realism/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/realism/run.py --plant    the test, then every plant must fail (player.py runs this form)
import ctypes
ctypes.windll.kernel32.SetErrorMode(3)
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['open_full', 'lead12', 'always_fast', 'global_only', 'radar_night', 'night_hold', 'ring_full', 'shared_size', 'flash_late', 'no_lookout', 'reach_old']   # one per item: open fire, torpedo lead, torpedo settings, submerged speed, sensors, night hold (B20.4), det2 map ring / radar size / gun flash / night lookout, ai2 missile reach
# the places that run the rules of realism.h (game code, not in the test): each must still call them
OWN = 'src/x64/clean/own/'
SITES = [(OWN + 'weapons/director/director_settings.cpp', ['group >= 4 && group <= 7 && isKind(kindShip)', '::realism::mainBattery(shot->shotClass->range, shooter->artilleryRange)) state.lastMainShot = now']),
         (OWN + 'lanec_planes/xplanes4011d0_01.cpp', ['settingsOf(director).lastMainShot']),
         (OWN + 'generated_menu/h5a9db0_01.cpp', ['::realism::visionRing(float(value9)']),
         (OWN + 'lanec_planes/xplanes4011d0_01.cpp', ['rangeSq[::realism::kRadar] = ::realism::radarRatioSq', '::realism::flashFactor(day, clock->fireMax', '::realism::lookoutFactor(child_538->classId', 'rangeSq[::realism::kVision] *= visual * visual']),
         (OWN + 'weapons/racks/launch.cpp', ['readFactors("RealismRadarSize", t.radarSize)', 'readFactors("RealismNightLookout", t.lookout)', 'key("RealismSensorEnv")']),
         (OWN + 'weapons/gunners.h', ['aim.distance < shell->range * openFireShare(crew->unit, target)']),
         (OWN + 'ai/gun_ring.cpp', ['openFireShare(ring) : 1.0f; share < 1.0f', 'randomBetween(openFire * realism::kHoldNear, openFire * realism::kHoldFar)', 'longRange * share * realism::holdShareInLight(visionNow())']),
         (OWN + 'ai/submarine_attack.cpp', ['const float kMostSeconds = ::scale_fire::settings().torpedoLeadCap;']),
         (OWN + 'weapons/torpedo_crew.h', ['realism::fireLong(gun, setting == realism::Setting::kLong)', 'isWaterFree(static_cast<Unit*>(static_cast<Entity*>(gun->parent)), plan, run, plan.speed)']),
         (OWN + 'weapons/shell_fire.h', ['realism::firesLong(gun) ? static_cast<ShotClass*>(const_cast<void*>(slow)) : normal']),
         (OWN + 'weapons/guns/unit_guns.cpp', ['realism::torpedoReach(shell)']),
         (OWN + 'weapons/gun.h', ['realism::torpedoReach(shot) : shot->range', 'realism::settings().missileReach);']),
         (OWN + 'ships/motion.cpp', ['throttle *= realism::submergedFactor(classIdOf(ship), settings().submergedSpeed)']),
         (OWN + 'lanec_planes/xplanes4011d0_01.cpp', ['::realism::sensorRangeFactor(raw, day)', 'distSq * (child_0->field_10 < 3u ? rangeSq[child_0->field_10] : 1.0f)']),
         (OWN + 'weapons/racks/launch.cpp', ['if (realism::settings().any() || sub_realism::settings().any()) readRealismTables();', 'if (realism::settings().torpedoSettings) readTorpedoSetting(id, cls);'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
def main():
    out = os.path.join(C, 'obj', 't', 'realism'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'realism_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'realism_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL realism sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:                                              # the site check sees a call taken out
        if not sites(lambda f: (read(f) or '').replace('* openFireShare(crew->unit, target)', '') if f.endswith('gunners.h') else read(f)): print('FAIL: site plant not caught'); return 1
    table = os.path.join(HERE, 'torpedoes.tsv')
    r = subprocess.run([exe, table], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, table, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-12s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('realism: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
