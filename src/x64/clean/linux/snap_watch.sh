#!/bin/bash
# snap_watch.sh: waits for new atomic snapshots in big's snaps/ (lane B puts snap_B10xx_*_atomic.bin.gz there) and runs each once:
# load check (torn lists, collision testers), snapframe (25 frames, key X, our C++ below the exe's step, 0.05) and two 1000-frame server runs
# (exe only; all our C++ rows of LH_EXTRA). One verdict line goes to MOD\agents\sub\g2_status.txt. A polling loop in its own process
# (no cron): bash src/x64/clean/linux/snap_watch.sh [seconds between looks, default 120] &   ONCE=1 runs what is new and stops.
# The snapshots already graded are listed in out/linux/sim/snap_watch_done.txt (delete a line there to grade one again).
H="$(cd "$(dirname "$0")" && pwd)"; C="$H/.."; R="$(cd "$C/../../.." && pwd)"; OUT="$R/out/linux/sim"; mkdir -p "$OUT"
UB="$R/../Battlestation Pacifics/MOD/tools/autotest/ub.sh"; STATUS="$R/../Battlestation Pacifics/MOD/agents/sub/g2_status.txt"
DONE="$OUT/snap_watch_done.txt"; touch "$DONE"; WAIT="${1:-120}"
CORE="${LH_CORE:-/home/phuong/bsp_ci/agents/faultsim/core_g2e6daa8a7b7_1216/core.a}"
export GAME="${GAME:-/c/BSP/BSP_Source/out/game}"
# the main PC is the owner's gaming PC: this shell and everything it starts run at idle priority, and nothing starts while the game runs
[ -r /proc/$$/winpid ] && powershell.exe -NoProfile -Command "(Get-Process -Id $(cat /proc/$$/winpid)).PriorityClass = 'Idle'" > /dev/null 2>&1
notPlaying() { python -B "$H/wait_not_playing.py" "$1" || { echo "snap_watch: cannot tell whether the game runs: waiting 10 min"; sleep 600; return 1; }; }
while :; do
  notPlaying "the snapshot look" || continue
  for s in $(bash "$UB" big linuxhost "ls snaps/ 2>/dev/null | grep -E '^snap_B[0-9]+_.*_atomic\.bin\.gz$'" 2>/dev/null | tr -d '\r'); do
    grep -qx "$s" "$DONE" && continue
    # still being copied? the size must stand for a minute
    a=$(bash "$UB" big linuxhost "stat -c %s snaps/$s" 2>/dev/null | tail -1); sleep 60; b=$(bash "$UB" big linuxhost "stat -c %s snaps/$s" 2>/dev/null | tail -1)
    [ -n "$a" ] && [ "$a" = "$b" ] || continue
    notPlaying "grading $s" || continue
    W=$(cd "$C" && find own/weapons -name '*.cpp' | grep -v 'own/weapons/missiles/\|own/weapons/racks/launch.cpp' | sort | tr '\n' ' ')   # the missile files need the DLL's headers
    t0=$(date +%s)
    o=$(cd "$R" && LH_CORE="$CORE" LH_EXTRA="own/ai own/planes $W own/units own/mission own/script own/lua64.cpp own/crt.cpp" bash "$H/linux_sim.sh" "S=snaps/$s
      l=\$(SNAP=\$S SERVE_FRAMES=1 SERVE_PROFILE=0 setarch -R ./bspserver serve 2>&1 | grep -E 'torn|consistent|without collision' | head -2 | tr '\n' ' ')
      f=\$(SNAP=\$S SNAP_MODE=frame SNAP_X=1 TICKS=25 SNAP_TOL=0.05 nice -n 19 setarch -R ./sim snap 2>&1); fv=\$(echo \"\$f\" | tail -1); ff=\$(echo \"\$f\" | grep -c ' FAIL')
      e=\$(SNAP=\$S SERVE_EXE_ONLY=1 SERVE_FRAMES=1000 SERVE_PROFILE=0 timeout 1200 nice -n 19 setarch -R ./bspserver serve 2>&1 | grep -E '^serve: [0-9]+ frames|INFRA' | tail -1)
      u=\$(SNAP=\$S SERVE_FRAMES=1000 SERVE_PROFILE=0 timeout 1200 nice -n 19 setarch -R ./bspserver serve 2>&1 | grep -E '^serve: [0-9]+ frames|INFRA' | tail -1)
      echo \"WATCH load: \$l\"; echo \"WATCH snapframe: \$fv, \$ff FAIL\"; echo \"WATCH exe: \$e\"; echo \"WATCH ours: \$u\"" 2>&1)
    load=$(echo "$o" | grep '^WATCH load:' | cut -c13-); sf=$(echo "$o" | grep '^WATCH snapframe:' | cut -c18-)
    ex=$(echo "$o" | grep '^WATCH exe:' | grep -oE '[0-9]+ frames reached|INFRA.*' | head -1); us=$(echo "$o" | grep '^WATCH ours:' | grep -oE '[0-9]+ frames reached|INFRA.*' | head -1)
    v=PASS
    echo "$load" | grep -q 'consistent' || v=INFRA
    echo "$load" | grep -q 'without collision' && v=INFRA
    [ "$v" = PASS ] && { echo "$sf" | grep -qE '^[1-9][0-9]* tests, 0 not equal.*, 0 FAIL$' || v=FAIL; }
    [ "$v" = PASS ] && { [ "$ex" = "1000 frames reached" ] && [ "$us" = "1000 frames reached" ] || v=FAIL; }
    [ -z "$sf" ] && v=INFRA
    line="  [simgate $(date +%H:%M)] $s: $v | load: ${load:-?} | snapframe: ${sf:-?} | 1000 frames exe-only: ${ex:-?}, all C++: ${us:-?} ($(( $(date +%s) - t0 )) s, linuxhost $(cd "$R" && git rev-parse --short HEAD))"
    echo "$line"; echo "$line" >> "$STATUS"; echo "$s" >> "$DONE"
  done
  [ -n "$ONCE" ] && exit 0
  sleep "$WAIT"
done
