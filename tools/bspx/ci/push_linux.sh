#!/bin/bash
# push_linux.sh [HOST ...] : runs the bspx Linux smoke test (linux_smoke.sh) on the owner's Linux hosts, from the Windows PC (Git Bash). Lane D, 17/12.
# Builds dist/bspx.pyz, stages a small folder (bspx.pyz, the BSP_Source + MOD subsets bspx wraps, the game's datatables as a read-only fixture),
# and hands it to the private runner MOD/tools/autotest/ub.sh, which knows how to reach each host (no address is written in this repository).
# HOST: the runner's host aliases; default = $BSPX_CI_HOSTS or "ci_hosts" in local.json. Exit 0 = every host passed.
# Writes only the stage folder (temp) and ~/bsp_ci/agents/bspx_ci on the hosts. Never installs, never starts the game.
set -u -o pipefail
HERE=$(cd "$(dirname "$0")" && pwd); BX=$(dirname "$HERE"); SRC=${BSPX_SOURCE:-$(cd "$BX/../.." && pwd)}
MOD=${BSPX_MOD:-"C:/BSP/Battlestation Pacifics/MOD"}; UB=${BSPX_UB:-"$MOD/tools/autotest/ub.sh"}
PY=${PY:-py -3}
HOSTS=("$@")
if [ ${#HOSTS[@]} -eq 0 ]; then
  if [ -n "${BSPX_CI_HOSTS:-}" ]; then read -r -a HOSTS <<< "${BSPX_CI_HOSTS//,/ }"
  else read -r -a HOSTS <<< "$($PY -c "import json,sys; print(' '.join(json.load(open(sys.argv[1])).get('ci_hosts', [])))" "$SRC/local.json" 2>/dev/null)"; fi
fi
[ ${#HOSTS[@]} -gt 0 ] || { echo "no hosts: give them as arguments, in BSPX_CI_HOSTS or as ci_hosts in local.json"; exit 2; }
[ -f "$UB" ] || { echo "no runner $UB (set BSPX_UB)"; exit 2; }
GAME=${BSPX_GAME:-"$SRC/out/game"}
[ -d "$GAME/scripts/datatables" ] || { echo "no $GAME/scripts/datatables (set BSPX_GAME)"; exit 2; }

$PY -B "$BX/make.py" --no-exe || exit 2
T=$(mktemp -d) || exit 2; S=$T/bspx_ci_stage; mkdir -p "$S/src/tools/build" "$S/mod/tools" "$S/mod/agents/codex" "$S/fixtures/game/scripts"
trap 'rm -rf "$T"' EXIT
cp "$BX/dist/bspx.pyz" "$HERE/linux_smoke.sh" "$S/"
cp -r "$SRC/tools/faultsim" "$S/src/tools/"
cp "$SRC/tools/build/playing.py" "$S/src/tools/build/" 2>/dev/null; : > "$S/src/tools/build/player.py"     # bspx finds the tree by these two (stub)
# bsptool without its reports and old copies (*.bak*, *.__pre_reorg)
(cd "$MOD/tools" && find bsptool -path '*/reports' -prune -o -path '*/__pycache__' -prune -o -type f ! -name '*.bak*' ! -name '*__pre_reorg' -print | tar -cf - -T -) | tar -xf - -C "$S/mod/tools"
(cd "$MOD/agents/codex" && tar -cf - --exclude='*.log' --exclude=__pycache__ classdb) | tar -xf - -C "$S/mod/agents/codex"
cp -r "$GAME/scripts/datatables" "$S/fixtures/game/scripts/"; cp "$GAME/gamemode.lua" "$S/fixtures/game/" 2>/dev/null
echo "staged $(du -sh "$S" | cut -f1) in $S"
bad=0
for h in "${HOSTS[@]}"; do
  echo "===== $h"
  bash "$UB" "$h" bspx_ci "PY=python3 bash bspx_ci_stage/linux_smoke.sh" "$S" 2>&1 | tee "$T/$h.txt"; rc=$?
  { [ $rc -eq 0 ] && grep -q '^BSPX_SMOKE pass=[1-9][0-9]* fail=0$' "$T/$h.txt"; } || bad=$((bad+1))
done
echo "push_linux: ${#HOSTS[@]} host(s), $bad failed"
[ $bad -eq 0 ]
