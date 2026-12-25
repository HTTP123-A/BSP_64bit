# run.py - Linux: a game folder and a save folder with accents or other letters in their names are found and used as they are (runtime/paths.cpp).
#   python -B src/x64/clean/tests/host_paths/run.py [--plant]      exit 0 = holds. Windows: the start program refuses such folders with a message, nothing to test.
# Until 24.12 the start's bytes were encoded a second time: "Jeux \u00e9t\u00e9" was looked for under another name, the game folder was not there for the guest and saves
# went into a folder with a broken name.
# Also the game's Documents folder on a first start (imports/imp_system.cpp ansi_folder): it was made behind the back of the folder lists and stayed "not found".
#   --plant: the double encoding, and the folder made without telling the lists.
import os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); X = os.path.dirname(os.path.dirname(os.path.dirname(HERE))); OUT = os.path.join(X, 'clean', 'obj', 't', 'host_paths')
if os.name == 'nt': print('HOST_PATHS OK (Windows: nothing to test)'); sys.exit(0)
def build(paths, name, system=X + '/imports/imp_system.cpp'):
    exe = os.path.join(OUT, name); os.makedirs(OUT, exist_ok=True)
    r = subprocess.run(['g++', '-std=c++20', '-O1', '-w', '-pthread', '-fnon-call-exceptions', '-no-pie', '-include', X + '/clean/linux/native/compat_gcc.h', '-I' + X + '/clean/linux/boot/inc', '-I' + X, '-I' + X + '/runtime', '-I' + X + '/imports', '-I' + X + '/clean/linux/boot', '-o', exe,
                        HERE + '/host_paths_test.cpp', paths, system, X + '/imports/linux/file_posix.cpp', '-Wl,--unresolved-symbols=ignore-all'], capture_output=True, text=True)
    if r.returncode: sys.exit('HOST_PATHS FAIL: does not compile\n' + r.stderr[-3000:])
    return exe
def fly(exe):
    bad = 0
    for word in ('plain', 'Jeux \u00e9t\u00e9', '\u0418\u0433\u0440\u044b', '\u30b2\u30fc\u30e0'):
        with tempfile.TemporaryDirectory(dir=OUT) as t:
            game, save = os.path.join(t, word + ' game'), os.path.join(t, word + ' saves'); os.makedirs(game + '/scripts'); open(game + '/scripts/mission.lua', 'w').close()
            r = subprocess.run([exe, game, save], capture_output=True, text=True, errors='replace'); left = sorted(os.listdir(t))
            ok = r.returncode == 0 and left == sorted([word + ' game', word + ' saves']); bad += not ok
            if not ok: print('  %s: %s, folders %s' % (word, r.stdout.strip().splitlines()[-1:], left))
    return bad
# std::filesystem::path made from the wide text of path_map / overlay_dir throws on Linux at the first letter outside ASCII: fposix::utf8 or _wfopen instead
def throwing(read=lambda p: open(p, encoding='latin1').read()):
    hits = []
    for top in ('imports', 'runtime', 'clean/own'):
        for d, _, fs in os.walk(os.path.join(X, top)):
            for f in fs:
                if f.endswith(('.cpp', '.h', '.inc')) and 'tests' not in d: hits += ['%s:%d' % (os.path.relpath(os.path.join(d, f), X), n) for n, l in enumerate(read(os.path.join(d, f)).split('\n'), 1)
                    if re.search(r'filesystem::|\bfs::', l.split('//')[0]) and re.search(r'path_map\(|overlay_dir\(|game_dir\(', l) and 'utf8(' not in l]
    return hits
# a name with "\\" in it opened by a call that does not turn it into "/" is never there on Linux (_fsopen, _wfopen and the ini calls do): hydro.cpp read
# clean\\replace.ini with std::fopen, so [turnloss] enabled=1 of the package was not seen and no ship lost speed in a turn there, until 24.12
def backslash(read=lambda p: open(p, encoding='latin1').read()):
    hits = []
    for top in ('runtime', 'clean', 'imports'):
        for d, _, fs in os.walk(os.path.join(X, top)):
            if re.search(r'/(tests|linux|obj|gen_src)(/|$)', d[len(X):]): continue
            for f in fs:
                if f.endswith(('.cpp', '.h', '.inc')): hits += ['%s:%d' % (os.path.relpath(os.path.join(d, f), X), n) for n, l in enumerate(read(os.path.join(d, f)).split('\n'), 1)
                    if re.search(r'(\bfopen|\b[io]?fstream\s*\w*|\bfopen_s)\s*\([^;]*"[^"]*\\\\[^"]*"', l.split('//')[0])]
    return hits
main = X + '/runtime/paths.cpp'; bad = fly(build(main, 'host_paths_test')); w = throwing() + backslash(); bad += len(w)
print('HOST_PATHS %s' % ('OK' if not bad else 'FAIL %d %s' % (bad, w)))
if '--plant' in sys.argv:
    t = open(main, newline='').read(); assert t.count('= hostBytes(base)') == 1 and t.count('? hostBytes(overlay)') == 1
    p = os.path.join(OUT, 'paths_planted.cpp'); open(p, 'w', newline='').write(t.replace('= hostBytes(base)', '= H(base)').replace('? hostBytes(overlay)', '? H(overlay)').replace('#include "', '#include "%s/runtime/' % X))
    n = fly(build(p, 'host_paths_planted')); print('plant (encoded twice): %s' % ('CAUGHT' if n == 3 else 'MISSED')); bad += n != 3
    s = X + '/imports/imp_system.cpp'; t = open(s, newline='').read(); a = '    paths_rescan();'; assert t.count(a) == 1
    p = os.path.join(OUT, 'system_planted.cpp'); open(p, 'w', newline='').write(t.replace(a, '').replace('#include "imp.h"', '#include "%s/imports/imp.h"' % X))
    n = fly(build(main, 'host_paths_planted2', p)); print('plant (the lists not told): %s' % ('CAUGHT' if n == 4 else 'MISSED')); bad += n != 4
    n = throwing(lambda p: open(p, encoding='latin1').read().replace('fposix::utf8(overlay_dir())', 'overlay_dir()')); print('plant (a path from wide text): %s' % ('CAUGHT' if len(n) == 1 else 'MISSED')); bad += len(n) != 1
    n = backslash(lambda p: open(p, encoding='latin1').read().replace('_fsopen("clean\\\\replace.ini", "r", 0x40);   // as', 'std::fopen("clean\\\\replace.ini", "r");   // as')); print('plant (std::fopen of a name with "\\"): %s' % ('CAUGHT' if len(n) == 1 else 'MISSED %s' % n)); bad += len(n) != 1
sys.exit(bool(bad))
