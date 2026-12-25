# run.py - formations pass the corners of their paths (own/ai/path_corner.h, called by captain_moves.cpp passMissedCorner): a leader and two followers
# sail thousands of corners with the game's real "point reached" step (0x7ADD70) and the real helm; every corner within length / speed + one circle.
#   python -B src/x64/clean/tests/formation_corner/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/formation_corner/run.py --plant    the test, then every plant must fail: the game's rule alone, the helm of the
#                                                                    flights, wrong numbers in the header, and every site of the game's code lost
import concurrent.futures, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
HEADER = 'src/x64/clean/own/ai/path_corner.h'
PLANTS = {   # name: (text of the header, what it becomes)
    'old rule':    ('return isMissed(east, north, heading, circle, reach) || (home && isReached(east, north, heading, reach));', 'return false && (home || isMissed(east, north, heading, circle, reach));'),
    'never home':  ('index == 0 && !goesOnward', 'index < 0 && !goesOnward'),
    'too eager':   ('kSure = 0.95f', 'kSure = 0.6f'),
    'too late':    ('kSure = 0.95f', 'kSure = 1.25f'),
    'one hand':    ('std::fabs(east * std::cos(heading) - north * std::sin(heading))', '(east * std::cos(heading) - north * std::sin(heading))'),
    'long reach':  ('length * 2.5f', 'length * 5.0f'),
    'wide circle': ('speed / std::fabs(yawRate) : 0.0f', '1.5f * speed / std::fabs(yawRate) : 0.0f'),
}
SITES = {    # the code of the game that the test copies or that has to call the rule
    'src/x64/clean/own/ai/captain_moves.cpp': [
        '    passMissedCorner(brain);\n', 'if (!ship || navigation.gear != kAhead || !navigation.goesAhead) return;', '|| isOnLastLeg(brain)) return;',
        'corner::circleOf(speedAhead(ship), ::ships::yaw::rateOf(ship, limit, speedAhead(ship)))', 'corner::reachOf(ship->halfLength, turnRadius(brain->type.get()))',
        'corner::isHome(cursor.mode, cursor.index, cursor.goesOnward != 0)', 'struct CursorView { u32 table, source; s32 index, mode; u8 goesOnward; };',
        'callVirtual<u32>(path, 2, {call<s32>(::game::exe::fn::scene::EntityCommand_PathCursorNextIndex, path)});'],
    'src/x64/clean/own/weapons/director/director_run.cpp': [
        'std::min(ship->length * 2.5f, callFloat(exe::fn::ship::turnRadius, ship->unitClass) * 1.2f)', '{&place, reach, isClosed, speedOf(ship), 0.5f, isBlocked}'],
    'src/x64/clean/own/ai/throttle_ceiling.cpp': ['* 1.2000000476837158)', '0.75f > share ? 0.75f : share > 1.0f ? 1.0f : share'],
    'src/x64/clean/own/ai/ship_drive.cpp': ['helm::rudder(navigation, error, classicRudder)', 'keepWithin(steering.rudder, -navigation->rudderLimit, navigation->rudderLimit)'],
    'src/x64/clean/own/ai/helm_law.cpp': ['math::rudder('],
}


def read(path):
    try:
        with open(os.path.join(REPO, path), encoding='utf-8') as f: return f.read()
    except OSError: return ''
def sites(texts): return ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES.items() for w in want if w not in texts[f]]


def compiler():
    """(command for a source, a program and a header; environment): MSVC on Windows, g++ on Linux."""
    include = [C] + [os.path.join(REPO, 'src', 'game', *p) for p in (('units', 'unit_entity', 'include'), ('units', 'unit_entity', 'src'), ('core', 'app_core', 'include'))]
    if os.name != 'nt': return (lambda src, exe, header: ['g++', '-std=c++20', '-O2', '-w', '-pthread', '-DPATH_CORNER_H="%s"' % header] + ['-I' + i for i in include] + ['-o', exe, src]), None
    sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
    return (lambda src, exe, header: [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O2', '/bigobj', '/W3', '/DPATH_CORNER_H="%s"' % header.replace('\\', '/')]
                                     + ['/I' + i for i in include] + ['/Fo' + exe[:-4] + '.obj', '/Fe' + exe, src]), toolchain.env()


def build_and_run(name, text, out, command, env, words=()):
    base = os.path.join(out, name.replace(' ', '_')); header, exe = base + '.h', base + '.exe'
    with open(header, 'w', encoding='utf-8') as f: f.write(text)
    r = subprocess.run(command(os.path.join(HERE, 'formation_corner_test.cpp'), exe, header), env=env, capture_output=True)
    if r.returncode: return 2, 'does not compile:\n' + (r.stdout + r.stderr).decode('mbcs' if os.name == 'nt' else 'utf-8', 'replace')[-3000:]
    q = subprocess.run([exe, *words], capture_output=True, text=True)
    return q.returncode, q.stdout.strip()


def main():
    out = os.path.join(C, 'obj', 't', 'formation_corner'); os.makedirs(out, exist_ok=True)
    command, env = compiler()
    texts, header = {f: read(f) for f in SITES}, read(HEADER)
    code, said = build_and_run('rules', header, out, command, env); print(said)
    lost = sites(texts)
    if lost: print('FAIL formation_corner sites:\n  ' + '\n  '.join(lost))
    if code != 0 or lost: return 1
    if '--plant' not in sys.argv: return 0
    missed = []
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        jobs = {'helm of the flights': pool.submit(build_and_run, 'classic', header, out, command, env, ['classic']),
                'the real rudder': pool.submit(build_and_run, 'real', header, out, command, env, ['real'])}
        for name, (old, new) in PLANTS.items():
            if header.count(old) != 1: missed.append(name + ' (its text is not in the header once)'); continue
            jobs[name] = pool.submit(build_and_run, name, header.replace(old, new), out, command, env, ['quick'])
        for name, job in jobs.items():
            code, said = job.result(); why = [l for l in said.split('\n') if l.startswith('FAIL')]
            print('plant %-20s -> %s' % (name, 'caught: ' + why[0] if code == 1 and why else 'NOT CAUGHT (%s) %s' % (code, said[-300:])))
            if code != 1: missed.append(name)
    places = 0
    for f, want in SITES.items():
        for w in want:
            places += 1
            if not sites({**texts, f: texts[f].replace(w, '')}): missed.append('site %s' % w)
    if missed: print('FAIL: plants not caught: ' + ', '.join(missed)); return 1
    print('formation_corner: %d rule plants and %d site plants caught' % (len(PLANTS) + 2, places)); return 0


if __name__ == '__main__':
    sys.exit(main())
