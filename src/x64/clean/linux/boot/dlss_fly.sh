#!/bin/bash
# dlss_fly.sh - DLSS on the Linux package, hidden (private Xvfb at the test size, the machine's NVIDIA card off screen, SDL audio dummy, live
# window/films/sound 0), started ONLY through the package's bsp.sh, each start in its own state / run / save folder (first-start selftest included).
# big (RTX 3080) and pctest (RTX 2080 Ti): copy this file + m5_check.py + dlss_sheet.py into one folder there and run it from that folder:
#   bash dlss_fly.sh PKG OUT [W H]        default 2560 1440
# Starts (IJN11 through the linked test driver, G64_TEST):
#   img_native / img_dlss   frame cap 60 ([limiter] fps=60): shots at frames 900 1500 2100 (the same scene in both) -> sheet.png (dlss_sheet.py)
#   native_1..3             no cap ([limiter] fps=0), scale 100, no upscaler: frame time, faults
#   dlss_1..3               no cap, the player's Options choice DLSS Quality: [render] upscaler=dlss in the run folder's boot/bsp_user.ini (what the menu writes; bsp.sh ->
#                           options + DXVK_NATIVE_NVX=1), so the menu -> bsp.sh -> renderer path is what runs
#   rec_ships               only with DLSS_REC=1: records 40 frames for the offline replay (OUT/ships.rec)
#   plant_noso              a package copy WITHOUT lib/libnvidia-ngx-dlss.so.*: bsp.sh must still start, the renderer must say "DLSS fallback"
#                           once and run FSR 2 (or TAA), the mission must pass (CAUGHT = clean fallback)
# Verdict lines: "DLSSFLY <name> PASS|FAIL ..." and the summary "DLSSFLY SUMMARY ...". nice 10. Game data read only (BSP_GAME_DIR).
P=${1:?package}; O=${2:?out}; W=${3:-2560}; H=${4:-1440}; X="$(cd "$(dirname "$0")" && pwd)"; G=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b2011u}   # B20.11 data (game_data_b2011 stops every package at a Lua error, L20.10 too)
mkdir -p $O; rm -f $O/verdicts.txt; P="$(cd $P && pwd)"
export BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI G64_USER_INI DISPLAY WAYLAND_DISPLAY DXVK_NATIVE_NVX DXVK_CONFIG_FILE BSP_DLSS_PATH BSP_RENDER_OPTIONS
go() {   # NAME PKG FPS USER_RENDER_LINES SHOTS [env words]: one hidden start through bsp.sh
  local n=$1 p=$2 fps=$3 ur=$4 sh=$5; shift 5; local S=$O/$n/save; rm -rf $O/$n; mkdir -p $S/user_folders/csidl_5/Battlestations-Pacific $O/$n/shots
  printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H > $S/user_folders/csidl_5/Battlestations-Pacific/options.txt
  printf '[signin]\r\nmode=auto\r\n[limiter]\r\nfps=%s\r\n' $fps > $S/xlive_stub.ini
  [ -n "$ur" ] && { mkdir -p $O/$n/run/boot; printf '[render]\n%b\n' "$ur" > $O/$n/run/boot/bsp_user.ini; }
  env XDG_DATA_HOME=$O/$n/state BSP_RUN_DIR=$O/$n/run BSP_SAVE_DIR=$S G64_LIMIT=300 G64_ARGS="skipLogos skipTitle" G64_TEST="mission=IJN11;play=60;end=1" \
      ${sh:+BSP_D3D9_EXTRA="shots=$sh\nshot_dir=$O/$n/shots"} "$@" nice -n 10 timeout 420 xvfb-run -a -n 200 -s "-screen 0 ${W}x${H}x24" $p/bsp.sh > $O/$n.txt 2>&1
  echo $? > $O/$n.exit; }
mean() {   # NAME: mean frame time / renderer time of the ring's frame lines while the mission clock runs (no cap: what the machine gives)
  grep -ahoE '[0-9.]+ ms a frame, slowest [0-9.]+, [0-9.]+ ms of it in the renderer.*mission clock [0-9.]+' $O/$1.txt $O/$1/run/*.log 2>/dev/null | awk '$NF > 5 {f += $1; r += $7; n++} END {if (n) printf "%.2f %.2f %d", f/n, r/n, n; else print "0 0 0"}'; }
r4() { if [ -s $O/$1/run/bsp_r4lib.log ]; then cat $O/$1/run/bsp_r4lib.log; else cat $O/$1.txt 2>/dev/null; fi; }   # the renderer log (bsp.sh's output repeats its lines: count them once)
judge() {   # NAME KIND(native|dlss|plant)
  local n=$1 k=$2 m5 why=; m5=$(python3 $X/m5_check.py $O/$n.txt --play 60 --frames 1200 | tail -1)
  case "$m5" in "M5 PASS"*) ;; *) why="$why; $m5";; esac
  local dl=$(r4 $n | grep -ac 'temporal: DLSS on:') fb=$(r4 $n | grep -ac 'temporal: DLSS fallback') run=$(r4 $n | grep -aoE 'upscaler [a-z0-9]+ asked, [a-z0-9]+ runs' | tail -1)
  local ev=$(r4 $n | grep -aoE 'temporal summary: DLSS [0-9]+ frames, [0-9]+ evaluations, DLSS itself [0-9.]+ ms GPU' | tail -1)
  grep -ahq 'VK_ERROR_DEVICE_LOST\|device removed' $O/$n.txt $O/$n/run/*.log 2>/dev/null && why="$why; the card was lost (VK_ERROR_DEVICE_LOST)"
  case $k in
    native) [ "$dl" = 0 ] || why="$why; DLSS ran in the native start";;
    dlss)   [ "$dl" -ge 1 ] && [ "$fb" = 0 ] || why="$why; DLSS did not run (on $dl, fallback $fb: $(r4 $n | grep -am1 'DLSS fallback' | cut -c1-200))"
            # look_dlss 24/12: with the package's DXVK (dxvk_record_patch.py) NGX records in its command stream, no flush of the game's thread; object vectors in batches
            local st=$(r4 $n | grep -aoE "recorded in DXVK's command stream; the calling thread spent [0-9.]+ ms" | tail -1 | awk '{print $(NF-1)}')
            awk -v t="${st:-9}" 'BEGIN {exit !(t < 0.1)}' || why="$why; not in DXVK's command stream or the calling thread waits (${st:-no line} ms)"
            r4 $n | grep -aoE 'objects: [0-9]+ draws in [0-9]+ batches \([0-9.]+' | tail -1 | tr -d '(' | awk 'BEGIN {r = 1} {r = !($2 > 0 && $7 < 5)} END {exit r}' || why="$why; object vectors not in batches"
            grep -aq 'DXVK_NATIVE_NVX\|VK_NVX_binary_import' $O/$n.txt $O/$n/run/*.log 2>/dev/null || why="$why; no VK_NVX extension in DXVK's log";;
    plant)  [ "$fb" = 1 ] && [ "$dl" = 0 ] || why="$why; fallback lines $fb, DLSS on $dl (want exactly one fallback line, no DLSS)"
            echo "$run" | grep -qE 'runs$' && ! echo "$run" | grep -q 'dlss runs' || why="$why; no fallback backend ($run)";;
  esac
  grep -aqE 'Segmentation|SIGSEGV|core dumped|Aborted' $O/$n.txt && why="$why; crash in the log"
  local t=($(mean $n)); echo "DLSSFLY $n $([ -z "$why" ] && echo PASS || echo FAIL) frame ${t[0]} ms ($(awk -v f=${t[0]} 'BEGIN {if (f > 0) printf "%.1f", 1000 / f; else print 0}') fps), renderer ${t[1]} ms, ${t[2]} lines; ${run:-no upscaler line}${ev:+; $ev}${why:+ -- WHY${why}}" | tee -a $O/verdicts.txt; }
GPU=$(nvidia-smi --query-gpu=name,driver_version --format=csv,noheader 2>/dev/null | head -1); echo "DLSSFLY machine $(hostname) GPU ${GPU:-none} ${W}x${H} package $P"
python3 -B -I $P/check/bsppkg.py verify $P | tail -1
DQ='upscaler=dlss'
go img_native $P 60 "" "900,1500,2100" BSP_RENDER_OPTIONS="scale=100,upscaler=off,dlss=0"; judge img_native native
go img_dlss $P 60 "$DQ" "900,1500,2100"; judge img_dlss dlss
python3 $X/dlss_sheet.py $O/sheet.png "native ${W}x${H}" $O/img_native/shots "DLSS Quality ${W}x${H}" $O/img_dlss/shots | tail -2
for i in 1 2 3; do go native_$i $P 0 "" "" BSP_RENDER_OPTIONS="scale=100,upscaler=off,dlss=0"; judge native_$i native; done
for i in 1 2 3; do go dlss_$i $P 0 "$DQ" ""; judge dlss_$i dlss; done
# DLSS_REC=1: 40 frames of the battle with moving ships (about 1 GB) for the offline replay: distant moving ships were soft with DLSS and FSR 2 (kObjectPx1000): compare taa_object_px=100 and 1
[ "${DLSS_REC:-0}" = 1 ] && { go rec_ships $P 60 "" "" BSP_RENDER_OPTIONS="scale=100,upscaler=off,dlss=0" BSP_D3D9_EXTRA="record=$O/ships.rec\nrecord_clock=25\nrecord_frames=40"
  echo "DLSSFLY recording $([ -s $O/ships.rec ] && ls -la $O/ships.rec | awk '{print $5, $9}' || echo missing)"; }
# the plant: the package without the DLSS runtime (a copy; the package itself stays as it is)
rm -rf $O/pkg_noso; cp -r $P $O/pkg_noso && rm -f $O/pkg_noso/lib/libnvidia-ngx-dlss.so*
go plant_noso $O/pkg_noso 0 "$DQ" ""; judge plant_noso plant
grep -aq 'found problems' $O/plant_noso.txt && echo "DLSSFLY plant_noso FAIL -- bsp.sh's selftest stopped the start (the runtime must be optional)"
r4 plant_noso | grep -a -m1 'DLSS fallback' | cut -c1-260
rm -rf $O/pkg_noso
for k in native dlss; do echo "DLSSFLY MEAN $k $(for i in 1 2 3; do mean ${k}_$i; echo; done | awk '$1 > 0 {f += $1; r += $2; n++} END {if (n) printf "frame %.2f ms (%.1f fps), renderer %.2f ms, %d runs", f/n, 1000*n/f, r/n, n}')"; done
echo "DLSSFLY SUMMARY $(grep -c ' PASS ' $O/verdicts.txt) of $(wc -l < $O/verdicts.txt) starts PASS"
