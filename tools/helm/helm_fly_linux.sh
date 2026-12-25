#!/bin/bash
# helm_fly_linux.sh NAME MISSION PLAN PLAY_S [PKG] [GAME] - one hidden helm-test flight of the Linux player (runs ON pctest or big, as pw04_fly.sh):
# the package PKG (default ~/bsp_release/current) with the game data GAME (default ~/bsp_ci/game_data_b2011), a save overlay whose
# Scripts/global/smartweapons.lua = the game's own + HT_PLAN + tools/helm/helmtest.lua (copied next to this script). Private Xvfb, off screen,
# audio dummy, nice 10. Output: ~/bsp_ci/agents/helm/NAME (boot.txt, run/guest64.log); the HT lines are printed at the end.
# HT_KEYS="law=0;look=0;trace=1": [helm] keys of own/ai/helm_law.cpp, set in a copy of the package's bsp_ultra.ini (G64_INI; variant.py set_keys).
N=${1:?name}; M=${2:?mission}; PLAN=${3:-turns}; P=${4:-600}; PK=${5:-$HOME/bsp_release/current}; G=${6:-$HOME/bsp_ci/game_data_b2011}
B=$HOME/bsp_ci/agents/helm; O=$B/$N; W=1280; H=720
rm -rf $O; mkdir -p $O/save/user_folders/csidl_5/Battlestations-Pacific $O/save/scripts/global
{ cat $G/scripts/global/smartweapons.lua; echo; echo "HT_PLAN = \"$PLAN\""; cat $B/helmtest.lua; } > $O/save/scripts/global/smartweapons.lua
[ -n "$HT_EXTRA" ] && cat $B/$HT_EXTRA >> $O/save/scripts/global/smartweapons.lua
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 0\r\nFoliage 0\r\nShadow 0\r\nReflection 0\r\nTextureDetail 0\r\nObjectDetail 0\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H > $O/save/user_folders/csidl_5/Battlestations-Pacific/options.txt
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
if [ -n "$HT_KEYS" ]; then
  I=$(find -L $PK -maxdepth 3 -iname bsp_ultra.ini | head -1); [ -n "$I" ] || { echo "INFRA: no bsp_ultra.ini in $PK"; exit 2; }
  cp "$I" $O/bsp_ultra.ini && python3 -I -c "import sys; sys.path.insert(0, '$B'); import variant; print('helm keys', variant.set_keys('$O/bsp_ultra.ini', [k for k in '$HT_KEYS'.split(';') if '=' in k]))" || exit 2
  export G64_INI=$O/bsp_ultra.ini
fi
S=$((P + 400))
env BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json \
  G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save \
  G64_LIMIT=$S G64_ARGS="skipLogos skipTitle" G64_TEST="mission=$M;play=$P;end=1${HT_SPEED:+;speed=$HT_SPEED}" \
  nice -n 10 timeout $((S + 300)) xvfb-run -a -s "-screen 0 ${W}x${H}x24" $PK/bsp.sh > $O/boot.txt 2>&1
echo "$N exit $?"
grep -aE 'MISSION (start|loaded|RESULT|played)|STOP|guest fault|QUIT: code' $O/boot.txt | cut -c1-200 | tail -6
grep -ah 'HT ' $O/run/guest64.log $O/boot.txt 2>/dev/null | sed 's/.*\(HT \)/\1/' | grep -v TRACE | sort -u | head -80
grep -ah 'HELM \(STAT\|ISLAND\|GROUND\|BOWDOWN\)\|helm: law' $O/run/guest64.log 2>/dev/null | tail -40
