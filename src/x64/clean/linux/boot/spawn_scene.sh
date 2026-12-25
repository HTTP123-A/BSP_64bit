#!/bin/bash
# spawn_scene.sh PKG OUT NAME LUA [GDBX] - one hidden TRN9 run with a mission overlay (tools/texmip/flicker_scene.py LUA: ships spawned by
# SpawnNew at 6 s on the training grounds), as rel_fly.sh (private Xvfb, NVIDIA off screen, audio dummy, nice 10). GDBX: a gdb command file;
# the package is then a copy with bin/bsp_native wrapped in gdb -batch (manifest rewritten, selftest stamped; the copy's MANIFEST.tsv is a new
# file, never a hard link into the frozen package). Summary: "SPAWN <NAME> PASS|FAIL spawned ..., fault ...".
P=${1:?package}; O=${2:?out}; N=${3:?name}; L=${4:?lua}; X=${5:-}; G=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b2011}; R=$O/$N
rm -rf $R; mkdir -p $R/state/bsp $R/save/scripts/missions/traininggrounds $R/save/user_folders/csidl_5/Battlestations-Pacific
cp $L $R/save/scripts/missions/traininggrounds/community_allied.lua
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > $R/save/user_folders/csidl_5/Battlestations-Pacific/options.txt
if [ -n "$X" ]; then
  Q=$O/pkg_gdb; if [ ! -x $Q/bin/bsp_native.real ]; then
    rm -rf $Q; cp -a $P $Q; mv $Q/bin/bsp_native $Q/bin/bsp_native.real
    printf '#!/bin/bash\nexec gdb -batch -x "$GDBX" --args "$(dirname "$0")/bsp_native.real" "$@"\n' > $Q/bin/bsp_native; chmod +x $Q/bin/bsp_native
    python3 -B -c "import sys; sys.path.insert(0, '$Q/check'); import bsppkg; bsppkg.write_manifest('$Q')"; fi
  : > $R/state/bsp/selftest_ok_$(sha256sum $Q/MANIFEST.tsv | cut -c1-16); P=$Q; export GDBX=$X
fi
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
env BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 \
  XDG_DATA_HOME=$R/state BSP_RUN_DIR=$R/run BSP_SAVE_DIR=$R/save G64_ARGS="skipLogos skipTitle" G64_TEST="mission=TRN9;play=${SPAWN_PLAY:-30};end=1" G64_LIMIT=300 \
  nice -n 10 timeout 900 xvfb-run -a -s "-screen 0 1280x720x24" $P/bsp.sh > $R/run.txt 2>&1; rc=$?
SP=$(grep -ah 'FLICKERSCENE spawned' $R/run.txt $R/run/*.log 2>/dev/null | grep -o 'spawned [0-9a-z]*' | sort -u | tr '\n' ' ')
F=$(grep -ah -m1 -E 'guest fault|STOP:|C0000005' $R/run.txt $R/run/guest64.log 2>/dev/null | head -1 | cut -c1-170)
V=PASS; [ -n "$F" ] && V=FAIL
echo "SPAWN $N $V ${SP:-nothing spawned}; ${F:-no fault}; exit $rc"
