"""test_names_guard.py - the limits of the names check (exe_names.py: raw_baseline, value_baseline, generated_baseline) only go down, and every build says
when that check failed or did not run. python -B tools/build/test_names_guard.py ; exit 1 = a fault. About 2 s, in a folder of its own (own git repository).
24.12: commit 0c0ff907e had raised the limits of 30 files, because no build had run the check since 21.12 (they went --no-checks)."""
import contextlib
import io
import os
import runpy
import subprocess
import sys
import tempfile
from unittest.mock import patch

HERE = os.path.dirname(os.path.abspath(__file__)).replace('\\', '/')
sys.path.insert(0, HERE)
import exe_names as e

HEAD = '# limits\n'


def outcome(call, *a):
    """(text printed or of the exit, did it stop)"""
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        try:
            call(*a)
        except SystemExit as stop:
            return out.getvalue() + str(stop.code), True
    return out.getvalue(), False


def limits_only_go_down(bad):
    old = {'a.cpp': (0, 3), 'b.cpp': (1, 0), 'c.h': (0, 5)}
    for what, new, count in (('the same', old, 0), ('one lower, one gone', {'a.cpp': (0, 2), 'c.h': (0, 5)}, 0), ('one higher', dict(old, **{'a.cpp': (0, 4)}), 1),
                             ('names up, hex down', dict(old, **{'a.cpp': (1, 0)}), 1), ('a new file', dict(old, **{'n.cpp': (0, 1)}), 1),
                             ('a moved file', {'a.cpp': (0, 3), 'b.cpp': (1, 0), 'd/c.h': (0, 5)}, 0), ('a moved file with more', {'a.cpp': (0, 3), 'b.cpp': (1, 0), 'd/c.h': (0, 6)}, 1)):
        got = e.raised(old, new)
        if len(got) != count: bad.append('raised(%s): %d limits, expected %d: %s' % (what, len(got), count, got))
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as d:
        d = d.replace('\\', '/'); exe = d + '/src/game/exe'; os.makedirs(exe)
        paths = {'BASELINE': exe + '/raw_baseline.tsv', 'VALUES': exe + '/value_baseline.tsv', 'GEN_BASELINE': exe + '/generated_baseline.tsv'}
        texts = {'BASELINE': '7\tr.cpp\n', 'VALUES': '0\t3\ta.cpp\n', 'GEN_BASELINE': '9\tgenerated_x\n'}
        def put(**change):
            for k, p in paths.items(): open(p, 'w', newline='\n').write(HEAD + change.get(k, texts[k]))
        def git(*a): subprocess.run(['git', '-c', 'user.name=t', '-c', 'user.email=t@t', '-c', 'core.hooksPath=none', '-c', 'commit.gpgsign=false', *a], cwd=d, check=True, capture_output=True)
        for k in ('GIT_DIR', 'GIT_WORK_TREE', 'GIT_INDEX_FILE', 'GIT_COMMON_DIR'): os.environ.pop(k, None)   # set by a git hook: they would win over the folder (temp_git_check.py)
        put(); git('init', '-q', '-b', 'main'); git('add', '-A'); git('commit', '-qm', 'limits')
        with patch.multiple(e, ROOT=d, **paths):
            text, stopped = outcome(e.ratchet)
            if stopped or 'WARNING' in text: bad.append('ratchet: unchanged limits: ' + text)
            for k, more in (('BASELINE', '8\tr.cpp\n'), ('VALUES', '0\t4\ta.cpp\n'), ('GEN_BASELINE', '10\tgenerated_x\n')):      # the plant: a limit raised by hand
                put(**{k: more}); git('commit', '-qam', 'raised', '--allow-empty'); git('update-ref', 'refs/heads/side', 'HEAD'); git('reset', '-q', '--soft', 'HEAD~1')
                text, stopped = outcome(e.ratchet)
                if not stopped or 'only go down' not in text: bad.append('PLANT NOT CAUGHT: %s raised, the check passes: %s' % (os.path.basename(paths[k]), text))
            put(VALUES='0\t2\ta.cpp\n'); text, stopped = outcome(e.ratchet)
            if stopped: bad.append('ratchet: a lower limit is refused: ' + text)
            text, stopped = outcome(e.ratchet, 'no_such_branch')
            if stopped or text.count('WARNING') != 3: bad.append('ratchet: limits that cannot be compared are not told: ' + text)
            put(); text, stopped = outcome(e.write_limits, paths['VALUES'], HEAD, {'a.cpp': (0, 4)})                             # the plant: "count" after new numbers came in
            if not stopped or e.read(paths['VALUES']) != HEAD + texts['VALUES']: bad.append('PLANT NOT CAUGHT: count raised a limit: ' + text)
            text, stopped = outcome(e.write_limits, paths['VALUES'], HEAD, {'a.cpp': (0, 1)})
            if stopped or e.read(paths['VALUES']) != HEAD + '0\t1\ta.cpp\n': bad.append('count: a lower limit is not written: ' + text)


def builds_say_it(bad):
    import check_pool
    with patch.object(sys, 'argv', ['player.py', '--no-checks']):
        p = runpy.run_path(HERE + '/player.py')
    steps = p['STEPS']; jobs = p['checks'](steps, True, True); kept, skipped = p['without_checks'](jobs)
    if [n for n, _ in kept] != [n for n, _ in jobs if n in ('names', 'privacy', 'frame_io')] or len(kept) != 3: bad.append('--no-checks keeps %s, not names, privacy and frame_io' % [n for n, _ in kept])
    if len(kept) + len(skipped) != len(jobs): bad.append('--no-checks loses jobs')
    notice = p['names_notice']; failed = (1, 'exe_names: new address definitions', 1.0)
    for what, got, want in (('passed', notice(steps, jobs, (0, 'none new', 1.0)), ''), ('failed', notice(steps, jobs, failed), 'NAMES CHECK FAILED'), ('failed, reason', notice(steps, jobs, failed), 'new address definitions'),
                            ('steps without names', notice(['modules', 'link'], [], None), 'NOT RUN (the step "names"'), ('no compile step', notice(['names'], jobs, None), '')):
        if (want not in got) if want else got: bad.append('end of the log, %s: %r, expected %r' % (what, got, want))
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as d, patch.object(check_pool, 'WARN_ONLY', set(p['BUILD_WARNS'])):      # a failing names check beside a compile that goes on
        fault = d + '/fault.py'; open(fault, 'w').write("import sys; sys.exit('exe_names: planted')"); lines = []
        try:
            with check_pool.Batch([('names', [fault])], 1, d, d, lines.append) as batch: pass
        except SystemExit as stop: bad.append('--no-checks: the names check stopped the build: %s' % stop)
        said = notice(steps, jobs, batch.pending['names'].result())
        if 'NAMES CHECK FAILED' not in said or 'planted' not in said or not any('WARN names' in l for l in lines): bad.append('PLANT NOT CAUGHT: a failing names check is not told: %r %s' % (said, lines))


if __name__ == '__main__':
    faults = []; limits_only_go_down(faults); builds_say_it(faults)
    print('\n'.join(faults) or 'names guard: ok (limits only go down: 3 raised baselines and a raising count refused; --no-checks runs the names check and says when it failed or did not run)')
    sys.exit(bool(faults))
