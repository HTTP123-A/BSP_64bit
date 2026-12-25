#!/bin/bash
# m2_check.sh [run folder on big] - on the main PC (Python with PIL): fetches a finished m2_boot.sh run (m2_out.txt, m2_r4lib.log, m2shots/) from big
# and gives the M2 verdict with L4's r3_check.py: shots written, no shader cache miss, no blank shot, and with M2_GOLDEN=<local folder of Windows
# frame_N.png> the picture against the Windows golden. M2_PLANT=1: the run was the plant (empty shader cache): must FAIL (CAUGHT). Pictures stay local
# (scratch folder), never published.
H="$(cd "$(dirname "$0")" && pwd)"; MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; T="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" | cut -d= -f2)";   # big, as ub.sh names it
. "$H/play_guard.sh" || exit 75   # 23.12: nothing starts on big while the owner plays on its desktop (play_guard.sh)
 X64="$(cd "$H/../../.." && pwd)"; RUN="${1:-bsp_ci/agents/${LB_NAME:-lxm1}/x64/runr}"
D="${M2_DIR:-$(mktemp -d)}"; mkdir -p "$D/m2shots"; rm -f "$D"/m2shots/*
scp -q "$T:$RUN/m2_out.txt" "$T:$RUN/m2_r4lib.log" "$D/" && scp -q "$T:$RUN/m2shots/*.png" "$D/m2shots/" || { echo "M2 FAIL: no run to fetch"; exit 1; }
sed -i "s|SHOT [^ ]*/m2shots/|SHOT $D/m2shots/|" "$D/m2_out.txt"
python "$X64/renderer/linux/r3_check.py" "$D/m2_out.txt" "$D/m2_r4lib.log" ${M2_GOLDEN:+--golden "$M2_GOLDEN"} $([ -n "$M2_PLANT" ] && echo --expect-fail) | sed 's/^R3 /M2 /; s/^PLANT /M2 PLANT /'
python - "$D/m2shots" <<'P'
import sys, glob
from PIL import Image, ImageChops
f = sorted(glob.glob(sys.argv[1] + '/frame_*.png'), key=lambda p: int(p.split('_')[-1][:-4]))
n = lambda p: p.replace('\\', '/').split('/')[-1]
if len(f) > 1: print('M2 still menu: ' + ', '.join('%s vs %s %s' % (n(f[i-1]), n(f[i]), 'same' if not ImageChops.difference(Image.open(f[i-1]).convert('RGB'), Image.open(f[i]).convert('RGB')).getbbox() else 'differs') for i in range(1, len(f))))
P
echo "M2 pictures: $D/m2shots"
