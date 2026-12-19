# test_player_wait.py - bugs become checks (19/12): a worker ran player.py directly and skipped the "owner plays" guard that only build.sh had.
# Fakes "playing" and proves player.py waits before a compile/link step, only asks for such steps, gives up with --max-wait, and needs the long override flag.
#   python -B tools/build/test_player_wait.py   (exit 0 = ok)
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv = ['player.py', 'link', '--experiment']
import player
def run(steps, answers, **k):
    said, slept, a = [], [], list(answers)
    def ask(): return a.pop(0) if a else False
    w = player.wait_owner_stops(steps, say=said.append, sleep=slept.append, ask=ask, **k)
    return said, slept
said, slept = run(['modules', 'link'], [True, True, False])
assert len(slept) == 2 and slept == [60, 60] and len(said) == 2, (said, slept)      # waited twice, one line per wait, then went on
said, slept = run(['gen', 'names', 'stage'], [True])
assert not said and not slept                                                          # no compile/link step: no wait
said, slept = run(['link'], [False]); assert not said and not slept                   # game closed: no wait
said, slept = run(['link'], [True], override=True); assert not slept and 'owner override' in said[0]
try: run(['core'], [True] * 5, max_wait_min=0); raise SystemExit('FAIL: no timeout')
except SystemExit as e: assert 'owner still playing' in str(e.code), e.code
# the real entry point: a 'playing' answer must stop a build before anything is compiled
import subprocess
player.owner_playing = lambda: True
t = []; player.time.sleep = lambda s: t.append(s)
try: player.wait_owner_stops(['link'], max_wait_min=0.001, poll=1); raise SystemExit('FAIL')
except SystemExit as e: assert 'nothing was built' in str(e.code)
# the override must be the long spelling
assert player.OVERRIDE_FLAG == '--while-playing=I_AM_THE_OWNER'
r = subprocess.run([sys.executable, '-B', player.__file__, '--while-playing'], capture_output=True, text=True); assert r.returncode != 0 and 'unknown flag' in (r.stdout + r.stderr)
print('test_player_wait: ok')
