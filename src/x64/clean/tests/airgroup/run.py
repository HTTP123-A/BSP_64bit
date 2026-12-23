# run.py - builds and runs the offline test of the carrier air group presets (own/planes/airgroup.h, MOD docs/proposals/airgroup_presets_1222.md)
# and checks the data rows (tools/airgroup/airgroup_data.py check). No game, no install.
#   python -B src/x64/clean/tests/airgroup/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/airgroup/run.py --plant    the test, then every plant must fail (player.py runs this form)
import ctypes, os, subprocess, sys
if os.name == "nt": ctypes.windll.kernel32.SetErrorMode(3)
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
OWN = 'src/x64/clean/own/'
# plants in airgroup.h (AIRGROUP_PLANTED): squadron above the hangar, rearm instant, fighters after the strike, one profile for all classes,
# a carrier class without defaults, a land plane counted as a carrier type
PLANTS = ['squad', 'instant', 'order', 'shared', 'nodefault', 'landok']
# the places in the game code that run the rules: each must still call them
SITES = [(OWN + 'planes/airgroup.cpp', ['compose(in, n, p.share, p.squad, out);', 'squadFor(p, role,', 'pickLoadout(cls, p.want[role])',
                                        'rearmSeconds(sh.look, look, settings().rearmScale)', 'schedule(b->crewFreeAt, t, cost)',
                                        'isSetup(b->launched, t, settings().setupSeconds)', 'launchOrder(views, n, target, strike)',
                                        'parse(g_profile, text);', 'format(g_profile)', 's.seconds = 0.0f;',
                                        'baseRole(numberOf(items[i]->cls.get()), true)', 'pickSlotClass(in, leftOfItem, n, role, true)']),
         (OWN + 'menu/airgroup_panel.cpp', ['game::planes::airgroupPanel(unit, lines, kLines)', 'write(w, i < n ? lines[i] : ""', 'game::planes::airgroupKey(unit, k == 3 ? 20 : (shift ? 11 + k : 1 + k))']),
         ('src/x64/clean/replace.cpp', ['    airgroup_install();\n', '    airgroup_panel_install();\n']),
         ('src/x64/clean/modules.json', ['"airgroup": {"own": "planes/airgroup.cpp"', '"airgroup_panel": {"own": "menu/airgroup_panel.cpp"'])]
def sites(read):
    return ['%s: lost "%s"' % (f, w.strip()) for f, want in SITES for w in want if w not in (read(f) or '')]
def main():
    out = os.path.join(C, 'obj', 't', 'airgroup'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'airgroup_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'airgroup_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return 1
    d = subprocess.run([sys.executable, '-B', os.path.join(REPO, 'tools', 'airgroup', 'airgroup_data.py'), 'check'] + (['--selftest'] if '--plant' in sys.argv else []),
                       capture_output=True, text=True)
    print(d.stdout.strip())
    if d.returncode: return 1
    read = lambda f: open(os.path.join(REPO, f), encoding='utf-8').read() if os.path.exists(os.path.join(REPO, f)) else None
    wrong = sites(read)
    if wrong: print('FAIL airgroup sites:\n  ' + '\n  '.join(wrong)); return 1
    if '--plant' in sys.argv:
        for file, want in SITES:
            for w in want:
                if not sites(lambda f: (read(f) or '').replace(w, '') if f == file else read(f)): print('FAIL: site plant not caught: %s "%s"' % (file, w.strip())); return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True)
        if q.returncode != 1: missed.append(p)
        print('plant %-9s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('airgroup: %d plants caught' % len(PLANTS)); return 0
if __name__ == '__main__':
    sys.exit(main())
