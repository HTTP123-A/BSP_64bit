#!/bin/bash
# fx_win.sh NAME JOBDIR - a job folder (job.env, camera tail) flown HIDDEN on Windows (win4060 slot 2, TRAIN3_data) through the KIT runner (TRAIN.md rule 15).
#   The kit has no W4060_DELTA (win_feat.sh relies on it: its tail and settings never arrive there). So: the camera comes in a data overlay (scripts/global/timetable.lua, a file
#   the package does not carry, + fx_hook.lua, which holds the tails of PW02 and IJN23), the renderer settings as options= of d3d9.ini, as on Linux (the shipped list + RENDER).
#   probe= makes the runner bring the renderer's own log (bsp_r4lib.log), the proof that the settings arrived.
main() {
N=${1:?name}; JD=$(cd "${2:?job dir}" && pwd) || exit 2; case "$N" in *[!A-Za-z0-9_]*) echo "bad run name '$N'"; exit 2;; esac
RT=D:/BSP_work/ng2_visuals/runs/win; PK=D:/BSP_work/train3/package/TRAIN3_data; OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,ocean_v5_region=1,ocean_v5_shore=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1,thin=2,post_sun=1"
MISSION=; PLAY=60; LIMIT=; SHOTS=; W=1280; H=720; RENDER=; . <(tr -d '\r' < "$JD/job.env"); case "$MISSION" in PW02|IJN23) ;; *) echo "RUN INFRA $N: fx_hook.lua has no tail for $MISSION"; exit 2;; esac
SC=$(printf '%b' "$SHOTS" | sed -n 's/^shot_clock=//p'); X=$(printf '%b' "$SHOTS" | grep -v '^shot_clock=\|^$' | tr '\n' ';')
HR="-Res ${W}x$H -Shots 999999999 -ShotClock ${SC:-0} -D3d9Extra '${X}options=$OPT,$(echo $RENDER | tr ' ' ',');probe=960,540@$((PLAY - 4))'"
mkdir -p "$RT/out/w4060"; [ -f "$RT/out/win4060_ssh.txt" ] || { echo "no ssh file"; exit 2; }
G=$RT W4060_MACHINE=win4060_2 W4060_OVERLAY=$RT/_fx_overlay W4060_PKGKEY=a22a82ad9eb9 W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-14000} BSP_TESTDLL=D:/BSP_work/ng2_visuals/testdll/bsp_test.dll \
  W4060_HR_ARGS="$HR" bash D:/BSP_work/kit/tools/win4060/w4060_run.sh $N "$PK" $MISSION $PLAY "" ${LIMIT:-$((PLAY + 600))} > "$RT/r_$N.txt" 2>&1; r=$?
[ $r = 3 ] || { rm -rf "${RT:?}/$N"; mv "$RT/out/w4060/$N" "$RT/$N"; cp "$RT/r_$N.txt" "$RT/$N/remote.txt"; cp "$JD/job.env" "$RT/$N/"; }
echo "RUN $N rc $r | $(tail -n1 "$RT/r_$N.txt" | cut -c1-420) | $(ls "$RT/$N/shots" 2>/dev/null | wc -l) pictures | $(grep -c 'VIS pose' "$RT/$N/guest64.log") poses"; exit $r
}
main "$@"
