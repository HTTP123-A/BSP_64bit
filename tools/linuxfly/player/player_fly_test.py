"""player_fly_test.py - what player_fly.sh starts, with stubs for nvidia-smi, xvfb-run and the package: nothing is flown. Linux (it says so elsewhere).
  python3 -B tools/linuxfly/player/player_fly_test.py [player_fly.sh to test]        exit 1 = a fault"""
import os, shutil, signal, subprocess, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__)); TREE = os.path.dirname(os.path.dirname(os.path.dirname(HERE))); FLY = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else HERE + '/player_fly.sh'
# the made-up game: says what it was started with; at a flight that waits for SIGTERM it goes on as bin/bsp_native (sleep) until the signal comes
GAME = '''#!/bin/bash
R=$(cd "$(dirname "$0")" && pwd)
O="$BSP_SAVE_DIR/user_folders/csidl_5/Battlestations-Pacific/options.txt"; echo "options=$([ -f "$O" ] && wc -c < "$O" || echo none)"
echo "films=$G64_LIVE_films sound=$G64_LIVE_sound test=$G64_TEST args=$G64_ARGS limit=$G64_LIMIT writable=$([ -w "$BSP_SAVE_DIR" ] && echo 1 || echo 0)"
grep -a '^mark' "$G64_INPUT" | sed 's/^mark/INPUT mark/'
if grep -q 'ready for SIG\(TERM\|KILL\)$' "$G64_INPUT"; then exec "$R/bin/bsp_native" 60; fi
[ -w "$BSP_SAVE_DIR" ] && echo seen >> "$BSP_SAVE_DIR/starts.txt"; exit 0
'''


def main():
    if sys.platform != 'linux': print('PLAYER_FLY: Linux only, nothing tested here'); return 0
    with tempfile.TemporaryDirectory() as box:
        M = 'game/scripts/missions/'
        for d in ('bin', 'pkg/bin', M + 'COTP-IJN/PRCPIJN', M + 'ijn'): os.makedirs(box + '/' + d)
        for f, t in {'bin/nvidia-smi': '#!/bin/bash\necho GPU-0\n', 'bin/xvfb-run': '#!/bin/bash\nwhile [ $# -gt 1 ]; do shift; done; exec "$1"\n', 'pkg/bsp.sh': GAME}.items():
            open(box + '/' + f, 'w').write(t); os.chmod(box + '/' + f, 0o755)
        shutil.copy('/bin/sleep', box + '/pkg/bin/bsp_native'); open(box + '/' + M + 'COTP-IJN/PRCPIJN/jm05.lua', 'w').write('-- jm05\n'); open(box + '/' + M + 'ijn/ijn_1_pearl.lua', 'w').write('-- pearl')

        def fly(out, *names):
            env = dict(os.environ, PATH=box + '/bin:' + os.environ['PATH'], BSP_GAME_DIR=box + '/game', STAGGER='0', GPUS='0')
            p = subprocess.Popen(['bash', FLY, box + '/pkg', box + '/' + out, TREE, *names], env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, start_new_session=True)
            try: said = p.communicate(timeout=40)[0]; return p.returncode, said
            except subprocess.TimeoutExpired: os.killpg(p.pid, signal.SIGKILL); return None, p.communicate()[0]
        text = lambda f: open(box + '/' + f, errors='replace').read() if os.path.isfile(box + '/' + f) else ''
        alone = fly('a', 'P_APPLY_AGAIN'); t0 = time.time()
        many = fly('b', 'P_APPLY_GAME', 'P_APPLY_AGAIN', 'P_LOST', 'P_CONTINUE', 'P_FILMS', 'P_PROFILE', 'P_TERM', 'P_KILL', 'P_AFTER_KILL', 'P_FIRST', 'P_FIRST2', 'P_EMPTY'); took = time.time() - t0
        cases = {'a flight that goes on from another is left out by name when that one is missing': alone[0] == 1 and 'P_APPLY_AGAIN NOT FLOWN' in alone[1] and not os.path.exists(box + '/a/P_APPLY_AGAIN'),
                 'all the others fly and end': many[0] == 0 and 'FLOWN 12' in many[1],
                 'the parts are joined in their order': [l for l in text('b/P_APPLY_GAME/input.txt').splitlines() if l.startswith('mark')] == ['mark main menu', 'mark options', 'mark ACCEPT on Game', 'mark QUIT'],
                 'the next start has the folder of the one before': text('b/P_APPLY_AGAIN/save/starts.txt') == 'seen\nseen\n' and text('b/P_APPLY_GAME/save/starts.txt') == 'seen\n',
                 'the lost mission has its tail': 'PLAYER_FLIGHT = "lose"' in text('b/P_LOST/save/scripts/missions/ijn/ijn_1_pearl.lua') and text('b/P_LOST/save/scripts/missions/ijn/ijn_1_pearl.lua').startswith('-- pearl\n'),
                 'the checkpoint mission has its tail': 'CONT saved checkpoint' in text('b/P_CONTINUE/save/scripts/missions/COTP-IJN/PRCPIJN/jm05.lua'),
                 'films on only where asked': 'films=1 sound=2' in text('b/P_FILMS/out.txt') and 'films=0 sound=2' in text('b/P_LOST/out.txt'),
                 'the profile screen comes': 'mode=alter' in text('b/P_PROFILE/save/xlive_stub.ini') and not text('b/P_LOST/save/xlive_stub.ini'),
                 'the first start of a player finds no options.txt, one of 0 bytes only where asked': 'options=none' in text('b/P_FIRST/out.txt') and 'options=0\n' in text('b/P_EMPTY/out.txt') and not any(x in text('b/P_APPLY_GAME/out.txt') for x in ('options=none', 'options=0\n')),
                 'SIGTERM reaches the game of this flight': text('b/P_TERM/rc.txt').startswith('rc=143') and took < 45,
                 'SIGKILL too, and the next start goes on from there': text('b/P_KILL/rc.txt').startswith('rc=137') and text('b/P_AFTER_KILL/rc.txt').startswith('rc=0')}
    for what, ok in cases.items(): print('%-86s %s' % (what, 'ok' if ok else 'FAIL'))
    print('PLAYER_FLY %s' % ('PASS' if all(cases.values()) else 'FAIL')); return 0 if all(cases.values()) else 1


if __name__ == '__main__':
    sys.exit(main())
