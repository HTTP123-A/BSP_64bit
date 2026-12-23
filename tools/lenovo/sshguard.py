"""sshguard.py - one place that keeps our tooling from flooding the test machines' sshd (22/12).
Why: on 22/12 the Lenovo's sshd saw ~2000 accepted connections in 12 h (1029 in one hour) from our own flight runners and agents polling the lock and
copying packages; then "drop connection past MaxStartups" and 19 hung sshd. Windows OpenSSH cannot multiplex (ControlMaster does not work with the Git-Bash
ssh either: tested 22/12, "Failed to connect to new control master"), so the rules are: fewer calls (batched), polls with exponential backoff + jitter,
and a hard per-machine rate limit shared by every process on this PC.

  take(machine, tag)        call BEFORE every ssh/scp to that machine: waits until fewer than LIMIT (default 30) connections were started in the last 60 s
                            by anybody on this PC (token file out/ssh_rate/<machine>.log, one line per connection: epoch pid tag), then records this one.
  backoff(n, lo, hi)        lo*2**n capped at hi, +-20 % jitter (10 s -> 120 s for lock polls)
  CLI: python -B sshguard.py take MACHINE [TAG]   |   count MACHINE [SECONDS=3600]   |   tail MACHINE [N]
Env: SSHGUARD_DIR (log folder), SSHGUARD_LIMIT (per minute), SSHGUARD_OFF=1 (tests only).
"""
import os, random, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
DIR = os.environ.get('SSHGUARD_DIR') or os.path.join(HERE, '..', '..', 'out', 'ssh_rate')
LIMIT = int(os.environ.get('SSHGUARD_LIMIT', '30'))
WINDOW = 60.0
_now, _sleep = time.time, time.sleep          # tests replace these (virtual time)


def backoff(n, lo=10.0, hi=120.0):
    return min(hi, lo * (2 ** min(n, 20))) * random.uniform(0.8, 1.2)


def _path(machine):
    os.makedirs(DIR, exist_ok=True); return os.path.join(DIR, str(machine) + '.log')


def _entries(p):
    try:
        with open(p) as f: return [l.split() for l in f.read().splitlines() if l.strip()]
    except OSError: return []


def _locked(machine):
    d = os.path.join(DIR, str(machine) + '.mutex'); os.makedirs(DIR, exist_ok=True)
    for _ in range(400):
        try: os.mkdir(d); return d
        except FileExistsError:
            try:
                if _now() - os.path.getmtime(d) > 10: os.rmdir(d)          # a crashed holder
            except OSError: pass
            _sleep(0.02 + random.random() * 0.03)
    return None


def take(machine, tag='ssh'):
    """-> seconds waited. Never raises (a broken log must not stop a flight)."""
    if os.environ.get('SSHGUARD_OFF') == '1': return 0.0
    waited = 0.0
    try:
        p = _path(machine)
        while True:
            m = _locked(machine)
            try:
                t = _now(); es = _entries(p)
                recent = sorted(float(e[0]) for e in es if len(e) >= 1 and e[0].replace('.', '', 1).isdigit() and t - float(e[0]) < WINDOW)
                if len(recent) < LIMIT:
                    with open(p, 'a') as f: f.write('%.3f %d %s\n' % (t, os.getpid(), tag))
                    if len(es) > 6000:
                        keep = es[-2000:]
                        with open(p, 'w') as f: f.write(''.join(' '.join(e) + '\n' for e in keep))
                    return waited
                wait = recent[len(recent) - LIMIT] + WINDOW - t + 0.05 + random.random() * 0.5
            finally:
                if m:
                    try: os.rmdir(m)
                    except OSError: pass
            wait = max(0.1, wait); _sleep(wait); waited += wait
    except OSError:
        return waited


def count(machine, seconds=3600):
    t = _now(); return sum(1 for e in _entries(_path(machine)) if e and e[0].replace('.', '', 1).isdigit() and t - float(e[0]) < seconds)


def main(a):
    if len(a) >= 2 and a[0] == 'take': take(a[1], a[2] if len(a) > 2 else 'sh'); return 0
    if len(a) >= 2 and a[0] == 'count': print(count(a[1], float(a[2]) if len(a) > 2 else 3600)); return 0
    if len(a) >= 2 and a[0] == 'tail':
        for e in _entries(_path(a[1]))[-int(a[2] if len(a) > 2 else 20):]: print(' '.join(e))
        return 0
    print(__doc__); return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
