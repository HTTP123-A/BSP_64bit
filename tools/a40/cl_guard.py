"""cl_guard.py - the disk guard in front of the compile worker on the A40 (23.12). Deployed to ~/bsp_farm/bin/cl_guard.py.
local.json helper "a40": "worker": "'$HOME/bsp_farm/bin/cl_guard.py'" - same arguments as tools/build/remote_cl.py, which it then runs
(~/bsp_farm/mw/remote_cl.py, or CL_GUARD_WORKER). The worker builds from /dev/shm, but falls back to building on /E (shared, nearly full)
when a game run uses /dev/shm or the RAM cap is reached, and every such build left its objects there (13 GB on 23.12).
First disk_guard.sh cl removes those objects when untouched for 48 h (no build holding the lock), then it refuses under 40 GB free on ~/bsp_farm's disk:
player.py then gets {"ok": false, "why": [...]} like any other refusal of the worker and compiles at home."""
import json, os, subprocess, sys
HOME = os.path.expanduser('~')
WORKER = os.environ.get('CL_GUARD_WORKER', HOME + '/bsp_farm/mw/remote_cl.py')
GUARD = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'disk_guard.sh')
try: r = subprocess.run(['nice', '-n', '19', 'bash', GUARD, 'cl'], stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=900); rc, err = r.returncode, r.stderr
except (OSError, subprocess.TimeoutExpired) as e: rc, err = 2, 'INFRA: disk guard (cl) did not run: %s' % e
if rc != 0:
    sys.stdin.readline()                                  # player.py's first line, answered like remote_cl.py's own refusals
    why = ([l for l in err.splitlines() if l.strip()] or ['INFRA: disk guard (cl) exit %d' % rc])[-1]
    sys.stdout.write(json.dumps({'ok': False, 'why': [why]}) + '\n'); sys.stdout.flush(); sys.exit(0)
os.execv(sys.executable, [sys.executable, '-u', WORKER] + sys.argv[1:])
