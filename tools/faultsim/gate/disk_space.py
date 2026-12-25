"""disk_space.py - free space on the judge machine before a judge build is uploaded (21.12: the disk ran full, 964 KB left, and the upload of a build failed half-way).
A build takes about 1 GB, its run files a few MB. Below WARN GB the step goes on and says so; below STOP GB it stops with a clear message, before anything is copied.
    python -B tools/faultsim/gate/disk_space.py [--selftest]      prints the free space of its home and the verdict; exit 1 = stop
25.12: the judge machine's disk is shared with other people: STOP = BSP_JUDGE_MIN_FREE (judge_host.env, 40 GB), WARN 8 GB above it."""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import judge_host
STOP = max(3, judge_host.min_free()); WARN = STOP + 8                        # GB
JM = judge_host.where()
def verdict(free_gb):
    """('ok' | 'warn' | 'stop', text) for free_gb GB free (None = could not be read: stop, a full disk must be reported, never guessed)"""
    if free_gb is None: return 'stop', '%s: the free space could not be read (df gave no number)' % JM
    if free_gb < STOP: return 'stop', '%s: only %.1f GB free, below %d GB: no judge build is uploaded until space is made' % (JM, free_gb, STOP)
    if free_gb < WARN: return 'warn', '%s: only %.1f GB free, below %d GB: about %d more builds fit' % (JM, free_gb, WARN, int(free_gb - STOP))
    return 'ok', '%s: %.1f GB free' % (JM, free_gb)
def parse(df_out):
    """GB from the output of 'df -Pk ~' (the 4th column of the last line, in KB)"""
    rows = [l.split() for l in df_out.strip().splitlines()[1:]]
    return int(rows[-1][3]) / 1048576 if rows and len(rows[-1]) > 3 and re.fullmatch(r'\d+', rows[-1][3]) else None
def free_gb(ssh):
    r = ssh('df -Pk ~'); return parse(r.stdout) if r.returncode == 0 else None
def check(ssh, say=print):
    """True when a build may be uploaded; the warning or the stop is printed"""
    v, text = verdict(free_gb(ssh))
    if v != 'ok': say(('WARNING: ' if v == 'warn' else 'STOP: ') + text)
    return v != 'stop'
KEEP_BUILDS = 3; CACHE_GB = 4; OUT_DAYS = 14
def trim_command(base, keep):
    """25.12: what the gate itself made and can make again goes: judge builds beyond the newest three (KEEP names stay), run folders of two weeks, the oldest objects of a cache over 4 GB. Nothing else is touched"""
    good = '|'.join(k for k in keep if k and all(c.isalnum() or c == '_' for c in k)) or 'none'
    return ('cd %s && [ -d builds ] && [ -d out ] || exit 1; for d in $(ls -dt builds/g_*/ | tail -n +%d); do b=$(basename $d); case $b in %s) ;; *) rm -rf builds/$b && echo $b;; esac; done; '
            'find out -maxdepth 1 -type d \\( -name "gate_*" -o -name "gatecap_*" -o -name "sel_*" \\) -mtime +%d -exec rm -rf {} + ; '
            'if [ -d objcache ]; then n=$(du -sm objcache | cut -f1); while [ "$n" -gt %d ]; do find objcache -type f -printf "%%T@ %%p\\n" | sort -n | head -500 | cut -d" " -f2 | xargs -r rm -f; n=$(du -sm objcache | cut -f1); done; fi'
            % (base, KEEP_BUILDS + 1, good, OUT_DAYS, CACHE_GB * 1024))
def selftest():
    df = 'Filesystem 1024-blocks Used Available Capacity Mounted on\n/dev/nvme1n1p2 983000000 982000000 %d 100%% /\n'
    assert verdict(parse(df % 964))[0] == 'stop', 'planted: 964 KB free (21.12) must stop'
    assert verdict(parse(df % ((STOP - 1) * 1048576)))[0] == 'stop', 'planted: 1 GB below the limit must stop'
    assert verdict(parse(df % ((STOP + 2) * 1048576)))[0] == 'warn', 'planted: 2 GB above the limit must warn'
    assert verdict(parse(df % ((STOP + 40) * 1048576)))[0] == 'ok'
    assert verdict(parse('df: cannot read\n'))[0] == 'stop', 'planted: df without a number must stop, not pass'
    class R: returncode, stdout = 1, ''
    said = []; assert not check(lambda c: R, said.append) and said and said[0].startswith('STOP'), 'planted: a failed ssh must stop'
    print('disk_space selftest: ok (5 plants: 964 KB, 1 GB below the limit, 2 GB above it warns, no number, failed ssh)')
if __name__ == '__main__':
    if '--selftest' in sys.argv: selftest(); sys.exit(0)
    sys.path.insert(0, __file__.rsplit('/', 1)[0].rsplit('\\', 1)[0]); import lua_static_prove
    v, text = verdict(free_gb(lua_static_prove.ssh)); print(v, text); sys.exit(1 if v == 'stop' else 0)
