# build_testdll.sh [OUTDIR] - builds the test module bsp_test.dll from src/x64/test of THIS tree (header-only, cl /LD, a few seconds), so that nobody flies with an old dll (the one of 15/12 had no resume=).
#   OUTDIR default <tree>/out/testdll. Writes bsp_test.dll + bsp_test.dll.info (sha256, git commit of src/x64/test, time, the keys it reads). Prints the path of the dll on the last line.
#   w4060_run.sh calls it by itself when the dll is missing or older than a file of src/x64/test, and refuses a dll that lacks a key the call uses (-TestIni resume=1).
# build_testdll.sh --if-old [OUTDIR]: builds only when the dll is missing or older than a file of src/x64/test (flight scripts call it once, before their flights).
IFOLD=0; [ "$1" = --if-old ] && { IFOLD=1; shift; }
set -e; HERE=$(cd "$(dirname "$0")" && pwd); TREE=$(cd "$HERE/../.." && pwd); OUT=${1:-$TREE/out/testdll}; mkdir -p "$OUT"; X=$TREE/src/x64
if [ $IFOLD = 1 ] && [ -f "$OUT/bsp_test.dll" ] && [ -z "$(find "$X/test" -newer "$OUT/bsp_test.dll" -type f | head -1)" ]; then echo "$OUT/bsp_test.dll"; exit 0; fi
[ -f "$X/proto/env64.txt" ] || (cd "$X" && cmd //c "proto\\env.cmd 64" >/dev/null 2>&1)
python -B - "$X" "$(cygpath -w "$OUT")" <<'PY'
import subprocess, os, sys
x, out = sys.argv[1], sys.argv[2]; os.chdir(x)
env = dict(l.rstrip('\n').split('=', 1) for l in open('proto/env64.txt', errors='replace') if '=' in l)
cl = next(p + '\\cl.exe' for p in env[next(k for k in env if k.upper() == 'PATH')].split(';') if os.path.exists(p + '\\cl.exe'))
r = subprocess.run([cl, '/nologo', '/LD', '/O1', '/GS-', '/EHsc', '/std:c++20', '/Iproto', '/w', *sorted('test\\' + f for f in os.listdir('test') if f.endswith('.cpp')), '/Fo' + out + '\\', '/Fe' + out + '\\bsp_test.new.dll', '/link', '/EXPORT:bsp_test_init'],
                   env=env, capture_output=True, text=True, creationflags=0x40)
if r.returncode: print((r.stdout + r.stderr)[-1500:]); sys.exit(1)
PY
# 24.12 harness: built as bsp_test.new.dll, then renamed: a flight copying the dll meanwhile gets the old or the new one, never half of one
mv -f "$OUT/bsp_test.new.dll" "$OUT/bsp_test.dll"; rm -f "$OUT/bsp_test.new.lib" "$OUT/bsp_test.new.exp"
D=$OUT/bsp_test.dll; K=$(python -B -c "import sys;b=open(sys.argv[1],'rb').read();print(' '.join(k for k in ('mission','play','end','dump','fixed','speed','resume','formation','attack_trace','load_delay','gui') if (k+'=').encode()+b'\\0' in b))" "$(cygpath -w "$D")")
{ echo "sha256 $(sha256sum "$D" | cut -c1-64)"; echo "src $(git -C "$TREE" log -1 --format=%h -- src/x64/test 2>/dev/null) $(git -C "$TREE" diff --quiet -- src/x64/test || echo DIRTY)"; echo "built $(date '+%F %T')"; echo "keys $K"; } > "$D.info"
cat "$D.info" >&2; echo "$D"
