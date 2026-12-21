"""disk_space.py - free space on big before a judge build is uploaded (21.12: the disk ran full, 964 KB left, and the upload of a build failed half-way).
A build takes about 1 GB, its run files a few MB. Below WARN GB the step goes on and says so; below STOP GB it stops with a clear message, before anything is copied.
    python -B tools/faultsim/gate/disk_space.py [--selftest]      prints the free space of big's home and the verdict; exit 1 = stop"""
import re, subprocess, sys
WARN, STOP = 15, 3                                                          # GB
def verdict(free_gb):
    """('ok' | 'warn' | 'stop', text) for free_gb GB free (None = could not be read: stop, a full disk must be reported, never guessed)"""
    if free_gb is None: return 'stop', 'big: the free space could not be read (df gave no number)'
    if free_gb < STOP: return 'stop', 'big: only %.1f GB free, below %d GB: no judge build is uploaded until builds are cleared (ask their owners)' % (free_gb, STOP)
    if free_gb < WARN: return 'warn', 'big: only %.1f GB free, below %d GB: about %d more builds fit; please clear old builds (ask their owners)' % (free_gb, WARN, int(free_gb))
    return 'ok', 'big: %.1f GB free' % free_gb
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
def selftest():
    df = 'Filesystem 1024-blocks Used Available Capacity Mounted on\n/dev/nvme1n1p2 983000000 982000000 %d 100%% /\n'
    assert verdict(parse(df % 964))[0] == 'stop', 'planted: 964 KB free (21.12) must stop'
    assert verdict(parse(df % (2 * 1048576)))[0] == 'stop', 'planted: 2 GB free must stop'
    assert verdict(parse(df % (8 * 1048576)))[0] == 'warn', 'planted: 8 GB free must warn'
    assert verdict(parse(df % (40 * 1048576)))[0] == 'ok'
    assert verdict(parse('df: cannot read\n'))[0] == 'stop', 'planted: df without a number must stop, not pass'
    class R: returncode, stdout = 1, ''
    said = []; assert not check(lambda c: R, said.append) and said and said[0].startswith('STOP'), 'planted: a failed ssh must stop'
    print('disk_space selftest: ok (5 plants: 964 KB, 2 GB, 8 GB warn, no number, failed ssh)')
if __name__ == '__main__':
    if '--selftest' in sys.argv: selftest(); sys.exit(0)
    sys.path.insert(0, __file__.rsplit('/', 1)[0].rsplit('\\', 1)[0]); import lua_static_prove
    v, text = verdict(free_gb(lua_static_prove.ssh)); print(v, text); sys.exit(1 if v == 'stop' else 0)
