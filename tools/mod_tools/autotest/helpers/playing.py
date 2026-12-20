# playing.py (helpers) - thin call into the ONE implementation C:\BSP\BSP_Source\tools\build\playing.py (folders from its local.json, out\game and out\game64).
# Contract of THIS helper (callers: playing.sh and Python users): exit 0 = the owner plays OR WE CANNOT TELL, exit 1 = really closed. Never anything else.
# The real script answers 1 = closed, 0 = plays, 2 = it failed; here everything except an exact 1 becomes 0 (= do not proceed). Old copy: scratch\bspx_runs\helpers_playing_old.py
import subprocess, sys
REAL = r'C:\BSP\BSP_Source\tools\build\playing.py'
try:
    r = subprocess.run([sys.executable, '-B', REAL], capture_output=True, text=True, timeout=90)
    sys.stdout.write(r.stdout); sys.stderr.write(r.stderr)
    code = r.returncode
except Exception as x:
    print('helpers/playing.py: cannot ask %s (%s: %s): treat as playing' % (REAL, type(x).__name__, x), file=sys.stderr)
    code = 2
sys.exit(1 if code == 1 else 0)
