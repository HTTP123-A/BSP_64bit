#!/bin/bash
# fly_look.sh <machine win4060|pctest> <package_dir> <variant|pair> [tag]  - lookrender test flights: the 3 new missions (WW2SAVO WW2RPLT PW02), HIDDEN, NEWMIS
#   auto-play (tools/win4060/flights/NEWMIS.sh: same tails, clock x4, shot_clock=20 = the phase of the stock shots D:/BSP_work/b208/newmis_shots),
#   1920x1080, render keys of the variant, GPU time per group on (gpuprof). Result: D:/BSP_work/lookrender/runs/<machine>/<tag>/
#     <MISSION>_clock<c>.png  (the shot nearest each target clock of look_lib.MISSIONS; shots.tsv says which shot and how far)
#     <MISSION>_gpu.csv       (gpuprof: frame,pass,gpu_ms,draws,frame_ms,present_ms; game clock LOOK_GPU_FROM .. look_lib maxclock + 20 s)
#     logs/<MISSION>/         (runner verdict, hidden_run.txt, guest / engine / renderer logs), run.txt (package, keys, OPT, verdict lines)
#   variant: off | low | high | sea | smoke | terrain   (keys ocean_v5_look / look_smoke / look_terrain: 0 Off 1 Low 2 High; sea/smoke/terrain = that one 2, the others 0)
#            pair = the before / after of one scene: flies off and high (tags <tag>_off, <tag>_high; LOOK_PAIR="off low high" for three), then the sheet
#            D:/BSP_work/lookrender/sheet_<machine>_<tag>.png (make_sheet.py --scene). Needs LOOK_SCENE=day|night; e.g.
#              LOOK_SCENE=night bash tools/lookrender/fly_look.sh pctest '~/bsp_release_test/L20.12' pair night
#   tag: output folder name (default = variant; e.g. "stock" for the stock build flown with variant off).
#   win4060: package_dir = a Windows package folder with BSP64 (python -B tools/build/player.py --experiment -> out/package/<name>; stock: C:/BSP/g2d_wt/out/package/B20.10).
#            Flown ONLY on win4060 (w4060_run.sh with W4060_MACHINE=win4060; never fly_any.sh, so never the main PC), STRICTLY hidden (ssh session 0).
#            Through the flight kit (D:/BSP_work/kit, TRAIN.md rule 15): w4060_run.sh takes the machine lock per game run, waiting up to LOOK_LOCK_WAIT s (default 7000).
#   pctest:  package_dir = a LINUX package folder ON pctest, home-relative, ~/ or absolute ('~/bsp_release_test/L20.11b'; the train's package: ~/bsp_kit/builds/current).
#            Flown through its bsp.sh only, hidden (Xvfb display 200 and up, off screen, SDL audio dummy), nice 10, one game at a time. Tools: ~/bsp_kit/kit/current/lookrender,
#            runs: ~/bsp_kit/logs/runs/lookrender_<tag>. Game data: LOOK_GAME (default bsp_ci/game_data_b2010; packages from B20.11 on: bsp_ci/game_data_b2011u).
#            LOOK_DRY=1: tools, package self-test, game data and mission scripts, no game started.
# How the keys reach the renderer: win4060 = [d3d9] options= in the run's d3d9.ini (hidden_run.ps1 -D3d9Extra) = the package's own shipped OPT (read out of its exe,
#   ring.cpp start_lib) + the variant keys appended (parseV: a later key wins; unknown keys are ignored). LOOK_KEYS_MODE=ini instead writes the keys as the player's
#   [render] keys into BSP64\bin\boot\bsp_user.ini of a per-variant package copy (the menu's path; costs one package upload per variant).
#   pctest = BSP_RENDER_OPTIONS (bsp.sh appends it to its OPT).
#   big      is refused: the owner's play machine (24.12), only the ssh way to pctest.
# Env: LOOK_DATA (data layer with overlay/, default D:/BSP_work/b2010/data_B2010), LOOK_MISSIONS, LOOK_SPEED (4), LOOK_GPU_FROM (30), LOOK_LOCK_WAIT (7000),
#      LOOK_FPS (xlive [limiter] fps, default 0 = no cap: with the 60 cap the GPU waits inside the frame and gpuprof charges the wait to the groups),
#      LOOK_KEEP=1 (do not wipe runs/<machine>/<tag>: re-fly only LOOK_MISSIONS, e.g. one that failed),
#      LOOK_RUNS (D:/BSP_work/lookrender/runs), LOOK_WORK (D:/BSP_work/lookrender/work: test packages + raw flight results), LOOK_FIXED=1 (test.ini fixed=1: fixed frame step).
# Exit: 0 every mission gave its target shots + gpu csv, 1 something missing / a runner FAIL, 2 infra / refused, 3 machine busy after LOOK_LOCK_WAIT.
set -o pipefail
main() {   # one function, called on the last line: a file saved while a flight runs cannot break it
HERE=$(cd "$(dirname "$0")" && pwd); export TEMP=D:/BSP_work/tmp TMP=D:/BSP_work/tmp TMPDIR=/d/BSP_work/tmp; mkdir -p /d/BSP_work/tmp   # TMPDIR POSIX: GNU tar in w4060_run.sh reads "D:/x.tar" as host D
MACH=${1:?machine win4060|pctest}; PK=${2:?package dir}; VAR=${3:?variant off|low|high|sea|smoke|terrain|pair}; TAG=${4:-$VAR}
PCT="python -B $(cd "$HERE" && (pwd -W 2>/dev/null || pwd))/../linuxfly/pctest.py"
[ "$MACH" = win4060 ] || $PCT machine "$MACH" || { echo "machines: win4060 or pctest"; exit 2; }
case "$TAG" in *[!A-Za-z0-9_.-]*) echo "REFUSED: tag '$TAG': letters, digits, _ . - only"; exit 2;; esac
if [ "$VAR" = pair ]; then pair; exit $?; fi
KEYS=$(python -B "$HERE/look_lib.py" keys "$VAR") || { echo "REFUSED: variant '$VAR' (off low high sea smoke terrain)"; exit 2; }
export LOOK_SCENE=${LOOK_SCENE:-}; [ -n "$LOOK_SCENE" ] && LOOK_MISSIONS=$(python -B "$HERE/look_lib.py" scene)   # day / night: the fixed scene (look_scene.lua) in PW02 / WW2SAVO
MS=${LOOK_MISSIONS:-WW2SAVO WW2RPLT PW02}; SPEED=${LOOK_SPEED:-4}; GF=${LOOK_GPU_FROM:-30}; RUNS=${LOOK_RUNS:-D:/BSP_work/lookrender/runs}; WORK=${LOOK_WORK:-D:/BSP_work/lookrender/work}
DATA=${LOOK_DATA:-D:/BSP_work/b2010/data_B2010}; FPS=${LOOK_FPS:-0}; GT=${LOOK_GT:-D:/BSP_work/kit/tools/win4060}; TAIL=$GT/flights/newmis_tail.lua
DEST=$RUNS/$MACH/$TAG; [ "${LOOK_KEEP:-0}" = 1 ] || rm -rf "${DEST:?}"; mkdir -p "$DEST" "$WORK"; RT=$DEST/run.txt   # LOOK_KEEP=1 + LOOK_MISSIONS: fly only some missions again, keep the others' results
[ "${LOOK_KEEP:-0}" = 1 ] && for m in ${LOOK_MISSIONS:-WW2SAVO WW2RPLT PW02}; do rm -f "$DEST/${m}_"*; [ -f "$DEST/shots.tsv" ] && { grep -v "^$m	" "$DEST/shots.tsv" > "$DEST/shots.tmp"; mv "$DEST/shots.tmp" "$DEST/shots.tsv"; }; done
say() { echo "$(date +%T) $*" | tee -a "$RT"; }
say "fly_look $MACH package $PK variant $VAR tag $TAG keys $KEYS missions '$MS' speed $SPEED fps cap $FPS"
if [ "$MACH" = pctest ]; then pctest; exit $?; fi
# ---- win4060
[ -f "$PK/BSP64/Battlestations Pacific x64.exe" ] || { say "INFRA: no BSP64 exe in $PK"; exit 2; }
[ -d "$DATA/overlay/scripts/missions/newmis" ] || { say "INFRA: $DATA/overlay has no scripts/missions/newmis"; exit 2; }
PKH=$( (cat "$PK/SHA256.txt" 2>/dev/null || sha256sum "$PK/BSP64/Battlestations Pacific x64.exe") | sha256sum | cut -c1-8)
T=$WORK/pkg/$(basename "$PK")_${PKH}_$(basename "$DATA")_fps$FPS$LOOK_SCENE
if [ ! -f "$T/.look_ready" ]; then   # the test package: the build + the data layer as BSP64\user overlay + the NEWMIS tails (as NEWMIS.sh), made once per build and data
  say "test package $T (copy of $PK + $DATA/overlay + NEWMIS tails)"; rm -rf "${T:?}"; mkdir -p "$T"
  cp -r "$PK/BSP64" "$T/" && { cp "$PK/SHA256.txt" "$T/" 2>/dev/null || :; } && cp -r "$DATA/overlay/." "$T/BSP64/user/" || { say "INFRA: package copy failed"; exit 2; }
  X=$T/BSP64/user/xlive_stub.ini; [ -f "$X" ] || cp C:/BSP/BSP_Source/out/game/xlive_stub.ini "$X" 2>/dev/null; sed -i "s/^fps=.*/fps=$FPS/" "$X"   # [limiter] fps (FRAME_COST.sh does the same)
  grep -q "^fps=$FPS" "$X" || { say "INFRA: could not set [limiter] fps=$FPS in $X"; exit 2; }
  for m in WW2SAVO WW2RPLT PW02; do S="$T/BSP64/user/scripts/missions/newmis/$(python -B "$HERE/look_lib.py" file $m).lua"; [ -f "$S" ] || { say "INFRA: no $S"; exit 2; }
    python -B "$HERE/look_lib.py" tail $m "$TAIL" >> "$S" || exit 2; done
  echo "lookrender newmis $(cd "$T/BSP64/user" && find . -type f -print0 | sort -z | xargs -0 sha256sum | sha256sum | cut -c1-16) data $(basename "$DATA") fps $FPS scene ${LOOK_SCENE:-none}" >> "$T/SHA256.txt"   # the machine caches packages by this file's hash
  : > "$T/.look_ready"
fi
OPT=$(python -B "$HERE/look_lib.py" opt "$T/BSP64/Battlestations Pacific x64.exe")
P=$T
if [ "${LOOK_KEYS_MODE:-opt}" = ini ]; then   # the player's path: [render] in bin\boot\bsp_user.ini, a package copy per variant
  P=${T}_ini_$VAR; if [ ! -f "$P/.look_ready" ]; then rm -rf "${P:?}"; cp -r "$T" "$P" || exit 2; mkdir -p "$P/BSP64/bin/boot"
    printf '[render]\r\n%s\r\n' "$(echo "$KEYS" | sed 's/,/\r\n/g')" > "$P/BSP64/bin/boot/bsp_user.ini"; echo "render keys $KEYS" >> "$P/SHA256.txt"; fi
  D3=""; say "keys by bin/boot/bsp_user.ini [render] (package $P)"
else
  [ -n "$OPT" ] || { say "INFRA: no shipped OPT string (lean=2,white_guard=0,...) found in the exe: use LOOK_KEYS_MODE=ini"; exit 2; }
  D3="options=$OPT,$KEYS;"; say "keys by d3d9.ini options= (shipped OPT of this exe + variant keys): $OPT,$KEYS"
fi
ROOT=$(sed -n "s/^M_ROOT='\([^']*\)'.*/\1/p" "$GT/machines/win4060.env"); [ -n "$ROOT" ] || { say "INFRA: no M_ROOT in $GT/machines/win4060.env"; exit 2; }
export G=$WORK/g; mkdir -p "$G/out/w4060"   # w4060_run.sh writes its results to $G/out/w4060/NAME (on D:, C: is nearly full); the ssh file and the lock queue stay C:/BSP/g2d_wt/out
# TRAIN.md rule 15 (24.12): no machine lock here. w4060_run.sh stages the package before its lock and holds it for the game run only (it waits LOOK_LOCK_WAIT s)
RC=0
for m in $MS; do
  N=LK_${TAG}_$m; W=$(python -B "$HERE/look_lib.py" wait $m $SPEED); MC=$(python -B "$HERE/look_lib.py" maxclock $m); rm -rf "${G:?}/out/w4060/$N"
  STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180;w:20;key:13;w:3;key:13;w:$W;end"
  HR="-Res 1920x1080 -Shots 999999999 -ShotClock 20 -D3d9Extra '${D3}gpu_file=$ROOT\\runs\\$N\\BSP64\\logs\\gpu.csv;gpu_clock=$GF;gpu_until=$((MC + 20))'"
  [ "${LOOK_FIXED:-0}" = 1 ] && HR="$HR -TestIni 'fixed=1'"
  say "flight $N: $m, stay $W s real after MISSION start (game clock to ~$((MC + 60)) s at x$SPEED)"
  W4060_MACHINE=win4060 W4060_SPEED=$SPEED W4060_LOCK_WAIT=${LOOK_LOCK_WAIT:-7000} BSP_TESTDLL=${BSP_TESTDLL:-C:/BSP/g2d_wt/out/testdll/bsp_test.dll} W4060_HR_ARGS="$HR" \
    bash "$GT/w4060_run.sh" $N "$P" $m 3000 "$STEPS" $((W + 600)) > "$WORK/r_$N.txt" 2>&1; r=$?
  V=$(tail -n1 "$WORK/r_$N.txt" | cut -c1-300); say "  runner rc $r: $V"; [ $r = 3 ] && { say "BUSY"; exit 3; }
  O=$G/out/w4060/$N; E=$O/engine.log; [ -f "$E" ] || E=$O/guest64.log
  say "  NEWMIS: start $(grep -ac "NEWMIS $m start" "$E" 2>/dev/null) | last NMA: $(grep -a 'NMA t ' "$E" 2>/dev/null | tail -1 | sed 's/.*NMA /NMA /' | cut -c1-100) | $(grep -a "NEWMIS $m won\|NEWMIS $m lost" "$E" 2>/dev/null | head -1 | cut -c1-80)"
  cp "$WORK/r_$N.txt" "$O/" 2>/dev/null
  python -B "$HERE/look_lib.py" collect "$O" $m "$DEST" | sed 's/^/  /' | tee -a "$RT"; c=$?
  python -B "$HERE/look_lib.py" judge "$VAR" $m "$O" | tee -a "$RT" || RC=1
  case "$V" in *FAIL*) RC=1;; esac; [ $c = 0 ] || RC=1
done
say "DONE $MACH $TAG rc $RC -> $DEST"; exit $RC
}
# ---- the variants of one scene one after the other, then the sheet
pair() {
  case "${LOOK_SCENE:-}" in day|night) ;; *) echo "REFUSED: pair needs LOOK_SCENE=day or night"; return 2;; esac
  local T RC=0 r c=""; [ "$TAG" = pair ] && T=$LOOK_SCENE || T=$TAG
  for v in ${LOOK_PAIR:-off high}; do bash "$HERE/fly_look.sh" "$MACH" "$PK" $v "${T}_$v"; r=$?; [ $r -ge 2 ] && return $r; [ $r = 0 ] || RC=1; c=$c,${T}_$v; done
  [ -n "${LOOK_DRY:-}" ] || python -B "$HERE/make_sheet.py" "$MACH" --scene "$LOOK_SCENE" --cols "${c#,}" --runs "${LOOK_RUNS:-D:/BSP_work/lookrender/runs}" --out "${LOOK_SHEET:-D:/BSP_work/lookrender/sheet_${MACH}_$T.png}" || RC=1
  return $RC
}
# ---- pctest (Linux, RTX 2080 Ti): a Linux package's bsp.sh, hidden; tools in the machine's kit, runs under its logs root; nothing on big (tools/linuxfly/pctest.py)
pctest() {
  local RB=bsp_kit/logs/runs/lookrender_$TAG GB=${LOOK_GAME:-bsp_ci/game_data_b2010} K RC=0 L S="LOOK_SCENE='$LOOK_SCENE'"
  K=$($PCT kit lookrender "$HERE/look_lib.py" "$HERE/lx_look.sh" "$HERE/look_scene.lua" "$TAIL") || { say "INFRA: the tools did not get to pctest"; return 2; }
  say "pctest: package $PK, game $GB, runs ~/$RB, tools $K"
  $PCT run "$S LOOK_DRY='${LOOK_DRY:-}' bash $K/lx_look.sh '$PK' '$GB' ~/$RB '$KEYS' '$SPEED' '$GF' '$MS' '$FPS'" < /dev/null 2>&1 | tee -a "$RT"; local BR=${PIPESTATUS[0]}
  [ "$BR" = 0 ] || { say "lx_look.sh rc $BR: no flight results (see above)"; [ "$BR" = 3 ] && return 3; return 2; }
  [ -n "${LOOK_DRY:-}" ] && { say "DRY ok pctest $TAG"; return 0; }
  for m in $MS; do
    L=$WORK/pctest/${TAG}_$m; rm -rf "${L:?}"; mkdir -p "$L"
    $PCT get "$RB/$m" "$L" $($PCT run "$S python3 -B $K/look_lib.py pick ~/$RB/$m/shots $m" < /dev/null | sed 's,[^ ]*,shots/&,g') gpu.csv run.log run || say "  $m: files missing (above)"
    python -B "$HERE/look_lib.py" collect "$L" $m "$DEST" | sed 's/^/  /' | tee -a "$RT" || RC=1
    python -B "$HERE/look_lib.py" judge "$VAR" $m "$DEST/logs/$m" | tee -a "$RT" || RC=1
  done
  say "DONE pctest $TAG rc $RC -> $DEST"; return $RC
}
main "$@"
