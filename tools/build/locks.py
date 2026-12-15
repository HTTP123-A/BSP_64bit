# locks.py - Windows file locks that vanish with the process that holds them: how many compilers run at once on this PC, and how many runs of the game.
# "playing" in local.json: a command that answers 0 while somebody plays; compilers then wait and no test run starts.
# Folder: "locks" in local.json (shared with other projects on this PC), else out/locks
import contextlib, json, msvcrt, os, subprocess, sys, threading, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from playing import NAMES, START, processes
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SET = json.load(open(ROOT + '/local.json')) if os.path.exists(ROOT + '/local.json') else {}
FOLDER = SET.get('locks', ROOT + '/out/locks'); os.makedirs(FOLDER, exist_ok=True)
@contextlib.contextmanager
def one_of(names):
    while True:
        for n in names() if callable(names) else names:
            f = open(os.path.join(FOLDER, n), 'a+b'); f.seek(0)
            try: msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
            except OSError: f.close(); continue
            try: yield
            finally: f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1); f.close()
            return
        time.sleep(.2)
def held(name):                                                              # another program holds this lock ("few": test missions are judged, then 3 compilers for all projects)
    with open(os.path.join(FOLDER, name), 'a+b') as f:
        f.seek(0)
        try: msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
        except OSError: return True
        f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1); return False
def playing(): return 'playing' in SET and subprocess.run(SET['playing'], creationflags=0x08000000).returncode == 0
def game_runs(): return any(n.lower() in NAMES or n.lower().startswith(START) for a, b, n in processes())
guard = threading.Lock(); asked = [0.0]; busy = [0]
@contextlib.contextmanager
def compiler_slot():                                                         # waits while somebody plays; only 2 compilers of ours while any game runs on this PC
    while True:
        with guard:
            if time.time() - asked[0] > 30:
                while playing(): time.sleep(20)
                asked[0] = time.time()
            if busy[0] < 2 or not game_runs(): busy[0] += 1; break
        time.sleep(1)
    try:
        with one_of(lambda: ['cl%d' % k for k in range(3 if held('few') else SET.get('compilers', 10))]): yield
    finally:
        with guard: busy[0] -= 1
@contextlib.contextmanager
def held_by_us(name):                                                        # ours while inside, if it is free; else go on without it
    f = open(os.path.join(FOLDER, name), 'a+b'); f.seek(0); got = True
    try: msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
    except OSError: got = False
    try: yield got
    finally:
        if got: f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1)
        f.close()
def no_hold():                                                               # somebody found a program that hangs in the system: no new game until that is cleared
    f = os.path.join(FOLDER, '..', 'HOLD.txt')
    if os.path.exists(f): sys.exit('HOLD: no new game:\n' + open(f, errors='replace').read()[:1000])
def game_slot(): no_hold(); return one_of(['run%d' % k for k in range(SET.get('games', 3))])
def screen(): no_hold(); return one_of(['screen'])                           # for a real window or the player's start program: one at a time
