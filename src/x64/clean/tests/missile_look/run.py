# run.py - builds and runs the offline test of the looks of a missile (own/weapons/missiles/missile_look.h, missile_look_marks.h). No game, no install.
#   python -B src/x64/clean/tests/missile_look/run.py            the test and the places of the game code that must still use the rules
#   python -B src/x64/clean/tests/missile_look/run.py --plant    then every planted fault must be caught
import os, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build'))
M = 'own/weapons/missiles/'; LOOK, MARKS = M + 'missile_look.h', M + 'missile_look_marks.h'; TEST = 'tests/missile_look/missile_look_test.cpp'
# name -> file, text, what the fault makes of it
PLANTS = {
    'the booster burns a second too long': (LOOK, '{970, 3.0f,', '{970, 4.0f,'),
    'a SAM changes to a cruise look': (LOOK, '{973, kToTheEnd,', '{973, 5.0f,'),
    'a plane missile gets a booster': (LOOK, '{1000, 0.0f,', '{1000, 3.0f,'),
    'a motor that never started burns': (LOOK, 'if (!(secondsSinceMotorStart >= 0.0f)) return Stage::None;', ''),
    'the glow shrinks with the flame': (LOOK, 'std::max(fire.metres * focal / d, least)', 'std::max(fire.metres * focal / d, 0.1f * least)'),
    'the glow dies with the distance': (LOOK, 'kLeastShare = 0.45f', 'kLeastShare = 0.0f'),
    'the glow does not fall with the distance': (LOOK, '(1.0f + d / fire.halfAt)', '1.0f'),
    'a glow behind the camera': (LOOK, 'if (!(depth > 0.0f) || ', 'if ('),
    'a glow without bound at distance 0': (LOOK, 'const float d = std::max(depth, kClosest);', 'const float d = depth * kClosest;'),
    'a missile of a submarine is forgotten': (LOOK, 'vehicle == 994 || ', ''),
    'the glow at the nose': (LOOK, 'return -0.5f * metres;', 'return 0.5f * metres;'),
    'a glow at the end of the haze': (LOOK, 'if (hazeAt(haze, distance) <= kMostHaze) return distance;', 'if (distance > 0.0f) return distance;'),
    'a nearer glow is not made smaller': (MARKS, 'glow.metres *= share;', 'glow.metres *= share > 0.0f ? 1.0f : share;'),
    'an old owner takes the mark of another shot': (MARKS, 'if (row != kAnyRow && ', 'if (false && '),
    'a place given free cuts off what is behind it': (MARKS, 'places_[at].store(kGone, std::memory_order_release); ', 'places_[at].store(kEmpty, std::memory_order_release); '),
}
# the places of the game code that run the rules; without them the test proves nothing about the game
SITES = {
    M + 'rocket_step.cpp': ['weapons::missile::look::stepped(addressOf(self), x1);'],
    M + 'missile_inbox.cpp': ['look::ended(rocket);'],
    M + 'missile_flight.cpp': ['look::idInList.store('],
    M + 'missile_look.cpp': ['onStep.store(step', 'onPicture.store(picture', 'onEnd.store(end', 'onPlanePicture.store(planePicture', 'stageOf(s.vehicle, s.burned) == Stage::Cruise', 'changeAirTrail(&self->flight, cruise);', 'last->to = kLevelToThePoint;', 'marks[row].isBehindLand.store(', 'world.forward * tailOf(metresOf(s.vehicle)));\n    if (!isLineDue', 'missile.effectCount, world, {0.0f, 0.0f, 0.0f});', 'glowModels.put(model, row)', '"MSL look %c%.0f: vehicle %d age'],
    'own/weapons/shots/bomb_picture.h': ['if (seconds < kFixedStep) missile::look::shown('],
    'own/weapons/shots/flight.cpp': ['void changeAirTrail(Flight* flight, Effect* description) {'],
    'own/effects/particle_layers.cpp': ['weapons::missile::look::forgetModel(', 'addMissileGlow(this, camera, glowRow);', 'findPicture("p_glow_add.tga")', 'look::drawnAt(haze, distance) / distance', 'model->world().place.v + Vec3{toTail[0]', 'opacity = std::max(opacity, kStillWalked);'],
    'own/planes/plane_body.cpp': ['    showMissile(p);', 'look::planeShown({'],
    'own/planes/plane_unit_instance_destruct.cpp': ['weapons::missile::look::ended('],
    'own/scene/scene_walk.cpp': ['weapons::missile::look::nodeDrawn(', 'kFadesInViewBits) && !isMissile)'],
    'modules.json': ['"missile_look": {"own": "weapons/missiles/missile_look.cpp"'],
}


def text(f): return open(os.path.join(C, f), encoding='utf-8').read()


def lost_sites(read): return ['%s: lost "%s"' % (f, w) for f, want in SITES.items() for w in want if w not in read(f)]


def build_and_run(folder, plant=None):                                   # -> (exit code of the test or None, text)
    for f in (LOOK, MARKS, TEST):
        t = text(f)
        if plant and plant[0] == f:
            if t.count(plant[1]) != 1: return None, 'the plant has no place in ' + f
            t = t.replace(plant[1], plant[2])
        os.makedirs(os.path.dirname(os.path.join(folder, f)), exist_ok=True); open(os.path.join(folder, f), 'w', encoding='utf-8').write(t)
    exe, src = os.path.join(folder, 'missile_look_test.exe'), os.path.join(folder, TEST)
    if os.name == 'nt':
        import toolchain
        cmd, env = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + folder + '\\', '/Fe' + exe, src], toolchain.env()
    else: cmd, env = [os.environ.get('CXX', 'g++'), '-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror', '-pthread', '-o', exe, src], None      # Linux: the same source
    r = subprocess.run(cmd, env=env, capture_output=True)
    if r.returncode: return None, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]
    r = subprocess.run([exe], capture_output=True, text=True, timeout=120); return r.returncode, r.stdout.strip()


def main():
    out = os.path.join(C, 'obj', 't', 'missile_look'); shutil.rmtree(out, ignore_errors=True)
    if lost_sites(text): print('FAIL missile_look sites:\n  ' + '\n  '.join(lost_sites(text))); return 1
    code, said = build_and_run(os.path.join(out, 'as_it_is')); print(said)
    if code != 0: return 1
    if '--plant' not in sys.argv: return 0
    bad = 0
    for f, want in SITES.items():
        for w in want:
            if not lost_sites(lambda g: text(g).replace(w, '') if g == f else text(g)): bad += 1; print('site plant %s "%s" -> NOT CAUGHT' % (f, w))
    print('site plants: %d, not caught: %d' % (sum(map(len, SITES.values())), bad))
    for i, (name, plant) in enumerate(PLANTS.items()):
        code, said = build_and_run(os.path.join(out, 'plant%d' % i), plant)
        if code is None: print('plant %-48s -> NOT BUILT: %s' % (name, said)); bad += 1; continue
        print('plant %-48s -> %s' % (name, 'caught (%s)' % said.splitlines()[0][:110] if code == 1 else 'NOT CAUGHT')); bad += code != 1
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
