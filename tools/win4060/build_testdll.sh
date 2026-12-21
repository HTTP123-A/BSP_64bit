# build_testdll.sh [OUTDIR] - builds the test module bsp_test.dll from src/x64/test of THIS tree (header-only, cl /LD, a few seconds), so that nobody flies with an old dll (the one of 15/12 had no resume=).
#   OUTDIR default <tree>/out/testdll. Writes bsp_test.dll + bsp_test.dll.info (sha256, git commit of src/x64/test, time, the keys it reads). Prints the path of the dll on the last line.
#   w4060_run.sh calls it by itself when the dll is missing or older than a file of src/x64/test, and refuses a dll that lacks a key the call uses (-TestIni resume=1).
set -e; HERE=$(cd "$(dirname "$0")" && pwd); TREE=$(cd "$HERE/../.." && pwd); OUT=${1:-$TREE/out/testdll}; mkdir -p "$OUT"; X=$TREE/src/x64
[ -f "$X/proto/env64.txt" ] || (cd "$X" && cmd //c "proto\\env.cmd 64" >/dev/null 2>&1)
python -B - "$X" "$(cygpath -w "$OUT")" <<'PY'
import subprocess, os, sys
x, out = sys.argv[1], sys.argv[2]; os.chdir(x)
env = dict(l.rstrip('\n').split('=', 1) for l in open('proto/env64.txt', errors='replace') if '=' in l)
cl = next(p + '\\cl.exe' for p in env[next(k for k in env if k.upper() == 'PATH')].split(';') if os.path.exists(p + '\\cl.exe'))
r = subprocess.run([cl, '/nologo', '/LD', '/O1', '/GS-', '/EHsc', '/std:c++20', '/Iproto', '/w', 'test\\api.cpp', 'test\\autostart.cpp', 'test\\lifted_hit.cpp', '/Fo' + out + '\\', '/Fe' + out + '\\bsp_test.dll', '/link', '/EXPORT:bsp_test_init'],
                   env=env, capture_output=True, text=True, creationflags=0x40)
if r.returncode: print((r.stdout + r.stderr)[-1500:]); sys.exit(1)
PY
D=$OUT/bsp_test.dll; K=$(python -B -c "import sys;b=open(sys.argv[1],'rb').read();print(' '.join(k for k in ('mission','play','end','dump','fixed','speed','resume','attack_trace') if (k+'=').encode()+b'\\0' in b))" "$(cygpath -w "$D")")
{ echo "sha256 $(sha256sum "$D" | cut -c1-64)"; echo "src $(git -C "$TREE" log -1 --format=%h -- src/x64/test 2>/dev/null) $(git -C "$TREE" diff --quiet -- src/x64/test || echo DIRTY)"; echo "built $(date '+%F %T')"; echo "keys $K"; } > "$D.info"
cat "$D.info" >&2; echo "$D"
