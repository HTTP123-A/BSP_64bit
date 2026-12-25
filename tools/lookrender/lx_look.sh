#!/bin/bash
# lx_look.sh PKG GAME RUNS KEYS SPEED GPU_FROM "MISSIONS" FPS  - runs ON pctest (Linux, RTX 2080 Ti) out of the machine's kit, called by fly_look.sh pctest.
#   Per mission: run folder RUNS/MISSION with its own state, run and save folder; the save folder is the game's user overlay (bsp.sh G64_OVERLAY):
#   scripts/missions/newmis/<file>.lua = the game folder's script + the NEWMIS tail (auto-play) or the fixed scene (LOOK_SCENE=day|night). Through the package's bsp.sh only,
#   hidden (private Xvfb, display 200 and up; BSP_OFFSCREEN=1, SDL audio dummy, live window/films/sound 0), 1920x1080, clock x SPEED (G64_TEST speed=), shots every 20 s of
#   game time, gpuprof. nice 10, one game at a time on the card. LOOK_DRY=1: package self-test + the scripts, no game. Exit 2 infra / refused, 3 busy.
[ "$(hostname)" = pctest ] || { echo "REFUSED: this is $(hostname): the flights run on pctest only (big is the owner's play machine)"; exit 2; }
P=${1:?pkg}; G=${2:?game}; O=${3:?runs folder}; KEYS=$4; SPEED=${5:-4}; GF=${6:-30}; MS=${7:-WW2SAVO WW2RPLT PW02}; FPS=${8:-0}
full() { case "$1" in /*) echo "$1";; \~/*) echo "$HOME/${1#??}";; *) echo "$HOME/$1";; esac; }
P=$(full "$P"); G=$(full "$G"); H=$(cd "$(dirname "$0")" && pwd)
[ -f "$P/bsp.sh" ] || { echo "INFRA: no bsp.sh in $P (a Linux package folder on pctest)"; exit 2; }
[ -d "$G/scripts/missions/newmis" ] || { echo "INFRA: $G has no scripts/missions/newmis (game data with the new missions)"; exit 2; }
[ "$(df --output=avail -BG $HOME | tail -1 | tr -dc 0-9)" -ge 15 ] || { echo "INFRA: less than 15 GB free on $HOME"; exit 2; }
S=$(bash "$P/bsp.sh" --selftest 2>&1 | grep -a 'SELFTEST' | tail -1); case "$S" in *PASS*) echo "package: $S";; *) echo "INFRA: package self-test: ${S:-no verdict}"; exit 2;; esac
mkdir -p "$O"
if [ -z "${LOOK_DRY:-}" ]; then for i in $(seq 90); do pgrep -x bsp_native > /dev/null || break; [ $i = 1 ] && echo "waiting: another bsp_native runs on this machine"; [ $i = 90 ] && { echo "BUSY: another bsp_native for 15 min"; exit 3; }; sleep 10; done; fi
export BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
CPUS=$(( $(nproc) - 1 ))
for m in $MS; do
  R=$O/$m; rm -rf "${R:?}"; mkdir -p "$R/shots" "$R/state" "$R/run"
  F=$(python3 -B $H/look_lib.py file $m); S=$R/save/scripts/missions/newmis; mkdir -p "$S" "$R/save/user_folders/csidl_5/Battlestations-Pacific"
  cp "$G/scripts/missions/newmis/$F.lua" "$S/" && python3 -B $H/look_lib.py tail $m $H/newmis_tail.lua >> "$S/$F.lua" || { echo "INFRA: tail for $m"; exit 2; }
  [ -n "${LOOK_DRY:-}" ] && { echo "dry $m: $S/$F.lua $(wc -l < "$S/$F.lua") lines, scene ${LOOK_SCENE:-none}, keys $KEYS, game not started"; continue; }
  printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1920 1080\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > "$R/save/user_folders/csidl_5/Battlestations-Pacific/options.txt"
  printf '[signin]\r\nmode=auto\r\n[limiter]\r\nfps=%s\r\n' "$FPS" > "$R/save/xlive_stub.ini"   # bsp.sh writes only [signin] when missing; fps 0 = no frame cap (clean gpuprof)
  PLAY=$(python3 -B $H/look_lib.py play $m); MC=$(python3 -B $H/look_lib.py maxclock $m); LIM=$(( 300 + PLAY * 2 / SPEED + 120 ))
  echo "$(date +%T) flight $(basename "$O") $m: play $PLAY s game time at x$SPEED, limit $LIM s, keys $KEYS, fps cap $FPS"
  env XDG_DATA_HOME=$R/state BSP_RUN_DIR=$R/run BSP_SAVE_DIR=$R/save G64_LIMIT=$LIM G64_ARGS="skipLogos skipTitle" \
      G64_TEST="mission=$m;play=$PLAY;end=1;speed=$SPEED" BSP_RENDER_OPTIONS="$KEYS" \
      BSP_D3D9_EXTRA="shots=999999999\nshot_clock=20\nshot_dir=$R/shots\ngpu_file=$R/gpu.csv\ngpu_clock=$GF\ngpu_until=$((MC + 20))" \
      nice -n 10 taskset -c 0-$CPUS timeout $((LIM + 120)) xvfb-run -a -n 200 -s "-screen 0 1920x1080x24" "$P/bsp.sh" > "$R/run.log" 2>&1; rc=$?
  echo "$(date +%T)   rc $rc, shots $(ls $R/shots | wc -l), gpu.csv $(wc -l < $R/gpu.csv 2>/dev/null || echo none) lines, NEWMIS start $(grep -ac "NEWMIS $m start" $R/run.log) | $(grep -a 'NMA t ' $R/run.log | tail -1 | sed 's/.*NMA /NMA /' | cut -c1-90) | $(grep -a 'MISSION RESULT' $R/run.log | head -1 | cut -c1-120)"
done
exit 0
