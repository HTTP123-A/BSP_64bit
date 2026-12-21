# test_changed_scope.py - player.py --changed BASE (22.12): only the checks whose inputs changed run, bookkeeping checks only warn.
# Plants: a renderer change must start ocean_ps_check; a change of a check's own script must start that check; a docs-only change starts none but privacy;
# a failing bookkeeping check is accepted only in --changed mode.   python -B tools/build/test_changed_scope.py   (exit 0 = ok)
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv = ['player.py', 'link', '--experiment']
import player, check_pool
R = player.REPO; bad = []
jobs = [(n, [R + '/tools/checks/%s.py' % n]) for n in ('ocean_ps_check', 'native64_unit', 'privacy', 'attack_dive_gate', 'lonely')]
def ran(files): return [n for n, _ in player.scoped(jobs, files)[0]]
def want(files, names, label):
    got = ran(files)
    if sorted(got) != sorted(names): bad.append('%s: ran %s, wanted %s' % (label, got, names))
want(['docs/notes.md'], ['privacy'], 'docs only')
want(['src/x64/renderer/r4core.cpp'], ['ocean_ps_check', 'native64_unit', 'privacy', 'lonely'], 'renderer change')
want(['tools/attack/dive.py'], ['attack_dive_gate', 'privacy'], 'attack tool change')
want(['tools/checks/lonely.py'], ['lonely', 'native64_unit', 'privacy'], 'own script')     # tools/checks/ is in the default scope too
want(['tools/release/release.py'], ['privacy'], 'release tool only')
if check_pool.accepted('native64_ratchet', 1): bad.append('a failing bookkeeping check passed outside --changed')
check_pool.WARN_ONLY.update(player.BOOKKEEPING)
if not check_pool.accepted('native64_ratchet', 1): bad.append('a failing bookkeeping check stops the --changed run')
if check_pool.accepted('native64_unit', 1): bad.append('a failing behaviour check was accepted')
print('\n'.join(bad) or 'test_changed_scope: ok (scope per check, bookkeeping warns only with --changed)'); sys.exit(1 if bad else 0)
