#!/bin/bash
# torp_win.sh NAME JOBDIR - a TORP_* job (torp_jobs.sh) flown HIDDEN on Windows, win4060 slot 2, TRAIN3_data package, from the kit (D:/BSP_work/ops/TRAIN.md rule 15).
#   win_feat.sh does not do it any more: the lock refuses its runner, and the kit has no W4060_DELTA (ignored without a word: the first TORP_WNG flew the bare mission). So the
#   tail goes as W4060_OVERLAY, and since a file of the package itself wins over an overlay (usn_2_java.lua is one), it rides on scripts/global/timetable.lua, which the
#   package does not have: a hook there runs tail.lua the moment the mission calls SetThink(this, TORP.think). torp_win.sh stage NAME JOBDIR OUTDIR: only write that overlay.
main() {
STAGE=; [ "$1" = stage ] && { STAGE=$4; shift; }
N=${1:?name}; JD=$(cd "${2:?job dir}" && pwd) || exit 2; case "$N" in *[!A-Za-z0-9_]*) echo "bad run name '$N'"; exit 2;; esac
PK=${VIS_PK:-D:/BSP_work/train3/package/TRAIN3_data}; GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; RT=D:/BSP_work/ng2_visuals/runs/win; KIT=D:/BSP_work/kit
. <(tr -d '\r' < "$JD/job.env"); D=${STAGE:-$RT/_torp/$N}; rm -rf "${D:?}"; mkdir -p "$D/scripts/global"; [ -d "$JD/save" ] && cp -r "$JD/save/." "$D/"
THINK=$(sed -n "1s/.*think = '\([^']*\)'.*/\1/p" "$JD/tail.lua"); [ -n "$THINK" ] || { echo "RUN INFRA $N no think in tail.lua"; exit 2; }
{ cat "$GAME/scripts/global/timetable.lua"; printf '\nlocal function TORPInstall()\n'; cat "$JD/tail.lua"; printf '\nend\nlocal TORPSet = SetThink\nSetThink = function(this, name, ...)\n\tif name == "%s" and not TORPDone then TORPDone = true; local ok, e = pcall(TORPInstall); print("TORP hook " .. tostring(ok) .. " " .. tostring(e)); if not ok then print("TORP ERROR hook") end end\n\treturn TORPSet(this, name)\nend\n' "$THINK"; } > "$D/scripts/global/timetable.lua"
(cd "$D" && find . -type f) | while read -r q; do [ ! -e "$PK/BSP64/user/$q" ] || echo "$q"; done | grep . && { echo "RUN INFRA $N the package has these files itself: an overlay does not replace them"; exit 2; }
[ -z "$STAGE" ] || exit 0
X=$(printf '%b' "$SHOTS" | grep -v '^$' | tr '\n' ';'); rm -rf "${RT:?}/out/w4060/$N"
G=$RT W4060_MACHINE=win4060_2 W4060_OVERLAY="$D" W4060_PKGKEY=a22a82ad9eb9 W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-14000} BSP_TESTDLL=${BSP_TESTDLL:-D:/BSP_work/ng2_visuals/testdll/bsp_test.dll} \
  W4060_HR_ARGS="-Res ${W}x$H -Shots 999999999 -ShotClock 0 -D3d9Extra '${X%;}'" bash $KIT/tools/win4060/w4060_run.sh $N "$PK" $MISSION $PLAY "" $LIMIT > "$RT/r_$N.txt" 2>&1; r=$?
rm -rf "${RT:?}/$N"; mv "$RT/out/w4060/$N" "$RT/$N" 2>/dev/null; cp "$RT/r_$N.txt" "$RT/$N/remote.txt" 2>/dev/null
echo "RUN $N rc $r | $(tail -n1 "$RT/r_$N.txt" | cut -c1-420) | $(ls "$RT/$N/shots" 2>/dev/null | wc -l) pictures"; exit $r
}
main "$@"
