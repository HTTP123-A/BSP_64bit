#!/bin/bash
# fly_skyband.sh PKG TAG [render options k=v,..]   (on the A40, hidden)  - the owner's sky band scene: IJN20 + skyband_tail.lua, J7W1 at 1300 m.
# env: SPX SPZ (0 0) where the planes appear (the mission clouds are near the map centre) SPEED (4) PLAY (140) SHOT (3) PROBE "x,y@clock|.." (needs dump_at=<frame> in the render options: probe= alone is ignored offscreen)
#      FAR=20000 : [scale_fire] display_far in a COPY of the package
H=$(cd "$(dirname "$0")" && pwd); W=/dev/shm/t2home/bsp_ci/agents/horizonline/skyband; P=${1:?pkg}; T=${2:?tag}; K=${3:-}
G=${GAME:-/dev/shm/memguard/data_game_data_b2011}; R=$W/runs/$T; PLAY=${PLAY:-140}; SPEED=${SPEED:-4}
[ "$(hostname)" = PowerEdge-R760xa ] || { echo "REFUSED: not the A40"; exit 2; }
rm -rf "${R:?}"; mkdir -p $R/shots $R/state $R/run $R/save/scripts/missions/ijn $R/save/user_folders/csidl_5/Battlestations-Pacific
if [ -n "${FAR:-}" ]; then cp -a $P $R/pkg; P=$R/pkg; sed -i '/^\[scale_fire\]/,/^\[/s/^display_far *=[^;#]*/display_far='$FAR' /' $P/game/bsp_ultra.ini; grep -q "^display_far=$FAR " $P/game/bsp_ultra.ini || { echo 'display_far not set'; exit 2; }
  mkdir -p $R/state/bsp; : > $R/state/bsp/selftest_ok_$(sha256sum $P/MANIFEST.tsv | cut -c1-16); fi
cat $G/scripts/missions/ijn/ijn_20_fiji.lua $H/../win4060/flights/skyband_tail.lua | sed "s/SKB.x, SKB.z = p.x, p.z/p = { x = ${SPX:-0}, y = 0, z = ${SPZ:-0} }; SKB.x, SKB.z = p.x, p.z/" > $R/save/scripts/missions/ijn/ijn_20_fiji.lua
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1920 1080\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > $R/save/user_folders/csidl_5/Battlestations-Pacific/options.txt
printf '[signin]\r\nmode=auto\r\n[limiter]\r\nfps=0\r\n' > $R/save/xlive_stub.ini
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
env BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 \
 XDG_DATA_HOME=$R/state BSP_RUN_DIR=$R/run BSP_SAVE_DIR=$R/save G64_LIMIT=400 G64_ARGS="skipLogos skipTitle" G64_TEST="mission=IJN20;play=$PLAY;end=1;speed=$SPEED" \
 BSP_RENDER_OPTIONS="$K" BSP_D3D9_EXTRA="shot_clock=${SHOT:-3}\nshot_dir=$R/shots\nprobe=${PROBE:-}" \
 nice -n 10 timeout 500 xvfb-run -a -n 200 -s "-screen 0 1920x1080x24" $P/bsp.sh > $R/run.log 2>&1; rc=$?
rm -rf "$R/pkg"
echo "DONE $T rc $rc shots $(ls $R/shots | wc -l) selected $(grep -ac 'SKB selected true' $R/run.log) $(grep -a -h 'fog skirt:' $R/run/bsp_r4lib.log | head -1 | cut -c16-90)" | tee $R/done.txt
