#!/bin/bash
# fly.sh PKG TAG ["SCENES"]  - ng2_horizonline: the side-effect scenes, hidden, on the A40 (Linux package PKG; results runs/TAG/<scene>/shots).
#   day    PW02: down (camera steep, no horizon), isle (coast behind the smoke), far1..far4 (high camera, four directions: sea and land past 20 km), low
#   day2   PW02: land, land2 (the smoke in front of the far mountain), far5, far6 (from further away)
#   night  WW2SAVO: the same kinds of view by night                binoc  PW02: smoke 2.5 km ahead of the player's ship, binoculars 2x 4x 8x off
#   cloud  IJN20: overcast, camera 1,280 m up, level                spray  IJN23: rough sea, bow spray, camera near the water line
#   At most 4 games at once, nice 10, xvfb 200+. A picture every 10 s of mission clock; compare.py knows which clock shows what (scenes.json).
[ "$(hostname)" = PowerEdge-R760xa ] || { echo "REFUSED: only on the A40"; exit 2; }
H=$(cd "$(dirname "$0")" && pwd); P=${1:?package}; T=${2:?tag}; SC=${3:-day day2 night binoc cloud spray}
G=${HLS_GAME:-/dev/shm/memguard/data_game_data_b2011}; case "$T" in *[!A-Za-z0-9_-]*) echo "REFUSED: tag"; exit 2;; esac
[ -f "$P/bsp.sh" ] && [ -d "$G/scripts/missions/newmis" ] || { echo "INFRA: package or game data"; exit 2; }
bash "$P/bsp.sh" --selftest 2>&1 | grep -aq 'SELFTEST PASS' || { echo "INFRA: package self-test"; exit 2; }
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
one() {
  s=$1; R=$H/runs/$T/$s; rm -rf "${R:?}"; mkdir -p "$R/shots" "$R/state" "$R/run" "$R/save/user_folders/csidl_5/Battlestations-Pacific"
  read -r M F PLAY < <(python3 -B "$H/scenes.py" mission $s); mkdir -p "$R/save/scripts/missions/$(dirname $F)"
  { cat "$G/scripts/missions/$F"; python3 -B "$H/scenes.py" lua $s; } > "$R/save/scripts/missions/$F"
  printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1920 1080\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > "$R/save/user_folders/csidl_5/Battlestations-Pacific/options.txt"
  printf '[signin]\r\nmode=auto\r\n[limiter]\r\nfps=0\r\n' > "$R/save/xlive_stub.ini"
  env BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 \
      XDG_DATA_HOME=$R/state BSP_RUN_DIR=$R/run BSP_SAVE_DIR=$R/save G64_LIMIT=500 G64_ARGS="skipLogos skipTitle" G64_TEST="mission=$M;play=$PLAY;end=1;speed=4" BSP_RENDER_OPTIONS="${HLS_OPT:-ocean_v5_look=0,look_smoke=0,look_terrain=0}" \
      BSP_D3D9_EXTRA="shots=999999999\nshot_clock=10\nshot_dir=$R/shots" nice -n 10 timeout 560 xvfb-run -a -n 200 -s "-screen 0 1920x1080x24" "$P/bsp.sh" > "$R/run.log" 2>&1; rc=$?
  echo "$(date +%T) $T $s $M rc $rc, shots $(ls "$R/shots" | wc -l), HLS lines $(grep -ac 'HLS camera true\|HLS binoc press' "$R/run.log"), errors $(grep -aci 'HLS ERROR\|guest fault' "$R/run.log"), $(grep -a 'MISSION RESULT' "$R/run.log" | head -1 | sed 's/.*RESULT/RESULT/' | cut -c1-90)"
}
for s in $SC; do while [ "$(jobs -rp | wc -l)" -ge 4 ]; do sleep 1; done; one $s & sleep 0.5; done; wait; echo "FLY $T done"
