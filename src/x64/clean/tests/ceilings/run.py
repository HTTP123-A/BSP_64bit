# run.py - builds and runs the offline test of the planes' ceilings (own/planes/ceiling_rules.h) and of the altitude scale (own/menu/shown_altitude.h).
#   python -B src/x64/clean/tests/ceilings/run.py            the test, the table and the places that use them (exit 0 = all hold)
#   python -B src/x64/clean/tests/ceilings/run.py --plant    then every plant must fail
import ctypes, os, re, subprocess, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['oneceiling', 'jetflag', 'shortrun', 'torpedo', 'strafe', 'low', 'threads', 'order', 'scale', 'digits']
OWN = 'src/x64/clean/own/'
# the places that run the rules: each must still be there
SITES = [(OWN + 'motion.cpp', ['r.ceiling = ceilings::ceilingOf(M<u32>(ctl + 8));', 'x32::m32(c.esp + 16), false, pc);']),
         (OWN + 'ai/bot_attack_run_ticks.cpp', ['double(tuning->ceiling) - kUnderCeiling - height', 'std::max(pilot->flight.get()->pitchLimit, ceilings::turn.fightHeight)']),
         (OWN + 'planes/ceilings.cpp', ['{::game::exe::fn::ai::PilotBot_Tick, &pilotTick,', 'IssueCommandToTarget, &playerOrder,', 'BuildLaunchSquadron, &launch,', 'BSP_HudPlaneEffectsScreen_Update, &planeEffects,',
                                        '~Turn() { turn = before_; }', 'ordersFor(cls->number,', 'fightHeight(flight.travelHeight,', 'fightCeiling(height,']),
         (OWN + 'planes/pilot_turn.h', ['inline thread_local PilotTurn turn;']), (OWN + 'shared/library_objects.h', ['if (ceilings::turn.settings) return ceilings::turn.settings;']),
         ('src/x64/clean/replace.cpp', ['    ceilings_install();\n']), ('src/x64/clean/linux/boot/rows.mk', ['BOOT_EXTRA+=own/planes/ceilings.cpp']), ('src/x64/clean/modules.json', ['"ceilings": {"own": "planes/ceilings.cpp"'])]
# what all threads share is read only: the settings (but for the ceiling that 60ABD0 spoils) and the squadron
SHARED_WRITE = re.compile(r'(?<!const )\bSquadron& |\b(?:general|flight)(?:->|\.)\w+ = |(?<!const )\bSettings\* const general')
def lost(read): return ['%s: writes what the other pilots read: %s' % (OWN + 'planes/ceilings.cpp', m) for m in SHARED_WRITE.findall(read(OWN + 'planes/ceilings.cpp'))] + ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES for w in want if w not in read(f)]
def main():
    out = os.path.join(C, 'obj', 't', 'ceilings'); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'ceilings_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'ceilings_test.cpp')], env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    text = {f: open(os.path.join(REPO, f), encoding='utf-8', newline='').read().replace('\r\n', '\n') for f, _ in SITES}
    if lost(text.get): print('FAIL sites:\n  ' + '\n  '.join(lost(text.get))); return 1
    extra = ['--plant'] if '--plant' in sys.argv else []
    if subprocess.run([sys.executable, '-B', os.path.join(REPO, 'tools', 'altitude', 'ceilings_table.py')] + extra).returncode: return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or not extra: return r.returncode
    missed = [p for p in PLANTS if subprocess.run([exe, p], capture_output=True).returncode != 1]
    missed += [w for f, want in SITES for w in want if not lost(lambda x: text[x].replace(w, '') if x == f else text[x])]
    ours = OWN + 'planes/ceilings.cpp'
    for bad in ('    general->ceiling = orders.ceiling;\n    g_tickNext(c);', '    flight.travelHeight = height;\n    g_tickNext(c);', '    Squadron& flight = at<Squadron>(squadron);\n    g_tickNext(c);'):
        if not lost(lambda x: text[x].replace('    g_tickNext(c);', bad) if x == ours else text[x]): missed.append(bad)
    print('FAIL: plants not caught: %s' % missed if missed else 'ceilings: %d plants caught' % (len(PLANTS) + sum(len(w) for _, w in SITES) + 3))
    return 1 if missed else 0
if __name__ == '__main__': sys.exit(main())
