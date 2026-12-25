# run.py - builds and runs the offline test of the realism C++ items (own/weapons/realism.h, scale_fire.h torpedo_lead_cap) on the staged
# torpedo table torpedoes.tsv (MOD agents/sub/wave_2012/realism_stage, 22.12). No game, no install.
#   python -B src/x64/clean/tests/realism/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/realism/run.py --plant    the test, then every plant must fail (player.py runs this form)
# Linux: the same file with g++ (python3).
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
WINDOWS = os.name == 'nt'
if WINDOWS:
    import ctypes; ctypes.windll.kernel32.SetErrorMode(3)      # no fault window; the test program inherits it
    sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['open_full', 'lead12', 'always_fast', 'global_only', 'share_of_history', 'radar_night', 'night_hold', 'storm_hold', 'ring_full', 'shared_size', 'flash_late', 'no_lookout', 'no_answer', 'silent_chase', 'reach_old']   # one per item: open fire, torpedo lead, torpedo settings, submerged speed, sensors, night hold (B20.4), storm hold (I3), det2 map ring / radar size / gun flash / night lookout, ai2 missile reach
# the places that run the rules of realism.h (game code, not in the test): each must still call them
OWN = 'src/x64/clean/own/'
SITES = [(OWN + 'weapons/director/director_settings.cpp', ['group >= 4 && group <= 7 && isKind(kindShip)', '::realism::mainBattery(shot->shotClass->range, shooter->artilleryRange)) state.lastMainShot = now']),
         ('src/game/units/sensor/hook/hook/sensorshadow.cpp', ['settingsOf(director).lastMainShot', 'detection::factorsOf(pair)', 'day_clock::now(p.day);']),
         (OWN + 'generated_menu/h5a9db0_01.cpp', ['::realism::visionRing(float(value9)']),
         (OWN + 'ships/detection.cpp', ['f.radar = std::sqrt(realism::radarRatioSq(p.targetClass, p.signature))', 'realism::flashFactor(p.day, p.now, p.lastMainShot)', 'realism::lookoutFactor(p.observerClass, p.day)', 'now.distSq *= f.vision * f.vision']),
         (OWN + 'weapons/racks/launch.cpp', ['readFactors("RealismRadarSize", t.radarSize)', 'readFactors("RealismNightLookout", t.lookout)', 'readFactors("RealismNightSize", t.nightSize)']),
         (OWN + 'weapons/gunners.h', ['mayOpenFire(crew->unit, target, aim.distance, shell->range)', 'if (realism::isInFight(now, lastShot(unit), lastShot(target))) return true;', 'targetRuleOf(directorOfShip(unit)).isPrimary) return true;', '!own->approach.isWorthWaiting(static_cast<const Unit*>(target)->networkId, now, distance, range * share)']),
         (OWN + 'weapons/artillery_crew.h', ['if (!mayOpenFire(gun->unit, target, lengthOf(flat(point - positionOf(gun))), gun->ammunition->shot->range)) return true;']),   # H1: the crew that fires every big gun; the rule sat only in the other one, which no ship's gun uses
         (OWN + 'ai/gun_ring.cpp', ['openFireShare(ring) : 1.0f; share < 1.0f', 'randomBetween(openFire * realism::kHoldNear, openFire * realism::kHoldFar)', 'holdAtNight(ring, fighting(ring->ship())->longRange * share * realism::holdShareInLight(visionNow()))', 'return day_clock::now(clock) ? realism::sightNow(clock) : 1.0f;']),
         (OWN + 'ai/submarine_attack.cpp', ['const float kMostSeconds = ::scale_fire::settings().torpedoLeadCap;']),
         (OWN + 'weapons/torpedo_crew.h', ['realism::fireLong(gun, setting == realism::Setting::kLong)', 'isWaterFree(static_cast<Unit*>(static_cast<Entity*>(gun->parent)), plan, run, plan.speed)']),
         (OWN + 'weapons/shell_fire.h', ['realism::firesLong(gun) ? static_cast<ShotClass*>(const_cast<void*>(slow)) : normal']),
         (OWN + 'weapons/guns/unit_guns.cpp', ['realism::torpedoReach(shell)']),
         (OWN + 'weapons/gun.h', ['realism::torpedoReach(shot) : aa_layers::reachOf(shot', 'realism::settings().missileReach);']),
         (OWN + 'ships/motion.cpp', ['if (isSubmerged(ship)) throttle *= submergedShareOf(ship);']),
         (OWN + 'ai/submarine_attack.cpp', ['const float topSpeed = ::ships::speedAtDepth(brain->submarine.get(), brain->type->topSpeed)']),
         (OWN + 'ai/tactics.cpp', ['::ships::speedAtDepth(sh, sh->type->topSpeed)']),
         (OWN + 'ships/depth_speed.cpp', ['realism::submergedFactor(classIdOf(ship), type != nullptr ? type->topSpeed : 0.0f, settings().submergedSpeed)']),
         (OWN + 'ships/detection.cpp', ['realism::sensorRangeFactor(realism::kVision, p.day)', 'if (e->raw == realism::kRadar) now.distSq *= f.radar * f.radar;']),
         (OWN + 'weapons/racks/launch.cpp', ['if (realism::settings().any() || sub_realism::settings().any()) readRealismTables();', 'if (realism::settings().torpedoSettings) readTorpedoSetting(id, cls);'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')]
def main():
    out = os.path.join(C, 'obj', 't', 'realism'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'realism_test.exe')
    source = os.path.join(HERE, 'realism_test.cpp')
    if WINDOWS: cmd = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, source]
    else: cmd = ['g++', '-std=c++20', '-O1', '-ffp-contract=off', '-Wall', '-Wextra', '-Werror', '-Wno-unknown-pragmas', '-pthread', '-o', exe, source]
    r = subprocess.run(cmd, env=toolchain.env() if WINDOWS else None, capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('mbcs' if WINDOWS else 'utf-8', 'replace')[-3000:]); return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL realism sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:                                              # the site check sees a call taken out
        if not sites(lambda f: (read(f) or '').replace('if (!mayOpenFire(gun->unit, target', '') if f.endswith('artillery_crew.h') else read(f)): print('FAIL: site plant not caught'); return 1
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
