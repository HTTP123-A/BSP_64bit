#!/bin/bash
# l2011_checks.sh PKG OUT CASE... - L20.11 extra checks (B20.11 code on Linux), hidden like rel_fly.sh: the frozen or installed package through its
# bsp.sh only, private Xvfb of the asked size, the NVIDIA card off screen, SDL audio dummy, live window/films/sound 0, nice 10. Game data read only.
# Cases (one summary line each, "CHK <case> PASS|FAIL ..."):
#   smoke         IJN12 60 s at 1920x1080
#   jm05_N ijn01_N  JM05 / IJN01 180 s (fix2010: the Lua job race made them STOP), N = run number
#   mb0 mb1 mb2   IJN12 90 s with bsp_user.ini [fx] muzzle_blast=0/1/2: the "fx: muzzle_blast=N" line must say N
#   fps1080 fps1440   IJN11 60 s at 1920x1080 / 2560x1440 (frame and renderer ms, the device size must be the asked one)
#   keys          JM07 240 s, the map opened and F5 / F6 / F8 pressed (airgroup keys are game input actions IC_AG_* 104..110 since B20.11)
# Every case: no "guest fault|STOP:|found problems", shader cache misses and GPU flag / post shader lines counted.
P=${1:?package}; O=${2:?out}; shift 2; G=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b2011}; mkdir -p $O
export BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
GPU=$(nvidia-smi --query-gpu=name --format=csv,noheader 2>/dev/null | head -1)
go() {   # NAME RES PLAY MISSION [USER_INI_LINES] [INPUT_FILE]
  local n=$1 res=$2 play=$3 m=$4 ui=$5 inp=$6 W=${2%x*} H=${2#*x}; local d=$O/$n; rm -rf $d; mkdir -p $d/run/boot $d/save/user_folders/csidl_5/Battlestations-Pacific
  printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H > $d/save/user_folders/csidl_5/Battlestations-Pacific/options.txt
  [ -n "$ui" ] && printf "$ui" > $d/run/boot/bsp_user.ini
  local t0=$(date +%s)
  env XDG_DATA_HOME=$d/state BSP_RUN_DIR=$d/run BSP_SAVE_DIR=$d/save G64_LIVE_sound=0 G64_LIMIT=$((play + 400)) G64_ARGS="skipLogos skipTitle" \
      G64_TEST="mission=$m;play=$play;end=1" ${inp:+G64_INPUT=$inp} nice -n 10 timeout $((play + 600)) xvfb-run -a -s "-screen 0 ${W}x${H}x24" $P/bsp.sh > $d/out.txt 2>&1; local rc=$?
  local L="$d/out.txt $d/run/guest64.log"
  RESL=$(grep -h 'MISSION RESULT' $L 2>/dev/null | head -1 | sed 's/.*MISSION RESULT //' | cut -c1-90)
  REND=$(grep -rhoE '[0-9.]+ ms a frame, slowest [0-9.]+, [0-9.]+ ms of it in the renderer.*mission clock [0-9.]+' $L $d/run 2>/dev/null | awk '$NF > 0 {f += $1; r += $7; if ($6+0 > w) w = $6+0; k++} END {if (k) printf "frame %.2f ms (%.0f fps), slowest %.0f ms, renderer %.2f ms", f/k, 1000*k/f, w, r/k}')
  FAULT=$(grep -rh -m1 -E 'guest fault|STOP:|found problems|BSPCHECK flags_(coverage|texture|shader) FAIL' $L 2>/dev/null | head -1 | cut -c1-160)
  MISS=$(cat $d/run/*.log $d/out.txt 2>/dev/null | grep -c 'SHADER CACHE MISS')
  FLAGS=$(grep -rhoE 'flags: [^,;]{0,60}' $L $d/run 2>/dev/null | sort | uniq -c | sort -rn | head -2 | awk '{$1=$1; print}' | paste -sd'|')
  POST=$(grep -rhiE 'post(fx| shader| pass)[^;]{0,60}' $d/run/*.log 2>/dev/null | sort | uniq -c | sort -rn | head -2 | awk '{$1=$1; print}' | cut -c1-90 | paste -sd'|')
  DEV=$(grep -rh 'd3d9: device [0-9]*x[0-9]*' $L $d/run 2>/dev/null | tail -1 | grep -oE '[0-9]+x[0-9]+' | head -1)
  SECS=$(( $(date +%s) - t0 ))
  V=PASS; [ -z "$RESL" ] && V=FAIL; [ -n "$FAULT" ] && V=FAIL; [ "$DEV" != "$res" ] && V=FAIL
  LINE="$m $res (device ${DEV:-?}): ${RESL:-no MISSION RESULT}; ${REND:-no frame lines}; cache misses $MISS; flags ${FLAGS:-none}; post ${POST:-none}; ${FAULT:+FAULT $FAULT; }${SECS} s, exit $rc"
}
for c in "$@"; do case $c in
  smoke) go smoke 1920x1080 60 IJN12; echo "CHK smoke $V $LINE";;
  jm05_*) go $c 1920x1080 180 JM05; echo "CHK $c $V $LINE";;
  ijn01_*) go $c 1920x1080 180 IJN01; echo "CHK $c $V $LINE";;
  mb[012]) k=${c#mb}; go $c 1920x1080 90 IJN12 "[fx]\r\nmuzzle_blast=$k\r\n"
     ML=$(grep -rh 'fx: muzzle_blast=' $O/$c/out.txt $O/$c/run 2>/dev/null | head -1 | grep -oE 'muzzle_blast=[0-9]+'); FX=$(grep -rhic 'missing effect\|no effect row\|effect .* not found' $O/$c/run/*.log 2>/dev/null | paste -sd+ | bc)
     [ "$ML" != "muzzle_blast=$k" ] && V=FAIL; echo "CHK $c $V ${ML:-no muzzle_blast line}, missing-effect lines ${FX:-0}; $LINE";;
  fps1080) go $c 1920x1080 60 IJN11; echo "CHK $c $V $LINE${GPU:+ on $GPU}";;
  fps1440) go $c 2560x1440 60 IJN11; echo "CHK $c $V $LINE${GPU:+ on $GPU}";;
  keys) S=$O/keys_input.txt; { echo "# keys: map, F6 preset 2, F8 launch all, F5 preset 1, F7 preset 3"; echo "w 45"; echo "mark map"; echo "key M"; echo "w 4"
        for k in F6 F8 F5 F7 F8; do echo "mark $k"; echo "key $k"; echo "w 6"; done; echo "key M"; echo "w 3"; echo "mark no map: F6, F8"; echo "key F6"; echo "w 4"; echo "key F8"; echo "w 4"; } > $S
     go keys 1920x1080 240 JM07 "" $S; AG=$O/keys/ag.txt; grep -rh 'airgroup' $O/keys/out.txt $O/keys/run 2>/dev/null | cut -c1-200 > $AG
     KEYS=$(grep -rhc 'INPUT key F[5-8]' $O/keys/out.txt $O/keys/run 2>/dev/null | paste -sd+ | bc); NO=$(grep -rhc 'INPUT no SDL scancode' $O/keys/out.txt $O/keys/run 2>/dev/null | paste -sd+ | bc)
     WR=$(grep -c 'Support Manager update wrapped' $AG); BW=$(grep -m1 -oE '[0-9] of 2 air base steps wrapped' $AG)
     ACT=$(grep -cE 'Preset [0-9] \(.*\) on|Launch all: [0-9]|rearming, ready in' $AG)
     [ "${NO:-0}" -gt 0 ] || [ "$WR" = 0 ] && V=FAIL
     echo "CHK keys $V keys pressed ${KEYS:-0} (no scancode ${NO:-0}), panel wrap $WR, ${BW:-no air base line}, preset/launch/rearm lines $ACT; $LINE";;
  *) echo "CHK $c FAIL unknown case";;
esac; done
