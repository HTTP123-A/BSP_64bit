#!/bin/bash
# win_fly.sh ID RUN [MODE=win] [PLAY_S=3600] [SPEED=3]  - the flight of a40_fly.sh on ONE Windows test machine (hidden: D:/BSP_work/kit/tools/win4060/w4060_run.sh with the
#   machine lock; nothing on any screen). Same modes, same result folder $BIGMAP_WORK/flight/<ID>_<RUN>/ (BIGMAP_WORK default D:/BSP_work/formation) (run/, shots/, stages/, judge.txt, pace.svg), same exits.
#   env: OVER=<folder with overlay/ from mk.py compile --out, laid over the stage: a new script flies without a new stage>,
#        ON=win4060|win4060_2|main|lg|lenovo (default: fly_any.sh, the first free of win4060, main, lg), STAGE, EXTRA_D3D9 as in a40_fly.sh (the result page), SHOT_CLOCK=30 (all pictures of a Windows flight come home as PNG: few), CKPT, MKDIR_, NOJUDGE as in a40_fly.sh;
#        PKG=<Windows package with BSP64 AND its data in BSP64/user> (default C:/BSP/w/t3prep/out/package_test/skb_pkg_T3FIX2 = train 3 + data B20.11c, flown 24.12. on lg; when that
#        job has removed it: D:/BSP_work/train3/package/TRAIN3_data, the same on the slow D:). SetTimeCompression needs a newer one, e.g. C:/BSP/w/bigmap1/out/bigmap_fly/win_tc2 (W7, W8),
#        DIFF=0|1|2 (easy, normal, hard; not set: the level of the package's profile = 0),
#        PLAY_B=600 (ckpt: play after the load), FLY_ANY_WAIT=3600 (s to wait for a free machine, then exit 3), DRY=1 (build the test package, print it, no flight)
#   What flies: PKG + the stage's files that differ from the released data (stage_tar.py), a test package of hard links on the package's own drive (no room taken), removed after the flight.
#   The kit copies it (1.4 GB) to the machine: that takes the most time.
#   Runs the tools of the kit D:/BSP_work/kit (TRAIN.md rule 15, 24.12: flights run only from there; copies in other trees see 'HELD by KIT_ONLY'), BSP_TESTDLL_TREE= another tree for the test dll. BSP_TESTDLL=<file>: that dll as it is
#        (win_tc2: C:/BSP/w/bigmap1/out/testdll/bsp_test.dll, flown in W7, W8; this tree's src/x64/test does not link as a dll: autostart.cpp:129 uses gstop, 25.12.).
#   LEG: the tail names no checkpoint (it does not use the number), so that all starts of a chain have one package key and the 1.4 GB travel once.
#   LEG=1 (mode ckpt, called by win_ckpt4.sh; ON= is needed): ONE start in one process; FROM=<folder with user_folders/> = the player's folder it starts on, with resume=1 (not set: the
#        package's own, a fresh start); CKPT=n: the game is closed after the first checkpoint this start saves (n = 0: it plays PLAY_S or to the end). The player's folder comes home as profile/.
#        It travels as W4060_OVERLAY and the test package goes without one, so the 1.4 GB are staged once for all starts.
#   mode ckpt without LEG: two missions in one process (Mission ID,ID): the second start with resume=1 loads the checkpoint the first one saved (as flights/m6 of the save test does on Linux).
main() {
ID=${1:?mission id}; RUN=${2:?run name}; MODE=${3:-win}; PLAY=${4:-3600}; SPEED=${5:-3}
case "$ID$RUN" in *[!A-Za-z0-9_.-]*) echo "INFRA ID and RUN: letters, digits, _ . -"; exit 2;; esac; case "$DIFF" in ""|0|1|2) ;; *) echo "INFRA DIFF=0|1|2"; exit 2;; esac
[ -z "$LEG" ] || { [ "$MODE" = ckpt ] && [ -n "$ON" ]; } || { echo "INFRA LEG=1 needs mode ckpt and ON=<machine>"; exit 2; }; [ -z "$FROM" ] || [ -d "$FROM/user_folders" ] || { echo "INFRA no user_folders in $FROM (FROM=)"; exit 2; }
HERE=$(cd "$(dirname "$0")" && (pwd -W 2>/dev/null || pwd)); PY="python -B"; export BIGMAP_WORK=${BIGMAP_WORK:-D:/BSP_work/formation}; B=$BIGMAP_WORK; ST=${STAGE:-$B/mission/st_${ID#WW2}}; L=$B/flight/${ID}_$RUN; G=${G:-C:/BSP/g2d_wt}; K=${BSP_KIT:-D:/BSP_work/kit}
F_=C:/BSP/w/t3prep/out/package_test/skb_pkg_T3FIX2; [ -n "$PKG" ] || { [ -d "$F_/BSP64/user/scripts" ] && PKG=$F_ || PKG=D:/BSP_work/train3/package/TRAIN3_data; }; H=$K/tools/win4060; N=BIGMAP_${ID}_$RUN; T=$B/flight/tmp/pkg_${ID}_$RUN; case "$PKG" in [Cc]:*|/c/*) T=$(cd "$HERE/../../.." && (pwd -W 2>/dev/null || pwd))/out/bigmap_fly/pkg_${ID}_$RUN;; esac      # hard links need the same drive; they take no room on C:
[ "$(df -Pm /c | awk 'NR==2{print $4}')" -ge 17000 ] || { echo "INFRA C: has less than 17 GB free (floor 15)"; exit 2; }; N=$N
[ -d "$ST/overlay" ] || [ -d "${ST}_FLY/overlay" ] || { echo "INFRA no stage $ST (STAGE=)"; exit 2; }; [ -f "$PKG/BSP64/Battlestations Pacific x64.exe" ] || { echo "INFRA no package $PKG (PKG=)"; exit 2; }
[ ! -e "$L" ] || { rm -rf "${L:?}.old"; mv "$L" "$L.old"; }; mkdir -p "$L"
$PY "$HERE/tail.py" "$ID" "$MODE" --ckpt "$([ -n "$LEG" ] && echo 1 || echo "${CKPT:-1}")" ${LEG:+--mark} --speed "$SPEED" ${MKDIR_:+--kit "$MKDIR_"} --out "$L" || exit 2
. "$L/names.txt"
ready() { [ -f "$1/overlay/$LUA" ] && grep -aq "$KEYP" "$1/overlay/lockit/englishauthentic.lan" 2>/dev/null; }      # the mission's script and its texts are in the stage (DATA_ID.txt comes first, it says nothing)
[ -n "$STAGE" ] || ! ready "${ST}_FLY" || ST=${ST}_FLY
ready "$ST" || { echo "INFRA stage $ST is not finished: no $LUA or no $KEYP texts in overlay/lockit/englishauthentic.lan"; exit 2; }; echo "stage $ST"
if [ "$MODE" = none ]; then X=""; else X="--lua $LUA --tail $L/tail.lua"; fi
$PY "$HERE/stage_tar.py" "$ST" "$L/ov.tar" ${OVER:+--over "$OVER"} --scene "$SCENE" --party "$PARTY" ${DIFF:+--difficulty $DIFF --id $ID} $X | tee "$L/stage.txt"; [ "${PIPESTATUS[0]}" = 0 ] || exit 2
# a test package = the package with the stage's files over it, made of hard links; every file that changes is unlinked first, so the package itself stays as it was.
# (The kit's W4060_OVERLAY does not serve: "a file the package has stays the package's" - mission tree, texts and enums would be the old ones.)
mkdir -p "$(dirname "$T")"; mkdir "$T" 2>/dev/null || { echo "INFRA $T is there: $ID $RUN is flying already, or a stopped run left it (then delete it)"; exit 2; }; trap 'rm -rf "${T:?}"' EXIT      # two runs of one name deleted each other's package (W1, 24.12.)
K0=$(sha256sum < "$PKG/SHA256.txt")
$PY "$HERE/link_pkg.py" "$PKG" "$T" || { echo "INFRA test package"; rm -rf "${T:?}"; exit 2; }
tar --force-local --unlink-first -xf "$L/ov.tar" -C "$T/BSP64/user" || { echo "INFRA overlay"; rm -rf "${T:?}"; exit 2; }
{ cat "$PKG/SHA256.txt"; echo "bigmap $ID $MODE $(sha256sum < "$L/ov.tar" | cut -c1-16)"; } > "$T/sha.new"; rm -f "$T/SHA256.txt"; mv "$T/sha.new" "$T/SHA256.txt"; rm -f "$L/ov.tar"          # the machine keeps packages by the hash of this file
if [ -n "$LEG" ]; then      # the player's folder: out of the test package, into an overlay of its own (a file with the time in it: the machine never takes an older staged copy, which a game may have written to)
  PO=$L/profile_in; mkdir -p "$PO" && cp -r "${FROM:-$PKG/BSP64/user}/user_folders" "$PO/" && { [ ! -f "${FROM:-$PKG/BSP64/user}/xlive_profiles.ini" ] || cp "${FROM:-$PKG/BSP64/user}/xlive_profiles.ini" "$PO/"; } && [ -n "$(find "$PO/user_folders" -type f)" ] || { echo "INFRA no player's folder"; exit 2; }
  echo "$ID $RUN $(date '+%F %T') $$" > "$PO/user_folders/leg.txt"; rm -rf "${T:?}/BSP64/user/user_folders" "${T:?}/BSP64/user/xlive_profiles.ini"; export W4060_OVERLAY=$PO; fi
[ "$K0" = "$(sha256sum < "$PKG/SHA256.txt")" ] && ! grep -qs "^OKT = " "$PKG/BSP64/user/$LUA" || { echo "INFRA the package itself was changed: $PKG"; exit 2; }
{ for v in ID MODE PKG ST PLAY SPEED ON DIFF LEG CKPT FROM; do echo "$v=${!v}"; done; } > "$L/flight.conf"
[ -z "$DRY" ] || { echo "DRY: package $T, $(find "$T" -type f | wc -l) files$([ -n "$LEG" ] && echo ", player's folder in it: $(ls -d "$T/BSP64/user/user_folders" 2>/dev/null || echo no), in the overlay $W4060_OVERLAY: $(find "$W4060_OVERLAY" -type f | wc -l) files")"; exit 0; }
W=$(( PLAY / SPEED + 120 )); IN="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:20;key:13;w:3;key:13"
if [ -n "$LEG" ]; then MIS=$ID; TI=""; [ -z "$FROM" ] || { TI="resume=1"; IN=${IN%;w:20;key:13;w:3;key:13}; }      # after a load no film runs: no Enter into the running mission
  W=$(( PLAY * 2 / SPEED + 120 )); if [ "${CKPT:-1}" = 0 ]; then STEPS="$IN;until:MISSION RESULT:$W;w:15;end"; else STEPS="$IN;until:TIMECOMP x7:$W;w:3;end"; fi; LIM=$((W + 600))
elif [ "$MODE" = ckpt ]; then W2=$(( ${PLAY_B:-600} / SPEED + 60 )); MIS="$ID,$ID"; TI="resume=1"; STEPS="$IN;w:$((W + W2));end"; LIM=$((W + W2 + 600)); else MIS=$ID; TI=""; STEPS="$IN;until:MISSION RESULT:$W;w:15;end"; LIM=$((W + 600)); fi
export BSP_TESTDLL_TREE=${BSP_TESTDLL_TREE:-$(cd "$HERE/../../.." && pwd)}      # the kit is a part tree (no src/x64/runtime) and cannot build bsp_test.dll itself (W1, 24.12.)
R="$H/fly_any.sh"; trap 'rm -rf "${T:?}"' EXIT; O=$K/out/w4060/$N; rm -rf "${O:?}"
( cd "$K" && export G=$K && W4060_SPEED=$SPEED FLY_ANY_WAIT=${FLY_ANY_WAIT:-3600} W4060_LOCK_WAIT=${FLY_ANY_WAIT:-3600} \
  W4060_HR_ARGS="-Shots 999999999 -ShotClock ${SHOT_CLOCK:-30}${TI:+ -TestIni '$TI'}${EXTRA_D3D9:+ -D3d9Extra '$EXTRA_D3D9'}" bash "$R" ${ON:+--on $ON} "$N" "$T" "$MIS" "$PLAY" "$STEPS" $LIM ) > "$L/runner.txt" 2>&1; rc=$?
V=$(tail -n1 "$L/runner.txt" | cut -c1-250); echo "runner rc=$rc: $V" | tee "$L/done.txt"
[ $rc != 3 ] || { echo "INFRA no machine free"; exit 3; }
mkdir -p "$L/run" "$L/shots/run"; for f in engine.log guest64.log hidden_run.txt VERDICT.txt; do [ -f "$O/$f" ] && mv "$O/$f" "$L/run/"; done; mv "$O"/shots/* "$L/shots/run/" 2>/dev/null; rm -rf "${O:?}"
[ -f "$L/run/engine.log" ] || { echo "INFRA no engine.log"; exit 2; }
if [ -n "$LEG" ]; then      # the player's folder of this start, from the run's own copy of the game on the machine
  profile_home "$ON" "$N" "$L/profile" && grep -q "^$ID $RUN " "$L/profile/user_folders/leg.txt" || { echo "INFRA the player's folder did not come home from $ON"; exit 2; }
elif [ "$MODE" = ckpt ]; then $PY "$HERE/split_runs.py" "$L" "$LOGID"; fi
$PY "$HERE/shots.py" "$L" | tee "$L/shots.txt"
[ -z "$NOJUDGE" ] || exit 0
$PY "$HERE/../pace_judge.py" "$L" --mode "$MODE" | tee "$L/judge.txt"; exit "${PIPESTATUS[0]}"
}
profile_home() {   # MACHINE RUN_NAME DIR: user_folders/ and the list of profiles from the run's own copy of the game on the machine (the kit's machine.sh: its ssh, limits, local mode)
  ( unset HERE; G=$K; . "$H/machine.sh" && mload "$1" || exit 1; X="prof_$2.tar"; U="$M_ROOT\\runs\\$2\\BSP64\\user"
    Wr "\$f = @('user_folders'); if (Test-Path '$U\\xlive_profiles.ini') { \$f += 'xlive_profiles.ini' }; tar.exe -cf '$M_ROOT\\$X' -C '$U' \$f; 'tar ' + \$LASTEXITCODE" | grep -q 'tar 0' && GET "$M_RF/$X" "$3.tar"; r=$?
    Wr "Remove-Item -Force '$M_ROOT\\$X' -EA 0" > /dev/null; [ $r = 0 ] && mkdir -p "$3" && tar --force-local -xf "$3.tar" -C "$3" && rm -f "$3.tar" && [ -d "$3/user_folders" ] )
}
main "$@"
