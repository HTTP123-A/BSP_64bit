"""linux_fly_test.py - which flights linux_fly.sh starts, with an empty package and stubs for nvidia-smi and xvfb-run: nothing is flown.
S_LOAD waits for the profile of S_SAVE. Asked for alone it must be named and left out (exit 1); it used to wait for ever.
  python3 -B tools/retire/linux_fly_test.py [linux_fly.sh to test]        exit 1 = a fault"""
import os, signal, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); TREE = os.path.dirname(os.path.dirname(HERE))
FLY = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else HERE + '/linux_fly.sh'


def fly(box, out, *names):
    """-> (exit code, what it said); None = it did not come to an end"""
    env = dict(os.environ, PATH=box + '/bin:' + os.environ['PATH'], BSP_GAME_DIR=box + '/game', COUNT=box + '/count.txt', STAGGER='0', GPUS='0')
    p = subprocess.Popen(['bash', FLY, box + '/pkg', box + '/' + out, TREE, *names], env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, start_new_session=True)
    try: said = p.communicate(timeout=20)[0]; return p.returncode, said
    except subprocess.TimeoutExpired: os.killpg(p.pid, signal.SIGKILL); return None, p.communicate()[0]


def main():
    with tempfile.TemporaryDirectory() as box:
        for d in ('bin', 'pkg', 'game/scripts/missions/cotp-ijn/prcpijn'): os.makedirs(box + '/' + d)
        for f in ('count.txt', 'game/scripts/missions/cotp-ijn/prcpijn/jm05.lua'): open(box + '/' + f, 'w').close()
        for f in ('bin/nvidia-smi', 'bin/xvfb-run', 'pkg/bsp.sh'):
            with open(box + '/' + f, 'w') as h: h.write('#!/bin/bash\necho GPU-0\n')
            os.chmod(box + '/' + f, 0o755)
        ended = lambda out, n: os.path.exists('%s/%s/%s/rc.txt' % (box, out, n))
        alone, both = fly(box, 'a', 'S_LOAD'), fly(box, 'b', 'S_SAVE', 'S_LOAD')
        cases = {'S_LOAD alone is left out by name': alone[0] == 1 and 'S_LOAD NOT FLOWN' in alone[1] and not os.path.exists(box + '/a/S_LOAD'),
                 'S_SAVE and S_LOAD fly together': both[0] == 0 and ended('b', 'S_SAVE') and ended('b', 'S_LOAD')}
        if ended('b', 'S_SAVE'):
            subprocess.run(['rm', '-rf', box + '/b/S_LOAD'], check=True); later = fly(box, 'b', 'S_LOAD')
            cases['S_LOAD alone flies after an earlier S_SAVE'] = later[0] == 0 and ended('b', 'S_LOAD')
        os.makedirs(box + '/c/S_SAVE'); cut = fly(box, 'c')                # a run that was killed while it saved: its folder stays as it is
        cases['S_LOAD does not wait for a save flight that was cut off'] = cut[0] == 1 and 'S_LOAD NOT FLOWN' in cut[1]
    for what, ok in cases.items(): print('%-60s %s' % (what, 'ok' if ok else 'FAIL'))
    print('LINUX_FLY %s' % ('PASS' if all(cases.values()) else 'FAIL')); return 0 if all(cases.values()) else 1


if __name__ == '__main__':
    sys.exit(main())
