#!/bin/bash
# a40_fly.sh ID RUN [MODE=win] [PLAY_S=3600] [SPEED=3]  - a hidden flight of one missionkit mission on the A40 (Linux, headless), started on the main PC.
#   MODE: win | help | loss | noeffect | ckpt | soak (okin_tail.lua says what each does), none = the mission as it is, no auto-play; kit:win|loss|soak = the
#         kit's own tail (tools/missionkit/flights/mk_tail.lua). PLAY_S: longest play in seconds of the MISSION clock; the flight ends 30 s after won / lost and 40 s of game time more (the result page).
#   SPEED: the test driver's clock factor (G64_TEST speed=); times the mission's own time compression. SPEED=1 for frame times (ms per frame).
#   env: OVER=<folder with overlay/ from mk.py compile --out, laid over the stage: a new script flies without a new stage>,
#        STAGE=<data stage> (default $BIGMAP_WORK/mission/st_<ID without WW2>_FLY when it is finished = has the mission's script and English texts, else st_<..>), PKG=<Linux package folder on the A40>, DATA=<game data there>,
#        SHOT_CLOCK=15 (a picture every so many s of mission clock), CKPT=1 (mode ckpt: which checkpoint), PLAY_B=600 (ckpt: play after the load),
#        DIFF=0|1|2 (easy, normal, hard; not set: the level of the fresh profile = 1), JOB=<folder in /dev/shm of the A40, default formation>, BIGMAP_WORK=<results, default D:/BSP_work/formation>,
#        MKDIR_=<missionkit folder with missions/*.json>, RES=1280x720, LOAD_WAIT=3600 (s to wait while the A40's load is over MAXLOAD=95 of 112), KEEP=1 (leave the run on the A40), DRY=1 (upload and gates, no game), NOJUDGE=1,
#        EXTRA_D3D9=shot_every=300 (a picture every 300 frames too: the only way to a picture of the RESULT PAGE, where the mission clock stands; shots.py puts it into stages/),
#        ALLSHOTS=1 (every picture comes home; default: only the one chosen per stage and the sheet, chosen on the A40: TRAIN.md rule 16)
#   Result: $BIGMAP_WORK/flight/<ID>_<RUN>/ : run/engine.log, run/guest64.log (ckpt: run2/ too), stages/ (one picture per stage, sheet.jpg),
#        flight.conf, machine.txt, tail.lua, judge.txt, pace.json, pace.svg. Last line: the verdict of pace_judge.py.  Exit 0 PASS, 1 FAIL, 2 INFRA.
# Defaults (24.12): package = train 3 release of the Linux lane, tree 5c0514240; data = B20.11 (B2011-5b2454e8b2b0), both in /dev/shm of the A40 and gone
# after a reboot there. big (the jump host) gets nothing: a40.py.
main() {
ID=${1:?mission id}; RUN=${2:?run name}; MODE=${3:-win}; PLAY=${4:-3600}; SPEED=${5:-3}
case "$ID$RUN" in *[!A-Za-z0-9_.-]*) echo "INFRA ID and RUN: letters, digits, _ . -"; exit 2;; esac; case "$DIFF" in ""|0|1|2) ;; *) echo "INFRA DIFF=0|1|2"; exit 2;; esac
HERE=$(cd "$(dirname "$0")" && (pwd -W 2>/dev/null || pwd)); PY="python -B"; export BIGMAP_WORK=${BIGMAP_WORK:-D:/BSP_work/formation}; B=$BIGMAP_WORK; ST=${STAGE:-$B/mission/st_${ID#WW2}}; L=$B/flight/${ID}_$RUN
PKG=${PKG:-/dev/shm/sweep146/t3pkg}; DATA=${DATA:-/dev/shm/memguard/data_game_data_b2011}; RD=/dev/shm/${JOB:-formation}/flights/${ID}_$RUN; A="env MSYS_NO_PATHCONV=1 $PY $HERE/a40.py"      # NO_PATHCONV: Git Bash turned /dev/shm/.. into C:/Program Files/Git/dev/shm/.. (first try 24.12: the upload went into the home folder)
bash -n "$HERE/a40_remote.sh" || { echo "INFRA a40_remote.sh does not parse"; exit 2; }
[ -d "$ST/overlay" ] || [ -d "${ST}_FLY/overlay" ] || { echo "INFRA no stage $ST (STAGE=)"; exit 2; }
[ ! -e "$L" ] || { rm -rf "${L:?}.old"; mv "$L" "$L.old"; }; mkdir -p "$L"
$PY "$HERE/tail.py" "$ID" "$MODE" --ckpt "${CKPT:-1}" --speed "$SPEED" ${MKDIR_:+--kit "$MKDIR_"} --out "$L" || exit 2          # tail.lua, names.txt (LUA=, LOGID=)
. "$L/names.txt"
ready() { [ -f "$1/overlay/$LUA" ] && grep -aq "$KEYP" "$1/overlay/lockit/englishauthentic.lan" 2>/dev/null; }      # the mission's script and its texts are in the stage (DATA_ID.txt comes first, it says nothing)
[ -n "$STAGE" ] || ! ready "${ST}_FLY" || ST=${ST}_FLY
ready "$ST" || { echo "INFRA stage $ST is not finished: no $LUA or no $KEYP texts in overlay/lockit/englishauthentic.lan"; exit 2; }; echo "stage $ST"

if [ "$MODE" = none ]; then T=""; else T="--lua $LUA --tail $L/tail.lua"; fi
$PY "$HERE/stage_tar.py" "$ST" "$L/ov.tar" ${OVER:+--over "$OVER"} --scene "$SCENE" --party "$PARTY" ${DIFF:+--difficulty $DIFF --id $ID} $T | tee "$L/stage.txt" || exit 2; [ "${PIPESTATUS[0]}" = 0 ] || exit 2
R_=${RES:-1280x720}; LIMIT=${LIMIT:-$(( PLAY / SPEED + 900 ))}
{ for v in ID LOGID PKG DATA PLAY SPEED MODE LIMIT DIFF; do echo "$v=${!v}"; done; echo "CKPT=${CKPT:-1}"; echo "PLAY_B=${PLAY_B:-600}"; echo "SHOT_CLOCK=${SHOT_CLOCK:-15}"; echo "W_=${R_%x*}"; echo "H_=${R_#*x}"
  echo "MAXLOAD=${MAXLOAD:-95}"; echo "EXTRA_TEST='$EXTRA_TEST'"; echo "EXTRA_D3D9='$EXTRA_D3D9'"; } > "$L/flight.conf"
[ -z "$DRY" ] || { echo "DRY: $L"; exit 0; }
$A run "rm -rf $RD" < /dev/null && $A put "$RD" "$L/ov.tar" "$L/flight.conf" "$HERE/a40_remote.sh" "$HERE/shots.py" || { echo "INFRA upload"; exit 2; }; rm -f "$L/ov.tar"
T0=$(date +%s); while :; do S=$($A run "bash $RD/a40_remote.sh start $RD" < /dev/null 2>&1 | tail -1); echo "$(date +%T) $S"      # too busy (load, no card, memory): the upload stays there, asked again every 2 minutes
  case "$S" in STARTED*) break;; *"too busy"*) [ $(( $(date +%s) - T0 )) -lt "${LOAD_WAIT:-3600}" ] && { sleep 120; continue; };; esac
  $A run "rm -rf $RD" < /dev/null; echo "INFRA ${S#INFRA }"; exit 2; done
while :; do D=$($A run "bash $RD/a40_remote.sh wait $RD" < /dev/null 2>/dev/null | tail -1); case "$D" in RUNNING*|"") echo "$(date +%T) $D"; [ -n "$D" ] || sleep 20;; *) break;; esac; done
echo "$D" | tee "$L/done.txt"
$A get "$RD" "$L" run stages shots.txt $([ -n "$ALLSHOTS" ] && echo shots) machine.txt runner.txt $([ "$MODE" = ckpt ] && echo run2) || echo "note: a part is missing"
[ -n "$KEEP" ] || $A run "rm -rf $RD" < /dev/null
cat "$L/shots.txt" 2>/dev/null || echo "SHOTS none"
[ -z "$NOJUDGE" ] || exit 0
$PY "$HERE/../pace_judge.py" "$L" --mode "$MODE" | tee "$L/judge.txt"; exit "${PIPESTATUS[0]}"
}
main "$@"
