"""main_gate.py - may a flight start on this machine now? (23.12, the main PC as a hidden flight machine, machines/main.env M_GATE=1)

  python -B tools/win4060/main_gate.py [NAME]      NAME or $W4060_MACHINE; exit 0 = go, 1 = not now (one line why), 2 = refused (never fly here)

Machines without M_GATE=1 always answer 0 (their rules live on the machine). With M_GATE=1 (the PC this runs on):
  - the owner's game: playing.py (BSP_PLAYING, default C:/BSP/g2d_wt/tools/build/playing.py) must answer exactly 1 (closed); 0 = playing, 2 = cannot tell -> not now
  - the heavy-build lock (<git common dir>/bsp_heavy_build.lock, player.py) held by a PRODUCT build, or a product build waiting for it -> not now (release builds
    keep the CPU); an experiment build holding it does not stop the flight (the flight runs on its capped cores, main.env -Cores 8)
  - the machine root must not be inside an owner folder (local.json owner_folders: the installed game) -> refused
Callers: w4060_run.sh (before the lock and again before the flight), fly_any.sh, fly_queue.sh (before taking a queued flight), release kit flights.py."""
import json, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
PLAYING = os.environ.get('BSP_PLAYING') or 'C:/BSP/g2d_wt/tools/build/playing.py'
LOCAL = os.environ.get('BSP_LOCAL_JSON') or 'C:/BSP/BSP_Source/local.json'
HEAVY = os.environ.get('BSP_HEAVY_DIR') or 'C:/BSP/BSP_Source/.git'          # the shared .git of every worktree (player.py COMMON)


def env(name):
    v = {}
    for l in open(os.path.join(HERE, 'machines', name + '.env'), encoding='utf-8'):
        m = re.match(r"\s*(\w+)=('[^']*'|\S+)", l)
        if m: v[m[1]] = m[2].strip("'")
    return v


def locked(path):
    """True when another process holds byte 0 of this file (msvcrt lock, as player.py takes it)"""
    if not os.path.exists(path): return False
    import msvcrt
    with open(path, 'a+b') as f:
        f.seek(0)
        try: msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
        except OSError: return True
        f.seek(0); msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1); return False


def tail(path, n):
    """the text after byte 0 (byte 0 is the locked byte: Windows refuses to read a locked range)"""
    try:
        with open(path, 'rb') as f: f.seek(1); return f.read(n).decode('utf-8', 'replace').strip(' \0\n')
    except OSError: return ''


def product_waits():
    d = HEAVY + '/bsp_heavy_build.wait'
    for n in os.listdir(d) if os.path.isdir(d) else []:
        if n.startswith('done_') or not n.endswith('.txt'): continue
        p = d + '/' + n
        if not locked(p): continue                                      # a dead waiter's file
        t = tail(p, 400)
        if 'experiment' not in t: return t.strip() or n                 # unknown text counts as product (as player.py)
    return ''


def check(name):
    v = env(name); note = ''
    if v.get('M_GATE') != '1': return 0, 'go (%s has no gate)' % name
    root = v['M_ROOT'].lower().rstrip('\\') + '\\'
    try: owner = json.load(open(LOCAL, encoding='utf-8')).get('owner_folders', [])
    except Exception as e: return 2, 'REFUSED: cannot read %s (%s): the installed game folder is unknown' % (LOCAL, e)
    for o in owner:
        o = o.lower().rstrip('\\') + '\\'
        if root.startswith(o) or o.startswith(root): return 2, 'REFUSED: %s root %s overlaps the installed game %s' % (name, v['M_ROOT'], o)
    # 23.12 the owner said they would play soon ("tí tôi sẽ chơi"): a hold file keeps hidden flights off this machine before the game is even open
    hold = os.environ.get('BSP_MAIN_HOLD', 'C:/BSP/g2d_wt/out/main_hold.txt')
    if os.path.exists(hold): return 1, '%s: not now, held for the owner (%s: %s)' % (name, hold, tail(hold, 120).strip() or 'no reason')
    r = subprocess.run([sys.executable, '-B', PLAYING], capture_output=True, text=True, stdin=subprocess.DEVNULL, creationflags=0x08000000 if os.name == 'nt' else 0)
    if r.returncode != 1:
        return 1, '%s: not now, the owner plays (playing.py %d%s)' % (name, r.returncode, (': ' + (r.stdout + r.stderr).strip().splitlines()[-1][:120]) if (r.stdout + r.stderr).strip() else '')
    if locked(HEAVY + '/bsp_heavy_build.lock'):
        who = tail(HEAVY + '/bsp_heavy_build.lock', 200).strip()
        if not who.startswith('experiment'): return 1, '%s: not now, a heavy product build runs (%s)' % (name, who or '?')   # unknown holder counts as product
        note = ' (an experiment build holds the heavy-build lock: the flight runs BelowNormal on its capped cores beside it)'
    w = product_waits()
    if w: return 1, '%s: not now, a product build waits for the heavy-build lock (%s)' % (name, w[:120])
    return 0, '%s: go (owner not playing, no product build)%s' % (name, note)


if __name__ == '__main__':
    rc, t = check(sys.argv[1] if len(sys.argv) > 1 else os.environ.get('W4060_MACHINE') or 'win4060')
    print(t); sys.exit(rc)
