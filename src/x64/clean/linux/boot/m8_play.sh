#!/bin/bash
# m8_play.sh NAME MISSION MINUTES [RES] [PKG] - M8 by agent (owner 22.12: "we test and play it ourselves"): a long HIDDEN play of one mission on big
# through the installed package's bsp.sh only (default ~/bsp_release/current), at RES (1920x1080 default, 2560x1440): private Xvfb of that size, the RTX
# 3080 off screen, SDL audio dummy. Real input all the way (input_script_linux.cpp, G64_INPUT): the mission is started by the test driver, then every 30 s
# a block of throttle, rudder, mouse turns, fire, unit switch and map; a meter line each second. A shot every 60 s of mission clock (ring.cpp shot_clock).
# Summary line: "M8 <NAME> PASS|FAIL mission M, N s game time, frame mean/worst, renderer ms, units seen, shells, events, faults, shots".
[ -f "$(dirname "$0")/play_guard.sh" ] && { . "$(dirname "$0")/play_guard.sh" || exit 75; }   # 23.12: no hidden run while the owner plays on big (play_guard.sh; a host without the guard: go)
N=${1:?name}; M=${2:?mission}; MIN=${3:-10}; RES=${4:-1920x1080}; PKG=${5:-$HOME/bsp_release/current}; W=${RES%x*}; H=${RES#*x}
O=$HOME/bsp_ci/agents/${LB_NAME:-l201}/m8/$N; rm -rf $O; P5=$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5 $O/shots
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' ${M8_OPT_RES:-$W $H} > $P5/options.txt   # M8_OPT_RES="1234 777": plant (a size no list has -> the check must FAIL)
S=$O/play.txt; { echo "# m8_play.sh $N $M $MIN min"; echo "unit 180"; echo "hints on"; echo "meter"
  for ((k = 0; k < MIN * 2; k++)); do
    echo "mark block $k"; echo "down W"; echo "w 4"; echo "up W"; echo "down A"; echo "w 2"; echo "up A"; echo "click left"; echo "w 1"; echo "click left"
    echo "move 300 0 20"; echo "w 1"; echo "move -300 -60 20"; echo "down D"; echo "w 2"; echo "up D"; echo "key Space"; echo "w 2"
    [ $((k % 4)) = 3 ] && { echo "key Tab"; echo "w 2"; }; [ $((k % 6)) = 5 ] && { echo "key M"; echo "w 2"; echo "key M"; }
    echo "down S"; echo "w 1"; echo "up S"; echo "meter"; echo "w 6"; done; } > $S
PLAY=$((MIN * 60)); t0=$(date +%s)
env BSP_GAME_DIR=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b207} BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json \
    G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=${M8_SOUND:-2} XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save BSP_D3D9_EXTRA="shot_clock=60\nshot_dir=$O/shots${M8_D3D9_EXTRA:+\n$M8_D3D9_EXTRA}" \
    G64_ARGS="skipLogos skipTitle" G64_TEST="mission=$M;play=$PLAY;end=1" G64_INPUT=$S G64_LIMIT=$((PLAY + 600)) \
    nice -n 10 timeout $((PLAY + 900)) xvfb-run -a -n 200 -s "-screen 0 ${W}x${H}x24" $PKG/bsp.sh > $O/out.txt 2>&1; rc=$?
L="$O/out.txt $O/run/guest64.log"
RES_LINE=$(grep -h 'MISSION RESULT' $L 2>/dev/null | head -1 | sed 's/.*MISSION RESULT //' | cut -c1-200)
REND=$(grep -rhoE '[0-9.]+ ms a frame, slowest [0-9.]+, [0-9.]+ ms of it in the renderer.*mission clock [0-9.]+' $L $O/run 2>/dev/null | awk '$NF > 0 {f += $1; r += $7; if ($6+0 > w) w = $6+0; n++} END {if (n) printf "frame %.2f ms, slowest %.0f ms, renderer %.2f ms", f/n, w, r/n}')
KINDS=$(grep -h 'INPUT meter' $L 2>/dev/null | grep -o 'unit [0-9A-Fa-fx]*' | sort | uniq -c | sort -rn | head -4 | awk '{printf "%s:%s ", $3, $1}')
SH=$(grep -h 'INPUT meter' $L 2>/dev/null | grep -o 'shells [0-9]*' | awk '{if ($2 > m) m = $2} END {print m + 0}')
EV=$(grep -h 'INPUT meter' $L 2>/dev/null | tail -1 | grep -oE 'pushed [0-9]+ dropped [0-9]+')
FAULT=$(grep -h -m1 -E 'guest fault|STOP:|found problems' $L 2>/dev/null | cut -c1-160); MISS=$(grep -h -c 'SHADER CACHE MISS' $O/run/bsp_r4lib.log 2>/dev/null)
NS=$(ls $O/shots/*.png 2>/dev/null | wc -l)
# the picture must be the size asked for (22.12: Linux listed modes up to 1920x1080 only, 2560x1440 fell back to 640x480)
DEV=$(grep -h 'd3d9: device [0-9]*x[0-9]*' $L 2>/dev/null | tail -1 | grep -oE '[0-9]+x[0-9]+' | head -1)
V=PASS; [ -z "$RES_LINE" ] && V=FAIL; [ -n "$FAULT" ] && V=FAIL; [ "$DEV" != "$RES" ] && { V=FAIL; FAULT="${FAULT:+$FAULT; }picture ${DEV:-?} not $RES"; }
echo "M8 $N $V mission $M at ${W}x${H} (device ${DEV:-?}): ${RES_LINE:-no MISSION RESULT}; ${REND:-no frame lines}; units ${KINDS:-none}; most shells $SH; ${EV:-no input meter}; shader cache misses ${MISS:-?}; shots $NS; ${FAULT:+FAULT $FAULT; }$(( $(date +%s) - t0 )) s real, exit $rc"
