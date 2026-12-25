"""helper_try.py NAME - one small unit compiled on a helper PC of local.json and here, compared byte for byte (24.12): is the helper entry right,
does it work from RAM, how long does its start take? No build, no tree of the game is sent.
  python -B tools/build/helper_try.py a40 [--worker PATH] [--shm FOLDER]      exit 0 = the same bytes, 1 = other bytes / failed, 2 = refused (why)"""
import base64, hashlib, json, os, subprocess, sys, threading, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import toolchain
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = '#include <vector>\n#include <string>\n#include <windows.h>\nnamespace { struct Hidden { virtual ~Hidden() {} int v = 3; }; Hidden h; }\n' \
      'int helperTry(const std::string& s) { std::vector<int> a(s.size(), h.v); int n = 0; for (int x : a) n += x; return n + (int)GetTickCount() * 0; }\n'


def main(a):
    opt = lambda k, d: a[a.index(k) + 1] if k in a else d
    c = next(h for h in json.load(open(REPO + '/local.json'))['helpers'] if h['name'] == a[0]); env = toolchain.env(); cl = toolchain.tool("cl.exe")
    d = os.path.join(REPO, 'out', 'helper_try').replace('/', '\\'); os.makedirs(d, exist_ok=True); src, obj = d + '\\try.cpp', d + '\\try.obj'
    open(src, 'w', newline='\n').write(SRC); cmd = [cl, '/nologo', '/c', '/O2', '/EHsc', '/std:c++17', '/Brepro', '/Fo' + obj, src]
    if subprocess.run(cmd, cwd=d, env=env, capture_output=True).returncode: print('the local compile failed'); return 1
    here = open(obj, 'rb').read(); k = os.path.dirname(cl)
    md5 = {k + '\\' + f: hashlib.md5(open(k + '\\' + f, 'rb').read()).hexdigest() for f in ('cl.exe', 'c1.dll', 'c1xx.dll', 'c2.dll')}
    first = {'proto': 2, 'env': {x: v for x, v in env.items() if x.upper() in ('INCLUDE', 'LIB')}, 'md5': md5, 'host': os.environ['COMPUTERNAME'], 'tree': {src: hashlib.sha1(SRC.encode()).hexdigest()}}
    t0 = time.time(); p = subprocess.Popen(c['ssh'] + ['nice -n 19 python3 -u %s %s %s %s %d %s %s %s' % (opt('--worker', c['worker']), c['root'], c['wine'], c['prefix'], 2, c.get('maxload', 0),
                                           opt('--shm', c.get('shm', '-')), c.get('shm_cap_gb', 6))], stdin=subprocess.PIPE, stdout=subprocess.PIPE, creationflags=0x08000000)
    w = threading.Timer(600, p.kill); w.daemon = True; w.start()
    def say(x): p.stdin.write((json.dumps(x) + '\n').encode()); p.stdin.flush()
    def hear(): return next((json.loads(l) for l in p.stdout if l.lstrip().startswith(b'{')), {'ok': False, 'why': ['no answer']})
    try:
        say(first); r = hear()
        if r.get('need'):
            import io, tarfile
            b = io.BytesIO(); t = tarfile.open(fileobj=b, mode='w:gz'); [t.add(x, arcname=x[3:].replace('\\', '/')) for x in r['need']]; t.close(); say({'tar': base64.b64encode(b.getvalue()).decode()})
        r = hear() if 'need' in r else r
        if not r.get('ok'): print('%s: refused after %.0f s: %s' % (a[0], time.time() - t0, r.get('why'))); return 2
        print('%s: ready after %.0f s, RAM: %s' % (a[0], time.time() - t0, r.get('ram') or 'no (%s)' % r.get('disk_why'))); t1 = time.time()
        say({'id': 1, 'cmd': cmd, 'cwd': d, 'files': {src: base64.b64encode(SRC.encode()).decode()}}); r = hear()
        there = base64.b64decode(next((v for x, v in r.get('files', {}).items() if x.lower().endswith('.obj')), ''))
        print('unit: exit %s, %.1f s, %d bytes, %s' % (r.get('rc'), time.time() - t1, len(there), 'the same as here' if there == here else 'OTHER than here (%d bytes) %s' % (len(here), r.get('out', '')[-300:])))
        return 0 if there == here else 1
    finally:
        try: p.stdin.close(); p.wait(60)
        except (OSError, subprocess.TimeoutExpired): p.kill()


if __name__ == '__main__': sys.exit(main(sys.argv[1:]) if len(sys.argv) > 1 else __doc__)
