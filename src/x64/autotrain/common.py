# common.py - folders, state file, log and process start of the automatic train. Nothing here knows a step.
import ctypes, ctypes.wintypes as W, hashlib, json, msvcrt, os, subprocess, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))          # the worktree "autotrain": tool, cache, trains
MAIN = os.path.join(os.path.dirname(ROOT), 'guest64')                       # the lead's worktree: read only for us
TREE = os.environ.get('TRAIN_TREE') or ROOT + '_wt'                                                         # worktree in which the branches are merged and built; beside the others, because scripts read ../../../migrate
CACHE = os.path.join(ROOT, 'obj', 'cache')
GENERATED_FROM = os.environ.setdefault('BSP_SRC', r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\world_readers\wt\src')      # what clean/port.py turns into gen_src


def places(key, sign):
    """folders from places.ini; the first that holds the file or folder sign counts"""
    with open(os.path.join(ROOT, 'autotrain', 'places.ini'), encoding='utf-8') as f:
        all_of = [l.strip().split('=', 1)[1] for l in f if l.startswith(key + '=')]
    return next((x for x in all_of if os.path.exists(os.path.join(x, sign))), all_of[0])


INSTALLED = places('installed', 'boot.exe')                                 # the last installed build: read only
OLD_SOURCE = os.environ.setdefault('BSP_SRC32', r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\src32')      # the 32-bit source, moved there on 14.12; the scripts of the tree read the same variable
if not os.path.exists(OLD_SOURCE + r'\config\game\bsp_ultra.ini'):
    OLD_SOURCE = os.environ['BSP_SRC32'] = r'C:\BSP\BSP_Source'               # before the move
BASH = r'C:\Program Files\Git\bin\bash.exe'
PLAYING = '/c/BSP/Battlestation Pacifics/MOD/tools/autotest/helpers/playing.sh'
HIDDEN, IDLE, LOW = 0x08000000, 0x40, 0x4000                                # LOW = below normal, for the short checks and the linker: at idle they starve while all lanes compile
os.environ['PYTHONUTF8'] = '1'

sys.path.insert(0, os.path.join(ROOT, 'boot'))
import run_lock                                                             # noqa: E402  (locks: obj/locks is a junction to the lead's folder)
run_lock.HOLD = os.path.join(MAIN, 'obj', 'HOLD.txt')                       # one HOLD for the whole PC
ALL_SLOTS = ['lead%d' % k for k in range(5)] + ['cl%d' % k for k in range(7)]      # 12 compilers


class _Slots:
    def __enter__(self):
        self.lock = run_lock.Lock(ALL_SLOTS)
        return self.lock.__enter__()

    def __exit__(self, *a):
        self.lock.__exit__()


if os.environ.get('LEAD') and os.environ.get('TRAIN_ALL_SLOTS'):             # only when the coordinator gave the whole PC to this train
    run_lock.cl = _Slots
assert os.path.samefile(os.path.join(ROOT, 'obj', 'locks'), os.path.join(MAIN, 'obj', 'locks')), 'obj/locks must be the folder of guest64'


class Stop(Exception):
    """the train cannot go on; the text goes into the report"""


def sha(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        while block := f.read(1 << 20):
            h.update(block)
    return h.hexdigest()


def read(path, default=''):
    try:
        with open(path, encoding='latin1') as f:
            return f.read().replace('\r', '')
    except OSError:
        return default


def write(path, text):
    """whole or not at all: a power cut never leaves half a file"""
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path + '.tmp', 'w', encoding='latin1', errors='replace', newline='\n') as f:
        f.write(text)
        f.flush()
        os.fsync(f.fileno())
    for _ in range(50):                                                     # a virus scanner may hold the old file
        try:
            return os.replace(path + '.tmp', path)
        except PermissionError:
            time.sleep(.1)
    raise Stop('cannot write ' + path)


class Train:
    """folder obj/trains/NAME with state.json: what is done is not done again after a restart"""
    def __init__(self, name):
        self.name, self.dir = name, os.path.join(ROOT, 'obj', 'trains', name)
        os.makedirs(self.dir, exist_ok=True)
        self.file = os.path.join(self.dir, 'state.json')
        self.state = json.loads(read(self.file) or '{}')

    def path(self, *parts):
        return os.path.join(self.dir, *parts)

    def get(self, key, default=None):
        return self.state.get(key, default)

    def set(self, **values):
        self.state.update(values)
        write(self.file, json.dumps(self.state, indent=1))

    def say(self, *words):
        line = time.strftime('%d.%m %H:%M:%S ') + ' '.join(str(w) for w in words)
        print(line.encode('ascii', 'replace').decode(), flush=True)
        with open(self.path('log.txt'), 'a', encoding='utf-8', errors='replace') as f:
            f.write(line + '\n')


def run(command, cwd=None, env=None, limit=None, flags=HIDDEN | IDLE):
    """a hidden helper program; returns (exit code, text). Never used for boot.exe"""
    r = subprocess.run(command, cwd=cwd, env=env, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, creationflags=flags, timeout=limit)
    return r.returncode, r.stdout.decode('utf-8', 'replace').replace('\r', '')


def git(*words, cwd=TREE, check=True, raw=False):
    r = subprocess.run(['git', '-c', 'user.name=bsp', '-c', 'user.email=bsp@localhost', '-c', 'core.autocrlf=false', *words], cwd=cwd, stdin=subprocess.DEVNULL,
                       capture_output=True, creationflags=HIDDEN)
    if check and r.returncode:
        raise Stop('git %s: %s' % (' '.join(words)[:80], (r.stdout + r.stderr).decode('utf-8', 'replace')[-400:]))
    if raw:
        return r.returncode, r.stdout
    return r.stdout.decode('utf-8', 'replace').strip()


def owner_plays():
    return subprocess.run([BASH, PLAYING], stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, creationflags=HIDDEN).returncode != 1


class Busy(Exception):
    """--no-wait: the PC is in use; exit code 2, the same command goes on later"""


def wait_until_free(say):
    """no start while the owner plays or a program of ours hangs (HOLD.txt is taken away by the coordinator only)"""
    said = None
    while True:
        why = 'the owner plays' if owner_plays() else 'obj/HOLD.txt is there' if os.path.exists(run_lock.HOLD) else None
        if not why:
            return
        if os.environ.get('TRAIN_NO_WAIT'):
            raise Busy(why)
        if why != said:
            say('PAUSE:', why)
            said = why
        time.sleep(20)


def owner_idle_seconds():
    class Info(ctypes.Structure):
        _fields_ = [('size', ctypes.c_uint), ('tick', ctypes.c_uint)]
    i = Info(8, 0)
    ctypes.windll.user32.GetLastInputInfo(ctypes.byref(i))
    return (ctypes.windll.kernel32.GetTickCount() - i.tick & 0xffffffff) / 1000


def only_one():
    """one automatic train at a time; the lock vanishes with the process"""
    f = open(os.path.join(ROOT, 'obj', 'train.lock'), 'a+b')
    f.seek(0)
    try:
        msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
    except OSError:
        sys.exit('another train_auto.py runs already')
    return f
