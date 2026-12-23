#!/bin/bash
# a40_long.sh - the long Linux-host runs on the a40 host (owner: up to 100 cores there, nice 19, only ~/bsp_farm; this script takes at most 32).
# Runs in ~/bsp_farm/linuxhost on A40 with the static host built on big (A40 has gcc 11; the oracle objects need gcc 13):
#   on big:  make -j8 -f linux_sim.mk sim_static   (in ~/bsp_ci/agents/linuxhost), then copy sim_static, game/, snaps/, fn_ora/bsp_hybrid.exe,
#            clean/linux/settings_keys.tsv into ~/bsp_farm/linuxhost on A40 (LINUX_TEST_HOST.md 6f has the one-line copy)
#   on A40:  bash a40_long.sh [JOBS]   -> out/<date>/<job>.txt and out/<date>/SUMMARY.txt (one line per job: PASS / FAIL / INFRA)
# Limits of the oracle (fn_ora, not ours to change): 1.5 s of CPU per case (ITIMER_VIRTUAL; A40 at load ~90 is ~1.5x slower than big, so
# world runs stay <= 300 ticks and captain <= 600 here (900-1200 pass alone, not beside 30 jobs on a host at load 95: the hyperthreads halve speed; the long captain stays in big's nightly); 400 world / 900+ captain end in "endless loop" = the timer) and 32 MB of its own
# heap, never reused (~22 KB per frame: a case stays < ~500 ticks). Frames past 25 wait for the atomic snapshot (exe faults at frame 26 in
# the gun update 0x864FE0, torn guest64 snapshot suspected). Longer play = more snapshots, not longer cases.
cd "$(dirname "$0")" || exit 2
P=${1:-32}; [ "$P" -gt 32 ] && P=32
D=out/$(date +%Y%m%d_%H%M); mkdir -p "$D"
export ORA_EXE=$PWD/fn_ora/bsp_hybrid.exe GAME=$PWD/game/scripts KEYS=$PWD/clean/linux/settings_keys.tsv LC_ALL=C
S=snaps/gate.snp.gz
{
  for c in 36000000000 864000000000 4320000000000; do echo "snap_world_300_clock$c|SNAP=$S SNAP_CLOCK=$c TICKS=300 SNAP_TOL=0.15|snap"; done
  for x in 0 1; do echo "snap_frame_25_x$x|SNAP=$S SNAP_MODE=frame TICKS=25 $( [ $x = 1 ] && echo SNAP_X=1 )|snap"; done
  echo "snap_frame_25_shots|SNAP=$S SNAP_MODE=frame SNAP_SHOTS=1 TICKS=25|snap"
  for k in "Fletcher" "Atlanta" "Iowa" "Yamato" "Hornet" "Elco"; do
    for w in 0 1; do echo "captain_600_${k}_swell$w|TICKS=600 SWELL=$w|captain $k"; done
    echo "ships_600_$k|TICKS=600|ships $k"; done
} > "$D/jobs.txt"
run() {
  IFS='|' read -r name envs args <<< "$1"
  s0=$(date +%s)
  env $envs nice -n 19 setarch -R ./sim_static $args > "$D/$name.txt" 2>&1
  l=$(tail -1 "$D/$name.txt"); f=$(grep -c ' FAIL' "$D/$name.txt"); i=$(grep -c 'INFRA' "$D/$name.txt")
  v=PASS; echo "$l" | grep -qE '^[1-9][0-9]* tests, 0 not equal, 0 without' && [ "$f" = 0 ] || v=FAIL; [ "$i" != 0 ] && v="$v+INFRA"
  echo "$v $name: $l, $f FAIL verdicts ($(( $(date +%s) - s0 )) s)"
}
export -f run; export D
xargs -P "$P" -I{} bash -c 'run "$@"' _ {} < "$D/jobs.txt" | sort > "$D/SUMMARY.txt"
cat "$D/SUMMARY.txt"; echo "A40LONG $(grep -c '^PASS ' "$D/SUMMARY.txt") pass / $(wc -l < "$D/SUMMARY.txt") jobs -> $D"
