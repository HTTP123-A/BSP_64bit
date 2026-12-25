#!/bin/bash
# a40_run.sh NAME - ONE hidden feature flight, the part that runs ON the A40 (sent by a40_feat.sh, never on big). Everything of it lies in
# $BASE/runs/NAME (RAM). job/ = what a40_feat.sh sent: job.env, save/ (the user overlay), input.txt (G64_INPUT), ini_set.py, tail.lua + TAIL_SCRIPT.
# The package is $BASE/pkg (own frozen copy of the lane package, never written). bsp.sh always exports G64_INI = <package>/game/bsp_ultra.ini, so
# INI= settings need a variant: hard links of the package with its own bsp_ultra.ini; the pristine package passed its self-test first.
set -u; N=${1:?run}; BASE=/dev/shm/t2home/bsp_ci/agents/ng2vis; O=$BASE/runs/$N; J=$O/job; PK=$BASE/pkg; PV=$(sed -n "s/^PKGV=//p" $J/job.env | tail -1); [ -z "$PV" ] || PK=$BASE/pkgs/$PV; GAME=${LXF_GAME:-/dev/shm/memguard/data_game_data_b2011}
export HOME=/dev/shm/t2home; renice -n 19 $$ > /dev/null 2>&1
die() { echo "RUN INFRA $N $*" | tee -a $O/remote.txt; touch $O/done; exit 2; }
[ -x $PK/bsp.sh ] && [ -d $GAME/scripts ] || { echo "RUN INFRA not the A40 (no lane package or game data in /dev/shm)"; exit 2; }
MISSION=; PLAY=60; LIMIT=; SPEED=; TEST_EXTRA=; SHOTS=; W=1280; H=720; INI=; RENDER=; ROPT=; TAIL_SCRIPT=; GAME_ARGS="skipLogos skipTitle"; UNLOCKED=; SOUND=0; ENVX=; NOTEST=; STOP_ON=
. $J/job.env || die "job.env"
[ -z "$TEST_EXTRA" ] || TEST_EXTRA=";$TEST_EXTRA"
LIMIT=${LIMIT:-$((PLAY + 600))}
mkdir -p $O/shots $O/save $O/run/boot; [ -d $J/save ] && cp -r $J/save/. $O/save/
# the mission script (or global script) of the game's own data + the flight's tail; data and overlay find a name in any case
if [ -n "$TAIL_SCRIPT" ]; then F=$(find $GAME -ipath "$GAME/$TAIL_SCRIPT" | head -1); [ -f "$F" ] || die "no $TAIL_SCRIPT in the game data"
  R=${F#$GAME/}; mkdir -p $O/save/$(dirname $R); { cat "$F"; echo; cat $J/tail.lua; } > "$O/save/$R"
  [ "$(find $O/save -ipath "$O/save/$TAIL_SCRIPT" | wc -l)" = 1 ] || die "two spellings of $TAIL_SCRIPT"; fi
P5=$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5; : > $O/save/antialias_by_player
[ -f $P5/options.txt ] || printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 8\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H > $P5/options.txt
P=$PK
if [ -n "$INI" ]; then cp -al $PK $O/pkg || die "package links"; cp $PK/game/bsp_ultra.ini $O/ini.new && python3 -B -I $J/ini_set.py $O/ini.new $INI || die "ini $INI"
  mv -f $O/ini.new $O/pkg/game/bsp_ultra.ini; P=$O/pkg; fi
# v.* settings: the player's picture settings, [render] of <run>/boot/bsp_user.ini (bsp.sh appends them to the renderer options)
# lxfin: job/bsp_user.ini = the player's settings file as Options writes it (run/boot/bsp_user.ini), RENDER lines after it
[ -f $J/bsp_user.ini ] && cp $J/bsp_user.ini $O/run/boot/bsp_user.ini
[ -z "$RENDER" ] || { printf '[render]\r\n'; for kv in $RENDER; do printf '%s\r\n' "$kv"; done; } >> $O/run/boot/bsp_user.ini
ST=$(XDG_DATA_HOME=$O/state $PK/bsp.sh --selftest 2>&1 | tail -1); case "$ST" in *"SELFTEST PASS"*) ;; *) die "package self-test: $ST";; esac
mkdir -p $O/state/bsp; : > $O/state/bsp/selftest_ok_$(sha256sum $P/MANIFEST.tsv | cut -c1-16)
# GPU: lowest (memory MiB + 100 x utilization %, + 3000 for each flight of ours that has just taken it); 6 GB must be free
# at most LXF_SLOTS (8) flights of this lane at once: the A40 is a shared server
exec 9> $BASE/gpu.lock
while :; do flock 9; k=0; for q in $BASE/runs/*/gpu.txt; do [ -f "$q" ] && [ ! -f "$(dirname $q)/done" ] && k=$((k + 1)); done; [ $k -lt ${LXF_SLOTS:-6} ] && break; flock -u 9; sleep 5; done
G=$(nvidia-smi --query-gpu=index,pci.bus_id,memory.used,utilization.gpu,memory.free --format=csv,noheader,nounits | while IFS=', ' read -r i b m u f; do
  [ "$f" -ge 6000 ] || continue; k=0; for q in $BASE/runs/*/gpu.txt; do [ -f "$q" ] && [ ! -f "$(dirname $q)/done" ] && [ "$(cut -d' ' -f1 $q)" = $i ] && k=$((k + 1)); done; echo "$((m + 100 * u + 3000 * k)) $i $b"; done | sort -n | head -1)
[ -n "$G" ] || die "no GPU with 6 GB free"
set -- $G; GI=$2; BUS=$(echo $3 | tr 'A-F' 'a-f' | sed 's/^0000//'); DP=pci-$(echo $BUS | tr ':.' '__'); echo "$GI $BUS $DP" > $O/gpu.txt; flock -u 9; exec 9>&-
T=; [ -n "$NOTEST" ] || T="mission=$MISSION;play=$PLAY;end=1${SPEED:+;speed=$SPEED}$TEST_EXTRA"
SX=; [ -z "$SHOTS" ] || SX="$SHOTS\nshot_dir=$O/shots"
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
[ -f $J/input.txt ] && export G64_INPUT=$J/input.txt
[ -z "$T" ] || export G64_TEST="$T"
T0=$(date +%s)
env BSP_GAME_DIR=$GAME BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json DRI_PRIME=$DP \
  G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=$SOUND XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save ${SX:+BSP_D3D9_EXTRA="$SX"} \
  ${ROPT:+BSP_RENDER_OPTIONS="$ROPT"} G64_LIMIT=$LIMIT G64_ARGS="$GAME_ARGS" $ENVX \
  setsid nice -n 19 timeout -k 30 $((LIMIT + 200)) xvfb-run -a -n 200 -s "-screen 0 ${W}x${H}x24" $P/bsp.sh > $O/out.txt 2>&1 &
GP=$!
if [ -n "$STOP_ON" ]; then   # STOP_ON="S|REGEX": end this flight (its own process group) S seconds after the log line
  while kill -0 $GP 2>/dev/null; do sleep 3; grep -aqE "${STOP_ON#*|}" $O/run/engine.log $O/run/guest64.log 2>/dev/null || continue
    sleep ${STOP_ON%%|*}; echo "stopped by the runner after the line '${STOP_ON#*|}'" >> $O/remote.txt; kill -TERM -- -$GP 2>/dev/null; sleep 10; kill -KILL -- -$GP 2>/dev/null; break; done; fi
wait $GP; RC=$?
rm -rf $O/pkg
echo "RUN $N rc $RC after $(($(date +%s) - T0)) s | GPU $GI $BUS $DP nice 19 xvfb-run -a -n 200 ${W}x$H | pkg $(sha256sum $PK/MANIFEST.tsv | cut -c1-16) $(head -1 $PK/BUILD.txt | cut -c1-14) | data $(cut -d, -f2 $GAME/DATA_SOURCE.txt | tr -d ' )' | cut -c1-20) | ini '${INI}' render '${RENDER}' | test '$T' | $(ls $O/shots | wc -l) pictures" | tee -a $O/remote.txt
grep -ahE 'MISSION (start|loaded|RESULT)|STOP:|guest fault|QUIT: code' $O/run/guest64.log $O/out.txt 2>/dev/null | cut -c1-200 | sort -u | tail -8 | tee -a $O/remote.txt
touch $O/done
