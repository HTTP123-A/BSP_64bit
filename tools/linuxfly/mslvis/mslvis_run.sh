#!/bin/bash
# mslvis_run.sh NAME - ONE hidden MSLVIS flight, the part that runs ON the A40 (sent by mslvis_lx.sh; after msl_run.sh of ng2_missiles and a40_run.sh of
# train 5). All of it lies in $BASE/runs/NAME (RAM). job/ = job.env, tail.lua, input, tools, and with LAYER=<dir> save/ = that data layer (the user overlay is
# read before the game data). The package $BASE/PKG is never written: the run gets its own hard links.
set -u; N=${1:?run}; BASE=/dev/shm/t2home/bsp_ci/agents/mslvis; O=$BASE/runs/$N; J=$O/job
[ "$(nproc)" = 112 ] || { echo "NOT THE A40: $(hostname)"; exit 9; }
export HOME=/dev/shm/t2home; renice -n 19 $$ > /dev/null 2>&1
die() { echo "RUN INFRA $N $*" | tee -a $O/remote.txt; touch $O/done; exit 2; }
SCN=each; PLAY=600; INI=; PKG=pkg_old; GAME=/dev/shm/t2home/bsp_ci/gamedata_t5; SHOTS="burst_clock=5\\nburst_secs=99999\\nburst_every=30"; W=2560; H=1440; ROPT=; LAYER=
. $J/job.env || die job.env
PK=$BASE/$PKG; [ -x $PK/bsp.sh ] && [ -d $GAME/scripts ] || die "no package $PKG or game data"
S=scripts/missions/bsm/bsm_03_running_the_palawan_passage.lua; K=scripts/datatables/inputs.lua
mkdir -p $O/shots $O/run/boot $O/save; [ -d $J/save ] && cp -r $J/save/. $O/save/
# the script of the flight = the mission's own (of the layer, else of the game) + the tail; one spelling of a name only, Linux would keep both
own() { local f; f=$(find $O/save -ipath "$O/save/$1" | head -1); [ -f "$f" ] && { echo "$f"; return; }; find $GAME/${1%%/*} -ipath "$GAME/$1" | head -1; }
F=$(own $S); [ -f "$F" ] || die "no $S"; R=$O/save/${F#$GAME/}; case "$F" in $O/*) R=$F;; esac; cat "$F" > $O/m.lua; echo >> $O/m.lua; cat $J/tail.lua >> $O/m.lua; mkdir -p "$(dirname "$R")"; mv $O/m.lua "$R"
F=$(own $K); [ -f "$F" ] || die "no Inputs.lua"; R=$O/save/${F#$GAME/}; case "$F" in $O/*) R=$F;; esac; python3 -B $J/mslvis_keys.py "$F" $O/k.lua || die keys; mkdir -p "$(dirname "$R")"; mv $O/k.lua "$R"
TWO=$(cd $O/save && find . -type f | tr 'A-Z' 'a-z' | sort | uniq -d | head -3); [ -z "$TWO" ] || die "two spellings: $TWO"
# a layer's file must take the spelling the game data has, or the Linux data would hold it twice
P5=$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5; : > $O/save/antialias_by_player
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 4\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H > $P5/options.txt
P=$O/pkg; cp -al $PK $P || die "package links"
ST=$(XDG_DATA_HOME=$O/state $P/bsp.sh --selftest 2>&1 | grep "^FAIL\|SELFTEST"); case "$ST" in *"SELFTEST PASS"*) ;; *) die "package self-test: $ST";; esac
if [ -n "$INI" ]; then cp $P/game/bsp_ultra.ini $O/ini.new && python3 -B -I $J/ini_set.py $O/ini.new $INI || die "ini $INI"; mv -f $O/ini.new $P/game/bsp_ultra.ini; fi
mkdir -p $O/state/bsp; : > $O/state/bsp/selftest_ok_$(sha256sum $P/MANIFEST.tsv | cut -c1-16)
exec 9> $BASE/gpu.lock      # at most 2 flights of this branch at once; the GPU with the least load, 6 GB free
while :; do flock 9; k=0; for q in $BASE/runs/*/gpu.txt; do [ -f "$q" ] && [ ! -f "$(dirname $q)/done" ] && k=$((k + 1)); done; [ $k -lt 2 ] && break; flock -u 9; sleep 5; done
G=$(nvidia-smi --query-gpu=index,pci.bus_id,memory.used,utilization.gpu,memory.free --format=csv,noheader,nounits | while IFS=', ' read -r i b m u f; do [ "$f" -ge 6000 ] && echo "$((m + 100 * u)) $i $b"; done | sort -n | head -1)
[ -n "$G" ] || die "no GPU with 6 GB free"
set -- $G; BUS=$(echo $3 | tr 'A-F' 'a-f' | sed 's/^0000//'); DP=pci-$(echo $BUS | tr ':.' '__'); echo "$2 $BUS" > $O/gpu.txt; flock -u 9; exec 9>&-
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY; export G64_INPUT=$J/mslvis_input.txt
export G64_TEST="mission=BSM03;play=$PLAY;end=1"; T0=$(date +%s)
env BSP_GAME_DIR=$GAME BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json DRI_PRIME=$DP \
  G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save BSP_D3D9_EXTRA="$SHOTS\nshot_dir=$O/shots" \
  ${ROPT:+BSP_RENDER_OPTIONS="$ROPT"} G64_LIMIT=$((PLAY + 900)) G64_ARGS="skipLogos skipTitle" setsid nice -n 19 timeout -k 30 $((PLAY + 1100)) xvfb-run -a -n 200 -s "-screen 0 ${W}x${H}x24" $P/bsp.sh > $O/out.txt 2>&1
RC=$?; cp $O/run/boot/d3d9.ini $O/d3d9.txt 2>/dev/null || cp $(find $O/run $O/state -name d3d9.ini | head -1) $O/d3d9.txt 2>/dev/null; rm -rf $O/pkg
echo "RUN $N rc $RC after $(($(date +%s) - T0)) s | GPU $(cat $O/gpu.txt) nice 19 | $PKG $(head -1 $PK/BUILD.txt | cut -c1-14) program $(sha256sum $PK/bin/bsp_native | cut -c1-12) | data $(basename $GAME) layer '${LAYER##*/}' | scn $SCN | ${W}x$H render '$ROPT' ini '$INI' | $(ls $O/shots | wc -l) pictures" | tee -a $O/remote.txt
grep -ahE 'MISSION (start|loaded|RESULT)|STOP:|guest fault|QUIT: code|upscaler' $O/run/guest64.log $O/out.txt 2>/dev/null | cut -c1-200 | sort -u | tail -12 | tee -a $O/remote.txt
[ -f $J/mslvis_pix.py ] && { nice -n 19 timeout 900 python3 -B $J/mslvis_pix.py $O > $O/PIX.txt 2>&1; echo "pix exit $?" >> $O/PIX.txt; }
[ -f $J/mslvis_judge.py ] && { timeout 300 python3 -B $J/mslvis_judge.py $O --expect $SCN > $O/VERDICT.txt 2>&1; echo "judge exit $?" >> $O/VERDICT.txt; }
touch $O/done
