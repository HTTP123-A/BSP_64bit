#!/bin/bash
# mar_run.sh NAME PKG BASE [LANG] - one hidden MARX flight, run ON the A40: usn_1_marshall as the owner played it (SaltLakeCity = class 969, weapon 6).
# BASE = the one folder of the job (RAM), this folder copied to BASE/marx, PKG = a package folder in BASE. Judges: mar_judge.py (whose the missiles are),
# rules_judge.py (one SAM per aircraft, reach, missiles left; --plants).
set -u; N=${1:?}; B=${3:?}; PK=$B/${2:?}; O=$B/runs/$N; J=$B/marx; G=${MAR_GAME:-/dev/shm/t2home/bsp_ci/gamedata_t5b}; GD=$G; L=${4:-englishauthentic}
rm -rf $O; mkdir -p $O/shots $O/run/boot $O/save; P5=$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5; : > $O/save/antialias_by_player
F=$(find $G/scripts/missions -iname usn_1_marshall.lua | head -1); R=$O/save/${F#$G/}; mkdir -p $(dirname $R); { cat $F; echo; cat $J/mar_tail.lua; } > $R
F=$(find $G/universe/scenes -iname usn_1_marshall.scn | head -1); R=$O/save/${F#$G/}; mkdir -p $(dirname $R); python3 -B - "$F" "$R" <<'P' || exit 1
import re, sys
t = open(sys.argv[1], encoding='latin-1', newline='').read(); m = re.search(r'entity "SaltLakeCity" \(\w+\) \{.*?\n\}', t, re.S)
b, n = re.subn(r'Type = E\s+ShipClasses : Pensacola\s*;', 'Type = E ShipClasses : BurkeUltra  ;', m[0]); assert n == 1
open(sys.argv[2], 'w', encoding='latin-1', newline='').write(t[:m.start()] + b + t[m.end():])   # the owner chose class 969 in the unit choice of the mission
P
[ -d $J/lockit ] && [ "$L" != englishauthentic ] && cp -r $J/lockit $O/save/
printf 'Language %s\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 8\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' $L > $P5/options.txt
bus=$(nvidia-smi --query-gpu=memory.used,utilization.gpu,uuid --format=csv,noheader,nounits | awk -F', ' '{print $1+100*$2, $3}' | sort -n | head -1 | cut -d' ' -f2 | sed 's/GPU-//; s/-//g'); unset DISPLAY WAYLAND_DISPLAY; T0=$(date +%s)
env BSP_GAME_DIR=$GD BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json DXVK_FILTER_DEVICE_UUID=$bus G64_INPUT=$J/mar_input.txt G64_TEST="mission=${MIS:-USN01};play=380;end=1" \
 G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save BSP_D3D9_EXTRA="shot_clock=5\nshot_dir=$O/shots" G64_LIMIT=800 G64_ARGS="skipLogos" \
 nice -n 19 timeout -k 20 900 xvfb-run -a -n 200 -s "-screen 0 1280x720x24" $PK/bsp.sh > $O/out.txt 2>&1
echo "RUN $N rc $? after $(($(date +%s) - T0)) s $2 $(head -1 $PK/BUILD.txt | cut -c1-14) lang $L" > $O/VERDICT.txt; rm -rf $O/state; python3 -B $J/mar_judge.py $O/run/guest64.log >> $O/VERDICT.txt 2>&1; python3 -B $J/rules_judge.py $O/run/guest64.log >> $O/VERDICT.txt 2>&1; touch $O/done
