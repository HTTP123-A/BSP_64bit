# ciws_rules.py - builds and runs ciws_rules_test.cpp: as it is (must pass) and with each planted fault in a copy of the rules (each must fail). No game, no install.
#   python -B src/x64/clean/tests/weapons/ciws_rules.py [battle [RELOAD SECONDS] | cost]        cl.exe on Windows, g++ elsewhere
import concurrent.futures, os, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
AA, R, S = os.path.join(C, 'own', 'weapons', 'aa'), 'ciws_rules.h', 'ciws_state.h'
PLANTS = [  # what breaks, file, text, instead
    ('missiles at this ship are like any other', R, 'return {kMissileAtUs, ', 'return {kInReach, '),
    ('the aim of a missile is not looked at', R, '(t.atUs || miss < r.missileMiss)', 'true'),
    ('attackers by distance, not by time', R, 'kAttackerFar, when + burden}', 'kAttackerFar, d * 0.01f + burden}'),
    ('waits for a far attacker', R, 'const bool soon = d - reach < r.soon * std::sqrt(speed2);', 'const bool soon = true;'),
    ('fires after planes that leave', R, 'return speed > 20.0f && d > 1.0f && ', 'return false && '),
    ('a Phalanx at boats', R, '(t.boat && !w.boats) || ', ''),
    ('boats before planes', R, '(t.boat ? 100.0f : 0.0f)', '(t.boat ? -100.0f : 0.0f)'),
    ('two mounts on one missile', R, '(t.shared ? 4.0f : 0.0f)', '0.0f'),
    ('swings between two targets', R, 'if (t[i].key == m.target) d.cost -= 1.0f;', 'if (t[i].key == m.target) d.cost += 1.0f;'),
    ('shoots through a friend', R, 'if (best < 0 || free(best)) break;', 'break;'),
    ('holds the burst on a friend', R, 'held = held && refused[k] != m.target;', '(void)k;'),
    ('no bursts', R, 'if (now - m.burstFrom < r.burst) return true;', 'return true;'),
    ('the magazine never empties', R, 'm.rounds -= static_cast<float>(spent);', '(void)spent;'),
    ('fires while it loads', R, 'if (m.reloading || m.rounds < 1.0f || !onTarget', 'if (!onTarget'),
    ('no loading in a lull', R, 'm.reloading || lull', 'm.reloading'),
    ('loads by steps, not by time', R, 'dt * full / reload', '0.1f * full / reload'),
    ('never goes to rest', R, 'return m.target == 0 && now - m.lastTarget >= r.hold;', '(void)m; (void)r; (void)now; return false;'),
    ('the speed of a missile is guessed', R, 'if (dt >= 0.1f) {', 'if (dt >= 1.0e9f) {'),
    ('no lead', R, 'const float t = length(at) / shotSpeed;', 'const float t = 0.0f;'),
    ('looks on after a kill only when it is due', R, 'm.nextLook = now; }   // it is gone', 'm.nextLook = now + 1.0f; }   // it is gone'),
    ('its own target counts as a sister\'s', S, ' && s->gun.load(std::memory_order_relaxed) != gun', ''),
    ('a new gun keeps the old magazine', S, 'if (s != nullptr && s->unit.load(std::memory_order_relaxed) == unit && ', 'if (s != nullptr && '),
    ('places are never free again', S, ' || age > 60.0f || age < 0.0f', ''),
]
def build(name, plant=None):
    """the test with its own copy of the rules -> path of the program or None"""
    out = os.path.join(C, 'obj', 't', 'ciws_rules', name); shutil.rmtree(out, ignore_errors=True)
    aa, test = os.path.join(out, 'own', 'weapons', 'aa'), os.path.join(out, 'tests', 'weapons'); os.makedirs(aa); os.makedirs(test)
    for f in ('aa_rules.h', R, S): shutil.copy(os.path.join(AA, f), aa)
    shutil.copy(os.path.join(HERE, 'ciws_rules_test.cpp'), test); source = os.path.join(test, 'ciws_rules_test.cpp')
    if plant:
        p = os.path.join(aa, plant[1]); t = open(p, encoding='utf-8').read()
        if t.count(plant[2]) != 1: print('ciws_rules: plant "%s": its text is there %d times' % (plant[0], t.count(plant[2]))); return None
        open(p, 'w', encoding='utf-8').write(t.replace(plant[2], plant[3]))
    exe = os.path.join(out, 'ciws_rules_test.exe'); env = None
    if os.name == 'nt':
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        env = toolchain.env(); command = [toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++20', '/EHsc', '/fp:precise', '/W3', '/Fo' + out + '\\', '/Fe' + exe, source]
    else: command = ['g++', '-std=c++20', '-O1' if plant else '-O2', '-Wall', '-Wextra'] + ([] if plant else ['-Werror']) + ['-o', exe, source]
    r = subprocess.run(command, env=env, capture_output=True, cwd=out)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-2500:]); return None
    return exe
def run(exe, *ask): r = subprocess.run([exe, *ask], capture_output=True, text=True, timeout=300); return r.returncode, r.stdout
def main():
    exe = build('clean')
    if not exe: print('ciws_rules: build failed'); return 1
    if len(sys.argv) > 1: print(run(exe, *sys.argv[1:])[1].strip()); return 0
    code, text = run(exe); print(text.strip())
    if code: print('ciws_rules: FAILED'); return 1
    def one(i):
        e = build('plant%d' % i, PLANTS[i]); return PLANTS[i][0], None if not e else run(e)
    missed = 0
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        for name, r in pool.map(one, range(len(PLANTS))):
            caught = r is not None and r[0] != 0; missed += not caught
            print('ciws_rules: plant "%s" %s' % (name, 'caught (%d checks)' % r[1].count('FAIL ') if caught else 'was NOT caught'))
    print('ciws_rules: %d of %d plants caught' % (len(PLANTS) - missed, len(PLANTS))); return missed != 0
if __name__ == '__main__': sys.exit(main())
