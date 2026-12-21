# subst_compile.py - check (21.12, the watch build of B10.106 stopped in game_world): every module whose source a SUBST rule changes compiles.
# A rule writes C++ into the old ports (src/x64/clean/subst_*.py); when an owner loses a member (CameraLens +178 went back to the camera, d2ea14adf) a rule
# can still name it, and only the module compile shows it. player.py names does not compile modules, so this check does.
#   python -B tools/checks/subst_compile.py              overlay, then every port module (modules.json "src") that includes a file a rule names; exit 1 = one fails
#   python -B tools/checks/subst_compile.py --selftest   the same, then a planted rule that names a member CameraLens does not have must fail game_world
# A module whose preprocessed text is the same as at its last good compile is not compiled again (out/subst_compile.json). Compiles go through port.py
# (its lock: 2 compilers in all lanes, idle priority). The overlay, the wraps and the objects lie under out/subst_compile (port.lay): a check leaves the source tree
# as it found it, ignored files too (21.12: a clean/gen_src left by a check made fixed_limits fail and release.py refuse); --selftest asserts that.
import hashlib, importlib.util, json, os, re, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
C = R + '/src/x64/clean'; CACHE = R + '/out/subst_compile.json'; WORK = R + '/out/subst_compile'
def tree():
    """git status of src/, ignored files included: what a check must leave as it found it"""
    return subprocess.run(['git', 'status', '--porcelain', '--ignored', '--untracked-files=all', '--', 'src'], cwd=R, capture_output=True, text=True).stdout

def load_port():
    spec = importlib.util.spec_from_file_location('port_for_subst', C + '/port.py')
    port = importlib.util.module_from_spec(spec); spec.loader.exec_module(port)   # __name__ is not __main__: nothing runs
    return port

def touched(port):
    """the files the rules change, as gen_src paths in lower case with forward slashes"""
    return {('/'.join(port.G.replace('\\', '/').split('/')) + '/' + f.replace('\\', '/').lstrip('/')).lower() for f, _, _ in port.SUBST}

def included(port, name):
    """(text, set of files) of the preprocessed source of a port module"""
    m = port.MOD[name]; src = port.gen(m['src'])
    r = port.cl([x for x in port.flags(m) if x != '/c'] + ['/E', src])
    text = r.stdout.decode('latin1')
    files = {f.replace('\\\\', '/').replace('\\', '/').lower() for f in re.findall(r'^#line \d+ "([^"]+)"', text, re.M)}
    return text, files

def check(port, cache, use_cache=True, only=None):
    bad = []; want = touched(port); done = 0
    for name, m in port.MOD.items():
        if 'src' not in m or only and name not in only: continue
        text, files = included(port, name)
        if not text: bad.append('%s: the preprocessor gives nothing' % name); continue
        hit = sorted(f for f in files if any(f.endswith(w.split('/gen_src/', 1)[-1]) for w in want))
        if not hit: continue
        digest = hashlib.sha1(text.encode('latin1')).hexdigest()
        if use_cache and cache.get(name) == digest: continue
        n, _, err = port.build(name); done += 1
        if err: bad.append('%s (rules in %s): %s' % (name, ', '.join(os.path.basename(h) for h in hit[:3]), err.strip()[:600])); cache.pop(name, None)
        else: cache[name] = digest
    return bad, done

def main(argv):
    port = load_port()
    if not port.CL: print('subst_compile: no MSVC environment (src/x64/proto/env64.txt)'); return 2
    before = tree(); port.lay(WORK)
    cache = json.load(open(CACHE)) if os.path.exists(CACHE) else {}
    port.overlay()
    bad, done = check(port, cache)
    os.makedirs(os.path.dirname(CACHE), exist_ok=True); json.dump(cache, open(CACHE, 'w'), indent=0)
    for b in bad: print('FAIL', b)
    print('subst_compile: %d modules compiled now, %d fail' % (done, len(bad)))
    if '--selftest' in argv and not bad:
        rule = ('game_world\\src\\gw_world4.h', r'#include "gw_world3.h"', '#include "own/camera_input/lens.h"\n#include "gw_world3.h"\ninline void plantedDraw(unsigned a) { ::optics::atAddress(a).draw = 0.0f; }')
        port.SUBST.append(rule); port.overlay()
        planted, _ = check(port, {}, use_cache=False, only={'game_world'})
        port.SUBST.remove(rule); port.overlay()
        if any(p.startswith('game_world') and 'draw' in p and 'not a member' in p for p in planted): print('subst_compile selftest: ok (a rule that names a member the owner lacks fails game_world)')
        else: bad.append('plant not caught: a rule that names CameraLens::draw'); print(bad[-1])
    if '--selftest' in argv:
        after = tree()
        if after != before: bad.append('the check changed the source tree: %s' % ' '.join(sorted(set(after.splitlines()) ^ set(before.splitlines())))[:600]); print(bad[-1])
        probe = C + '/out_tree_plant.json'                                  # plant: an ignored file in clean/ (out_*), as the overlay's report and gen_src lay before port.lay
        open(probe, 'w').close(); caught = tree() != after; os.remove(probe)   # the one file the plant made
        if caught: print('subst_compile selftest: ok (a file the check leaves in the source tree is seen)')
        else: bad.append('plant not caught: a file left in src/x64/clean'); print(bad[-1])
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv))
