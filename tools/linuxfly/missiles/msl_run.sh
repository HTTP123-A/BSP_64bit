#!/bin/bash
# msl_run.sh NAME BASE - ONE hidden MSLX flight, the part that runs ON the A40 (sent by msl_lx.sh; after tools/linuxfly/crew/crew_run.sh). All of it lies in
# $BASE/runs/NAME (RAM). job/ = job.env, tail.lua, msl_scene.py, ini_set.py, msl_input.txt. The package $BASE/PKG is never written: the run gets its own hard links.
set -u; N=${1:?run}; BASE=${2:?folder of the job}; O=$BASE/runs/$N; J=$O/job
export HOME=/dev/shm/t2home; renice -n 19 $$ > /dev/null 2>&1
die() { echo "RUN INFRA $N $*" | tee -a $O/remote.txt; touch $O/done; exit 2; }
SCN=orders; PLAY=290; INI=; PKG=pkg_old; GAME=/dev/shm/t2home/bsp_ci/gamedata_t4c; SHOTS="shot_clock=5"; W=1280; H=720
. $J/job.env || die job.env
PK=$BASE/$PKG; [ -x $PK/bsp.sh ] && [ -d $GAME/scripts ] || die "no package $PKG or game data"
S=scripts/missions/bsm/bsm_03_running_the_palawan_passage.lua; C=universe/scenes/missions/bsm/bsm_03_running_the_palawan_passage.scn
mkdir -p $O/shots $O/run/boot
F=$(find $GAME/scripts/missions -ipath "$GAME/$S" | head -1); [ -f "$F" ] || die "no $S"; R=$O/save/${F#$GAME/}; mkdir -p $(dirname $R); { cat "$F"; echo; cat $J/tail.lua; } > "$R"
F=$(find $GAME/universe/scenes -ipath "$GAME/$C" | head -1); [ -f "$F" ] || die "no $C"; R=$O/save/${F#$GAME/}; mkdir -p $(dirname $R); python3 -B $J/msl_scene.py "$F" "$R" || die scene
F=$(find $GAME/scripts -ipath "$GAME/scripts/datatables/inputs.lua" | head -1); [ -f "$F" ] || die "no Inputs.lua"; R=$O/save/${F#$GAME/}; mkdir -p $(dirname $R); python3 -B $J/msl_keys.py "$F" "$R" || die keys
if [ -f $J/layer/arm_data.py ]; then   # the private data layer of the launcher: the model, and the two tables cut from the game's own
  (cd $J/layer && find models -type f | while read -r f; do R=$(cd $GAME && find models -ipath "$f" | head -1); mkdir -p "$O/save/$(dirname "${R:-$f}")"; cp "$f" "$O/save/${R:-$f}"; echo "layer ${R:-$f}"; done)
  python3 -B $J/layer/arm_data.py $GAME/scripts/datatables $O/save/scripts/datatables || die layer
  [ -d $J/layer/extra ] && cp -r $J/layer/extra/. $O/save/ && (cd $J/layer/extra && find . -type f | sed 's/^/layer /')   # files of other layers as they are (gun arcs)
fi
P5=$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5; : > $O/save/antialias_by_player
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 8\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H > $P5/options.txt
P=$O/pkg; cp -al $PK $P || die "package links"
ST=$(XDG_DATA_HOME=$O/state $P/bsp.sh --selftest 2>&1 | grep "^FAIL\|SELFTEST"); case "$ST" in *"SELFTEST PASS"*) ;; *) die "package self-test: $ST";; esac
if [ -n "$INI" ]; then cp $P/game/bsp_ultra.ini $O/ini.new && python3 -B -I $J/ini_set.py $O/ini.new $INI || die "ini $INI"; mv -f $O/ini.new $P/game/bsp_ultra.ini; fi
mkdir -p $O/state/bsp; : > $O/state/bsp/selftest_ok_$(sha256sum $P/MANIFEST.tsv | cut -c1-16)
exec 9> $BASE/gpu.lock      # at most 3 flights of this job at once; the GPU with the least load, 6 GB free
while :; do flock 9; k=0; for q in $BASE/runs/*/gpu.txt; do [ -f "$q" ] && [ ! -f "$(dirname $q)/done" ] && k=$((k + 1)); done; [ $k -lt 3 ] && break; flock -u 9; sleep 5; done
G=$(nvidia-smi --query-gpu=index,pci.bus_id,memory.used,utilization.gpu,memory.free --format=csv,noheader,nounits | while IFS=', ' read -r i b m u f; do [ "$f" -ge 6000 ] && echo "$((m + 100 * u)) $i $b"; done | sort -n | head -1)
[ -n "$G" ] || die "no GPU with 6 GB free"
set -- $G; BUS=$(echo $3 | tr 'A-F' 'a-f' | sed 's/^0000//'); DP=pci-$(echo $BUS | tr ':.' '__'); echo "$2 $BUS" > $O/gpu.txt; flock -u 9; exec 9>&-
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY; [ "$SCN" = orders ] && export G64_INPUT=$J/msl_input.txt; [ "$SCN" = armh ] && export G64_INPUT=$J/msl_input_armh.txt
export G64_TEST="mission=BSM03;play=$PLAY;end=1"; T0=$(date +%s)
env BSP_GAME_DIR=$GAME BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json DRI_PRIME=$DP \
  G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save BSP_D3D9_EXTRA="$SHOTS\nshot_dir=$O/shots" \
  G64_LIMIT=$((PLAY + 600)) G64_ARGS="skipLogos skipTitle" setsid nice -n 19 timeout -k 30 $((PLAY + 800)) xvfb-run -a -n 200 -s "-screen 0 ${W}x${H}x24" $P/bsp.sh > $O/out.txt 2>&1
RC=$?; rm -rf $O/pkg
echo "RUN $N rc $RC after $(($(date +%s) - T0)) s | GPU $(cat $O/gpu.txt) nice 19 | $PKG $(head -1 $PK/BUILD.txt | cut -c1-14) program $(sha256sum $PK/bin/bsp_native | cut -c1-12) | data $(basename $GAME) | scn $SCN | ini '$INI' | $(ls $O/shots | wc -l) pictures" | tee -a $O/remote.txt
grep -ahE 'MISSION (start|loaded|RESULT)|STOP:|guest fault|QUIT: code' $O/run/guest64.log $O/out.txt 2>/dev/null | cut -c1-200 | sort -u | tail -8 | tee -a $O/remote.txt
timeout 300 python3 -B $BASE/judge/msl_judge.py $O/run/guest64.log --game $GAME --expect $SCN > $O/VERDICT.txt 2>&1; echo "judge exit $?" >> $O/VERDICT.txt
touch $O/done
