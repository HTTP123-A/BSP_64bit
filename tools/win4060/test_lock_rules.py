"""test_lock_rules.py - review4: rules of the machine lock (lock v2) that need no machine and no Windows. Temp folders only.

  python -B tools/win4060/test_lock_rules.py      exit 0 = every rule holds
  two       two reclaimers read the same dead holder; the first takes the lock; the second must not move the new holder's lock away
  playing   lease over and holder gone, but the heartbeat is fresh (the run still plays): not reclaimed; quiet for BSP_STUCK_S: reclaimed
  writing   the answer read while owner.txt is being written has no HELD line: held, never FREE
  pid       a stuck flight without a start time on record: the lock is reclaimed, the process that has the pid now is not killed
  sync      w4060_sync.sh on win4060 holds the lock of win4060_2, too (M_SHARE: it flies on the same game data); busy = no sync
  release   the release kit reads game data and packages of win4060_2 where w4060_run.sh does (M_SHARE), its runs under its own root
  plant     lock_scope_check.py --plant without the old commits must not say caught
  launcher  the one-start lock's last error is read before a temporary string is freed (launcher.cpp's own lines, fake Windows; needs g++)"""
import os, re, shutil, socket, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.normpath(os.path.join(HERE, '..', '..')); TMP = tempfile.mkdtemp(prefix='lock_rules_')
os.environ.update(LENOVO_SSH='t@fake', BSP_LOCK_STATE=TMP + '/state', SSHGUARD_DIR=TMP + '/rate')
sys.path.insert(0, os.path.join(HERE, '..', 'lenovo')); import lenovo_lock as L
BASH = next((b for b in ('C:/Program Files/Git/bin/bash.exe', 'C:/Program Files/Git/usr/bin/bash.exe') if os.path.exists(b)), 'bash')   # Git Bash, never WSL's
bad = []
NOW = 2_000_000
ME = socket.gethostname()


def check(ok, what): print('%s %s' % ('ok  ' if ok else 'FAIL', what)); ok or bad.append(what)


class Remote:
    """the lock folder as the scripts of lenovo_lock.py see it: only the first word of owner.txt matters here"""
    def __init__(s, held): s.held = held
    def ps(s, script, timeout=None, tries=2):
        if 'Rename-Item' not in script: raise AssertionError('unexpected script: ' + script[:80])
        want = re.search(r"-eq '(\w+)'", script)                              # moves only the lock of this token; without the test: any lock
        if s.held and (not want or s.held == want[1]): s.held = None; return 0, 'MOVED'
        return 0, 'OTHER'


def info(token, pid, start, beat, lease, kind, game=0): return {'held': [token, 'x', ME, str(pid), str(NOW - start), str(NOW - beat), str(NOW + lease), kind], 'now': NOW, 'game': game, 'old': '-'}


def two():
    L.start_of = lambda pid: None                                            # the holder is dead
    old = info('aaa', 77, 9000, 9000, -100, 'S'); r = Remote('aaa'); L.ps = r.ps
    check(L.reclaim(old) == 'lease' and r.held is None, 'two: the first reclaimer moves the dead lock aside')
    r.held = 'bbb'; again = L.reclaim(old)
    check(r.held == 'bbb' and again is None, "two: the second one, late with the same reading, leaves the new holder's lock")


def playing():
    L.start_of = lambda pid: None
    check(L.judge(info('aaa', 77, 9000, 30, -100, 'F', game=1))[2] is None, 'playing: heartbeat 30 s old: not reclaimed')
    check(L.judge(info('aaa', 77, 9000, L.STUCK_S + 60, -100, 'F'))[2] == 'lease', 'playing: quiet for longer than BSP_STUCK_S: reclaimed')


def writing():
    h = L._parse('GAME 1\nNOW %d\nOLD -' % NOW); check(L.judge(h)[0] == 'HELD', 'writing: no HELD line and no FREE line = held')
    check(L.judge(L._parse('HELD \nGAME 1\nNOW %d\nOLD -' % NOW))[0] == 'HELD', 'writing: an empty owner = held')
    check(L.judge(L._parse('FREE\nGAME 0\nNOW %d\nOLD -' % NOW))[0] == 'FREE', 'writing: FREE = free')


def pid():
    import json
    killed = []; L.kill_tree = killed.append; L.start_of = lambda pid: 5000
    stuck = info('aaa', 77, 9000, 9000, 500, 'F')
    r = Remote('aaa'); L.ps = r.ps; shutil.rmtree(L.STATE, ignore_errors=True)
    check(L.reclaim(stuck) == 'stuck' and not killed, 'pid: no start time on record: reclaimed, nothing killed')
    r.held = 'aaa'; os.makedirs(L.STATE, exist_ok=True)
    with open(L.note_path(), 'w') as f: json.dump({'token': 'aaa', 'wstart': 5000}, f)
    check(L.reclaim(stuck) == 'stuck' and killed == [77], 'pid: start time on record and equal: the stuck holder is killed')


def sync():
    d = TMP + '/sync'; os.makedirs(d + '/machines'); shutil.copy(HERE + '/machines/win4060.env', d + '/machines'); shutil.copy(HERE + '/machines/win4060_2.env', d + '/machines'); shutil.copy(HERE + '/machines/lg.env', d + '/machines')
    with open(HERE + '/machine.sh', 'rb') as f: t = f.read().replace(b'\r\n', b'\n')
    with open(d + '/machine.sh', 'wb') as f: f.write(t)
    body = r'''HERE=%s; G=$HERE; W4060_LOCK_TOKEN=outer; . "$HERE/machine.sh"; M_NAME=$1; M_ROOT=$2
python() { echo "$W4060_MACHINE [$W4060_LOCK_TOKEN] $3 $4" >> "$HERE/calls"; [ "$3" = acquire ] || return 0; [ -z "$BUSY" ] || return 3; echo tok1; }
share_locks sync:x; echo "rc $?"; free_share_locks''' % d.replace('\\', '/')
    def run(name, root, busy=''):
        with open(d + '/calls', 'w'): pass
        r = subprocess.run([BASH, '-c', body, 'x', name, root], capture_output=True, text=True, env=dict(os.environ, BUSY=busy, W4060_MACHINES_DIR=''))
        with open(d + '/calls') as f: return r.stdout.strip(), [re.sub(r' \[.*?\] ', ' ', c, count=1) if 'release' in c else c for c in f.read().split('\n') if c], r.stderr
    rc, calls, err = run('win4060', r'D:\test\w4060')
    check(rc == 'rc 0' and calls == ['win4060_2 [] acquire sync:x', 'win4060_2 release tok1'], "sync: win4060 holds win4060_2's lock, too: %s %s %s" % (rc, calls, err[-200:]))
    check(run('win4060', r'D:\test\w4060', '1')[0] == 'rc 3', 'sync: win4060_2 busy: refused')
    check(run('lg', r'C:\BSP_hidden')[:2] == ('rc 0', []), 'sync: a machine whose data nobody shares takes no other lock')
    with open(HERE + '/w4060_sync.sh', encoding='utf-8') as f: s = f.read()
    check(0 < s.find('share_locks "sync:$M_NAME" ||') < s.find('Move-Item'), 'sync: w4060_sync.sh takes them before it moves a file')


def release():
    sys.path.insert(0, ROOT + '/tools/release'); import flights
    flights.cfg = lambda k: [HERE.replace('\\', '/')] if k == 'flight_tools' else TMP
    asked = []; m = flights.Machine('win4060_2'); m.ps = lambda text: asked.append(text) or 'True aged 1'; flights.pkg_id = lambda p: 'abc'
    m.manifest(); m.prepare('x'); m.ran('RUN')
    check(r"'D:\test\w4060\game\_sync_manifest.txt'" in asked[0] and r"'D:\test\w4060\pkg_abc\BSP64" in asked[1] and r'D:\test\w4060_2\runs\RUN' in asked[-1], 'release: win4060_2: %s' % [a[:60] for a in asked])


def plant():
    for k in ('GIT_DIR', 'GIT_WORK_TREE', 'GIT_INDEX_FILE', 'GIT_COMMON_DIR'): os.environ.pop(k, None)   # set by a git hook: they would win over the folder (temp_git_check.py)
    d = TMP + '/plant'; os.makedirs(d); subprocess.run(['git', 'init', '-q', d], check=True)
    for f in ('lock_scope_check.py', 'w4060_run.sh'): shutil.copy(HERE + '/' + f, d)
    r = subprocess.run([sys.executable, '-B', d + '/lock_scope_check.py', '--plant'], capture_output=True, text=True)
    check(r.returncode == 1 and '\ncaught' not in '\n' + r.stdout, 'plant: no old commits here = not caught (exit %d)' % r.returncode)


STUB = r'''
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <new>
#include <string>
using S = std::wstring; using HANDLE = void*; enum { TRUE = 1, ERROR_ALREADY_EXISTS = 183 };
static unsigned g_error; static S g_name, root; static bool g_there; static std::string g_ini; static int g_failed;
void* operator new(size_t n) { return malloc(n); }
void operator delete(void* p) noexcept { free(p); g_error = 0; }          // Windows may set the last error in any call that succeeds, HeapFree too
void operator delete(void* p, size_t) noexcept { free(p); g_error = 0; }
static HANDLE CreateMutexW(void*, int, const wchar_t* n) { g_name = n; g_error = g_there ? ERROR_ALREADY_EXISTS : 0; return &g_name; }
static unsigned GetLastError() { return g_error; }
static std::string read(const S&) { return g_ini; }
static S wide(const std::string& s) { return S(s.begin(), s.end()); }
static std::map<std::string, std::string> ini(const std::string& t) { std::map<std::string, std::string> r; if (!t.empty()) r["instance"] = t; return r; }
static void fail(const S&) { ++g_failed; }
static void start(const char* i, bool there) { HANDLE only; g_ini = i; g_there = there; g_failed = 0;
@@
    (void)only; }
int main() {
    int bad = 0; const auto ck = [&](const char* i, bool there, const S& name) { start(i, there); if (g_name != name || g_failed != (there ? 1 : 0)) { ++bad; printf("instance '%s', %s: lock %ls, refused %d\n", i, there ? "a second start" : "first start", g_name.c_str(), g_failed); } };
    for (bool there : {false, true}) {
        ck("", there, L"Local\\BSP_x64_package"); ck("2", there, L"Local\\BSP_x64_package_instance_2"); ck("a\\b c", there, L"Local\\BSP_x64_package_instance_abc"); ck("\\ \xC3\xA9", there, L"Local\\BSP_x64_package");
        ck(std::string(300, 'x').c_str(), there, L"Local\\BSP_x64_package_instance_" + S(40, L'x')); }
    return bad ? 1 : 0;
}
'''


def launcher():
    if not shutil.which('g++'): print('SKIP launcher: no g++ here'); return
    with open(ROOT + '/src/x64/boot/launcher.cpp', encoding='utf-8') as f: src = f.read()
    a = src.index('    const std::string inst = '); b = src.index('\n', src.index('only = CreateMutexW(', a))
    with open(TMP + '/l.cpp', 'w', encoding='utf-8') as f: f.write(STUB.replace('@@', src[a:b]))
    r = subprocess.run(['g++', '-std=c++20', '-O0', '-w', TMP + '/l.cpp', '-o', TMP + '/l'], capture_output=True, text=True)
    if r.returncode: check(False, 'launcher: does not compile: ' + r.stderr[-500:]); return
    r = subprocess.run([TMP + '/l'], capture_output=True, text=True); check(r.returncode == 0, 'launcher: a second start is refused, names of the lock' + (': ' + r.stdout.strip() if r.returncode else ''))


if __name__ == '__main__':
    for f in (two, playing, writing, pid, sync, release, plant, launcher):
        try: f()
        except Exception as e: check(False, '%s: %s: %s' % (f.__name__, type(e).__name__, e))
    shutil.rmtree(TMP, ignore_errors=True)
    print('test_lock_rules: ' + ('FAIL (%d)' % len(bad) if bad else 'PASS')); sys.exit(1 if bad else 0)
