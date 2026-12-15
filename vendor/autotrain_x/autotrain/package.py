# package.py - step 6: the package (package/make_package.py of the merged tree), then the tests that need a window, keys and mouse on that package (tests/boot/pc_test.py), and the thread storm (tests/eh/storm.py)
import os, re, shutil, sys, time
from common import MAIN, TREE, Stop, git, owner_idle_seconds, owner_plays, run, sha, wait_until_free
import build

TITLE = 'w:4 front until:XUserGetSigninState:120 w:4 front key:13'.split()
ASK = 'w:2 shot:ask key:37 key:13 w:10'.split()
TESTS = [                                                                   # the key strokes the lead's tests used for TRAIN2a
    ('menu click, Quit', '', TITLE + 'w:8 move:-2400:-1200 w:1 move:320:180 w:1 click w:3 shot:click key:27 w:3 front key:38 key:40 key:40 key:40 key:40 key:40 key:40 w:1 shot:down front key:13'.split() + ASK),
    ('steer, fire, Alt+F4 in IJN11', 'mission=IJN11;play=100000;end=0', TITLE + 'until:simulated:200 w:6 front key:13 w:4 key:49 w:1 key:87:2500 key:65:6000 move:400:0 w:10 click:700 shot:battle w:2 front altf4'.split() + ASK)]


def step(train):
    F = train.path('freeze')
    number = re.search(r'\d+', train.name)
    code, text = run([sys.executable, '-B', 'package/make_package.py', '--name', 'B%d' % (int(number[0]) + 1) if number else train.name, '--freeze', F.replace('\\', '/')], cwd=TREE, limit=3600)
    if code or 'DIFFERENT' in text:
        raise Stop('make_package.py: ' + text[-1000:])
    target = train.path('BSP64')
    if os.path.exists(target):
        shutil.rmtree(target)
    shutil.copytree(TREE + '/obj/pkg/BSP64', target)
    train.set(package=target)
    train.say('package:', target)


def storm(train):
    """only when something about threads, memory or exceptions changed since the last tagged build"""
    changed = git('diff', '--name-only', train.get('core_tag'), 'HEAD', '--', 'runtime', 'eh', 'imports/imp_kernel32.cpp', 'clean/lowstack.h', 'clean/lowstack.asm').split()
    if not changed:
        train.set(storm='not needed: runtime and threads as in ' + train.get('core_tag'))
        return
    if not os.path.exists(TREE + '/obj/eh/o2/image.bin'):
        shutil.copytree(MAIN + '/obj/eh/o2', TREE + '/obj/eh/o2', dirs_exist_ok=True)
    wait_until_free(train.say)
    code, text = run([sys.executable, '-B', 'tests/eh/storm.py', 'rounds=1000'], cwd=TREE, limit=3600)
    train.set(storm='pass, 1000 rounds' if 'ALL GOOD' in text else 'FAIL: ' + text[-300:])
    train.say('storm:', train.get('storm'))


def windows(train):
    done = dict(train.get('window_tests', {}))
    copy = TREE + '/obj/run/pc_b2'
    if os.path.exists(copy):
        shutil.rmtree(copy)
    shutil.copytree(train.path('BSP64'), copy)
    for n, (name, ini, keys) in enumerate(TESTS):
        if done.get(name, '').startswith('PASS'):
            continue
        end = time.time() + 4 * 3600
        while owner_idle_seconds() < (60 if os.environ.get('TRAIN_QUICK') else 310) and time.time() < end:              # these tests press keys: never while somebody sits at the PC
            time.sleep(30)
        for attempt in (1, 2):
            wait_until_free(train.say)
            if os.environ.get('TRAIN_QUICK'):
                os.environ['PC_FREE'] = '1'                                  # "PC free" of the coordinator; a minute without input was waited for above
            code, text = run([sys.executable, '-B', 'tests/boot/pc_test.py', 'auto%d' % n, ini] + keys, cwd=TREE, limit=1800)
            last = re.search(r'EXIT (PASS|FAIL)[^\n]*', text)
            refused = re.search(r'REFUSED[^\n]*', text)
            stop = re.search(r'STOP:[^\n]*', '\n'.join(open(os.path.join(b, f), errors='replace').read() for b, _, fs in os.walk(TREE + '/obj/pc/auto%d' % n) for f in fs if f.endswith('.log')))
            done[name] = 'not run: ' + refused[0] if refused else 'FAIL ' + stop[0][:200] if stop else last[0][5:] if last else 'FAIL: ' + text[-200:]
            if done[name].startswith('PASS'):
                break
        train.set(window_tests=done)
        train.say(name + ':', done[name])
