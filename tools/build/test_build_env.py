"""test_build_env.py - a bare player.py gets BSP_GAME_EXE and BSP_DLSS_SDK as the release kit does (24.12).   python -B tools/build/test_build_env.py
Temporary configuration; player.py is loaded in a child process (no step runs). Plant: the child without build_env.apply must fail."""
import json, os, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.dirname(HERE) + '/release']
import build_env
bad = []; T = tempfile.mkdtemp(prefix='bsp_env_').replace('\\', '/'); conf = T + '/release.json'
json.dump({'game_exe': 'X:/game/bsp_hybrid.exe', 'dlss_sdk': 'X:\\dlss\\'}, open(conf, 'w'))
WANT = {'BSP_GAME_EXE': 'X:/game/bsp_hybrid.exe', 'BSP_DLSS_SDK': 'X:/dlss'}
clean = {k: v for k, v in os.environ.items() if k not in WANT}; clean['BSP_RELEASE_CONFIG'] = conf


def check(name, got, want):
    if got != want: bad.append('%s: %s, expected %s' % (name, got, want))


def child(code, **env):
    r = subprocess.run([sys.executable, '-B', '-c', 'import sys, os, json; sys.path[:0] = %r; sys.argv = ["player.py", "link", "--experiment"]\n%s\n'
                        'print(json.dumps({k: os.environ.get(k) for k in ("BSP_GAME_EXE", "BSP_DLSS_SDK")}))' % (sys.path[:2], code)], env=dict(clean, **env), capture_output=True, text=True)
    return json.loads(r.stdout.strip().split('\n')[-1]) if r.returncode == 0 else r.stderr[-300:]


own = os.path.exists(os.path.dirname(os.path.dirname(HERE)) + '/assets/ref/bsp_hybrid.exe')      # a checkout with its own copy of the game exe keeps it
want = dict(WANT, BSP_GAME_EXE=None if own else WANT['BSP_GAME_EXE'])
check('bare player.py', child('import player'), want)
check('the kit', child('import kit; os.environ.update(kit.build_env())'), WANT)
check('what the caller set stays', child('import player', BSP_GAME_EXE='Y:/my.exe', BSP_DLSS_SDK='Y:/sdk'), {'BSP_GAME_EXE': 'Y:/my.exe', 'BSP_DLSS_SDK': 'Y:/sdk'})
check('no configuration', build_env.build_env(T, env={}), {})
json.dump({'dlss_sdk': 'Z:/sdk/'}, open(T + '/local.json', 'w')); check('dlss_sdk of local.json', build_env.build_env(T, env={}), {'BSP_DLSS_SDK': 'Z:/sdk'})
if child('import build_env; build_env.apply = lambda *a, **k: {}; import player') == want: bad.append('plant not caught: player.py that does not call build_env.apply')
print('\n'.join(bad) or 'test_build_env: ok (bare player.py = release kit; the caller\'s environment wins; plant caught)'); sys.exit(1 if bad else 0)
