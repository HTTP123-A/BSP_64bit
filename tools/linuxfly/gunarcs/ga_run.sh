#!/bin/bash
# ga_run.sh NAME PKG LAYER|- TABLES [CAM [PLAY]] - ONE hidden flight on the A40: do guns fire through their own ship? (ga_scene.py, ga_tail.lua, ga_judge.py)
# PKG = package folder with bsp.sh (lines "event=shot": gun_fire.h traceShot, attack_trace=1); LAYER = zz_zz_gun_arcs.lua, goes into the run's own save folder;
# TABLES = gun_arcs.py tables JSON (models of the guns); CAM = pictures: Perry
set -u; J=$(cd "$(dirname "$0")" && pwd); B=$(dirname "$J"); N=${1:?}; PK=${2:?}; LAY=${3:?}; TAB=${4:?}; CAM=${5:-}; PLAY=${6:-330}; O=$B/runs/$N; G=${GA_GAME:-/dev/shm/t2home/bsp_ci/gamedata_t5b}
[ -x $PK/bsp.sh ] || { echo "no package $PK"; exit 2; }
exec 9> $B/one.lock; flock -n 9 || { echo "a game of this job runs already"; exit 2; }
rm -rf "$O"; mkdir -p $O/shots $O/run/boot $O/save; P5=$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5; : > $O/save/antialias_by_player
F=$(find $G/scripts/missions -iname bsm_03_running_the_palawan_passage.lua | head -1); R=$O/save/${F#$G/}; mkdir -p $(dirname $R)
{ cat $F; echo; [ -n "$CAM" ] && echo "GA_CAM = \"$CAM\"; GA_CAMPOS = { [\"x\"] = -24, [\"y\"] = 20, [\"z\"] = 4 }; GA_CAMTO = { [\"x\"] = 0, [\"y\"] = 11, [\"z\"] = -17 }"; cat $J/ga_tail.lua; } > $R
F=$(find $G/universe/scenes -iname bsm_03_running_the_palawan_passage.scn | head -1); R=$O/save/${F#$G/}; mkdir -p $(dirname $R); python3 -B $J/ga_scene.py "$F" "$R" || exit 1
[ -n "${GA_EXTRA:-}" ] && { cp -r $GA_EXTRA/. $O/save/ || exit 1; }      # files of other layers, as they lie in the game (the Perry's arm)
if [ "$LAY" != - ]; then F=$(find $G/scripts/datatables -maxdepth 1 -iname autoload | head -1); R=$O/save/${F#$G/}; mkdir -p $R; cp $LAY $R/zz_zz_gun_arcs.lua || exit 1; fi
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 8\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > $P5/options.txt
bus=$(nvidia-smi --query-gpu=memory.used,utilization.gpu,uuid --format=csv,noheader,nounits | awk -F', ' '{print $1+100*$2, $3}' | sort -n | head -1 | cut -d' ' -f2 | sed 's/GPU-//; s/-//g'); unset DISPLAY WAYLAND_DISPLAY; T0=$(date +%s)
env BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json DXVK_FILTER_DEVICE_UUID=$bus G64_TEST="mission=BSM03;play=$PLAY;end=1;attack_trace=1" \
 G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save BSP_D3D9_EXTRA="shot_clock=5\nshot_dir=$O/shots" G64_LIMIT=$((PLAY * 3)) G64_ARGS="skipLogos skipTitle" \
 nice -n 19 timeout -k 20 $((PLAY * 4)) xvfb-run -a -n 200 -s "-screen 0 1280x720x24" $PK/bsp.sh > $O/out.txt 2>&1
echo "RUN $N rc $? after $(($(date +%s) - T0)) s | $PK | layer $LAY" | tee $O/VERDICT.txt; rm -rf $O/state
exec 9>&-                                             # the game is over: the next one may start while this one is judged
grep -a "GA windows\|GA ERROR" $O/run/guest64.log | cut -c1-200 >> $O/VERDICT.txt
timeout 900 nice -n 19 python3 -B $J/ga_judge.py $O/run/guest64.log --data $G --tables $TAB --json $O/judge.json >> $O/VERDICT.txt 2>&1; echo "judge exit $?" >> $O/VERDICT.txt; cat $O/VERDICT.txt; touch $O/done
