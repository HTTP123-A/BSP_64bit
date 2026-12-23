#!/bin/bash
# l4_check.sh [plant] (linux_p L4) - on big after build_l4.sh: the Windows game's records (TRACE, default linuxhost's trace.rec of 16.12, 30 frames)
# through r4null, then turned into Direct3D 9 calls into the Linux facade (d3d9_replay, null renderer), its records through r4null, l4_check.py.
# "plant": the same with one draw left out (draw:100000) and with one byte of a buffer upload changed (byte:5000); the check must catch both. Output files in OUT (default /mnt/bspfast/bsp_native/l4).
TRACE="${TRACE:-$HOME/bsp_ci/agents/linuxhost/traces/trace.rec}"; OUT="${OUT:-/mnt/bspfast/bsp_native/l4}"; mkdir -p "$OUT"
EXP=$(head -1 x64/clean/linux/r4null_expected.txt)
nice -n 10 ./r4null "$TRACE" > "$OUT/in_r4null.txt" 2>&1
if [ "$1" = plant ]; then
  for P in ${PLANTS:-draw:100000 byte:5000}; do echo "plant $P:"
    L4_PLANT=$P nice -n 10 ./d3d9_replay "$TRACE" "$OUT/plant.rec" 0xFFFFFFFF "$OUT/plant_replay.log" > "$OUT/plant_replay.txt" 2>&1
    nice -n 10 ./r4null "$OUT/plant.rec" > "$OUT/plant_r4null.txt" 2>&1; rm -f "$OUT/plant.rec"
    python3 x64/d3d9/linux/l4_check.py "$OUT/in_r4null.txt" "$OUT/plant_r4null.txt" "$OUT/plant_replay.txt" --expected "$EXP" --expect-fail
  done
else
  nice -n 10 ./d3d9_replay "$TRACE" "$OUT/out.rec" 0xFFFFFFFF "$OUT/replay.log" > "$OUT/replay.txt" 2>&1; cat "$OUT/replay.txt"
  nice -n 10 ./r4null "$OUT/out.rec" > "$OUT/out_r4null.txt" 2>&1
  python3 x64/d3d9/linux/l4_check.py "$OUT/in_r4null.txt" "$OUT/out_r4null.txt" "$OUT/replay.txt" --expected "$EXP"
fi
