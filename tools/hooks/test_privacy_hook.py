"""Proof for the pre-commit privacy hook. Makes a throwaway worktree (detached, off HEAD) next to the repo, stages a file with a planted
machine address -> commit must be REFUSED; removes it -> commit must succeed; also checks an old hit elsewhere does not block.
Uses `git -c core.hooksPath=tools/hooks` so no git config is changed. Run: python tools/hooks/test_privacy_hook.py   (exit 0 = pass)"""
import os, shutil, subprocess, sys, tempfile, time
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
def git(cwd, *a): return subprocess.run(['git', '-c', 'core.hooksPath=tools/hooks', '-c', 'user.name=t', '-c', 'user.email=t@t'] + list(a), cwd=cwd, capture_output=True, text=True)
def main():
    wt = os.path.join(tempfile.mkdtemp(prefix='privhook_test_'), 'wt'); fails = []
    def ok(c, m): print(('PASS ' if c else 'FAIL ') + m); c or fails.append(m)
    r = git(REPO, 'worktree', 'add', '--detach', wt, 'HEAD'); assert r.returncode == 0, r.stderr
    try:
        # sparse is not needed: the checkout is the cost of one-off proof; the hook itself only reads the staged diff
        f = os.path.join(wt, 'privhook_scratch.txt')
        bad = 'host ' + '10.119' + '.1.2 is the laptop\n'      # built from pieces so this test file is itself clean
        open(f, 'w').write(bad); git(wt, 'add', 'privhook_scratch.txt')
        t = time.time(); r = git(wt, 'commit', '-m', 'planted hit'); dt = time.time() - t
        ok(r.returncode != 0 and 'privacy' in (r.stdout + r.stderr), 'commit with planted hit is refused (%.2fs)' % dt)
        ok(git(wt, 'rev-parse', 'HEAD').stdout == git(REPO, 'rev-parse', 'HEAD').stdout, 'HEAD unchanged after refusal')
        open(f, 'w').write('clean line\n'); git(wt, 'add', 'privhook_scratch.txt')
        t = time.time(); r = git(wt, 'commit', '-m', 'clean'); dt = time.time() - t
        ok(r.returncode == 0, 'clean commit succeeds (%.2fs)' % dt)
        # an existing hit on a context/old line must not block an unrelated edit: the hook scans only added lines
        open(f, 'w').write(bad); git(wt, 'add', '-f', 'privhook_scratch.txt'); git(wt, 'commit', '--no-verify', '-m', 'old hit, bypass')
        open(f, 'a').write('another clean line\n'); git(wt, 'add', 'privhook_scratch.txt')
        r = git(wt, 'commit', '-m', 'edit next to old hit')
        ok(r.returncode == 0, 'old hit on an untouched line does not block an unrelated added line')
    finally:
        git(REPO, 'worktree', 'remove', '--force', wt); shutil.rmtree(os.path.dirname(wt), ignore_errors=True)
    print('RESULT', 'FAIL' if fails else 'PASS'); return 1 if fails else 0
sys.exit(main())
