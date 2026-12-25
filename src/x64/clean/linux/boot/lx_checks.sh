#!/bin/bash
# lx_checks.sh [OUT] - every test of the Linux player that needs no game, no screen, no sound card and no graphics card, with all plants (lxparity 24.12).
# On a Linux machine, from anywhere: bash src/x64/clean/linux/boot/lx_checks.sh. Two tests at a time, nice 19; about 10 minutes. Last line LX_CHECKS PASS / FAIL.
# (tools/build/player.py runs the same ones in its names step, where they skip what Windows cannot build.) INFRA = could not run here, named, not a pass.
R="$(cd "$(dirname "$0")/../../../../.." && pwd)"; O="${1:-$R/out/lx_checks}"; mkdir -p "$O"; rm -f "$O"/*.rc; cd "$R" || exit 2
one() { nice -n 19 "${@:3}" > "$1/$2.txt" 2>&1; echo $? > "$1/$2.rc"; }; export -f one
T=src/x64/clean/tests; P="python3 -B"
printf '%s\n' "parity $P tools/checks/lx_parity.py --plant" "start $P $T/lx_start/run.py --plant" "boot $P $T/lx_boot/run.py --plant" "stage $P $T/lx_stage/run.py --plant" "country $P $T/lx_country/run.py --plant" \
  "paths $P $T/host_paths/run.py --plant" "profile $P $T/profile_screen/run.py --plant" "jobs $P $T/jobs/run.py --plant" "picture $P src/x64/tests/lx_picture/run.py --plant" \
  "msaa $P $T/msaa/run.py" "winmacros $P tools/checks/windows_macros.py" "owner_high $P tools/checks/owner_high.py --selftest" "user bash src/x64/imports/tests/user_test.sh $O/user" "render_thread $P src/x64/tests/d3d9/linux/render_thread.py --plant" |
  xargs -P 2 -I{} bash -c 'one "$0" $1' "$O" {}
bad=0; for f in "$O"/*.rc; do n=$(basename "$f" .rc); c=$(cat "$f"); case $c in 0) w=PASS;; 2) w=INFRA;; *) w="FAIL $c";; esac; [ "$c" = 0 ] || bad=$((bad + 1)); printf '%-14s %-8s %s\n' "$n" "$w" "$(tail -1 "$O/$n.txt" | cut -c1-120)"; done
[ $bad = 0 ] && echo "LX_CHECKS PASS" || { echo "LX_CHECKS FAIL $bad (texts in $O)"; exit 1; }
