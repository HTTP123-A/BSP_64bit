#!/bin/bash
# carrier4_lx.sh - the Linux half of the carrier4 flights (presets, arrest_wire, deck_crew + aa_crew, training_menu) on the A40, hidden.
#   on the main PC:  carrier4_lx.sh stage                 inputs (tails, layout, save, scenario, this script) -> A40 $R/in
#                    carrier4_lx.sh fly KIND [GPU] [TAG]  KIND = ag | arr | arr0 | crew | menu | panel; GPU = index (default: most free memory); waits, fetches to C4_OUT
#                    carrier4_lx.sh clean                 removes $R on the A40
#   on the A40:      carrier4_lx.sh run KIND GPU TAG      (called by fly)
# Another package / game data: C4_PKG=, C4_GAME= (paths on the A40).
# The frozen package is only READ (bsp.sh with BSP_RUN_DIR / BSP_SAVE_DIR in $R): the data changes go into the save folder (= the game's overlay),
# the switches of the test ([airgroup] test_actions, [crew] deck) into run/boot/bsp_user.ini, which settings.cpp reads before bsp_ultra.ini.
# big is only the ssh jump host. Displays only through xvfb-run -a -n 200; nice 19; nothing is stopped but the own timeout.
PKG=${C4_PKG:-/dev/shm/t2home/bsp_ci/agents/t2lx/release/t2_c2e4a0813}; GAME=${C4_GAME:-/dev/shm/memguard/data_game_data_b2011}
R=/dev/shm/t2home/bsp_ci/agents/carrier4
main() {
case "$1" in
stage)
  G=$(cd "$(dirname "$0")/../.." && pwd); T=$(mktemp -d); TL=$G/tools/win4060/flights/carrierproof; OV=/d/BSP_work/b2011/data_B2011/overlay
  J=scripts/missions/COTP-IJN/PRCPIJN/prcpijn_midway.lua; U=scripts/missions/usn/usn_13_truk.lua
  for k in ag arr crew menu panel; do mkdir -p $T/in/$k; done
  mkdir -p $T/in/ag/$(dirname $J) $T/in/arr/$(dirname $J) $T/in/crew/$(dirname $U) $T/in/ag/interface $T/in/arr/interface $T/in/panel/interface $T/in/menu/user_folders/csidl_5/Battlestations-Pacific/save
  { cat $OV/$J; echo; cat $TL/ag_cam_tail.lua; } > $T/in/ag/$J; { cat $OV/$J; echo; cat $TL/arr_flaps_tail.lua; } > $T/in/arr/$J
  { cat $OV/$U; echo; sed 's/THINKFN/lua_Think/g' /d/BSP_work/shipproof/tools/sp_tail.lua; } > $T/in/crew/$U
  for k in ag arr panel; do cp /d/BSP_work/carrierproof/layer_airgroup/overlay/interface/gui_support_full.lua $T/in/$k/interface/ || exit 2; done
  cp -r /d/BSP_work/b2011/save_all_unlocked/save/0 $T/in/menu/user_folders/csidl_5/Battlestations-Pacific/save/ || exit 2
  for f in menu panel; do tr -d '\r' < "$G/tools/linuxfly/carrier4_$f.txt" > $T/in/carrier4_$f.txt; done; tr -d '\r' < "$0" > $T/in/carrier4_lx.sh
  tar -C $T -czf - in | A40 "mkdir -p $R && rm -rf $R/in && tar -C $R -xzf - && find $R/in -type f | xargs md5sum"; rc=$?; rm -rf $T; exit $rc;;
fly)
  K=$2; TAG=${4:-1}; O=${C4_OUT:-/d/BSP_work/carrier4/runs}/lx_${K}_$TAG; mkdir -p $O
  A40 "C4_PKG=$PKG C4_GAME=$GAME bash $R/in/carrier4_lx.sh run $K ${3:-auto} $TAG" | tee $O/summary.txt
  A40 "cd $R/out/${K}_$TAG && tar -czf - out.txt run/boot run/d3d9.ini \$(cd $R/out/${K}_$TAG; ls -d run/*.log save/profiles gpu.txt 2>/dev/null)" | tar -C $O -xzf - || echo "fetch of the logs failed"
  A40 "cd $R/out/${K}_$TAG && mkdir -p jpg && ls shots/*.png | xargs -P 6 -I{} sh -c 'nice -n 19 convert {} -quality 90 jpg/\$(basename {} .png).jpg' && tar -cf - jpg" | tar -C $O -xf - || echo "fetch of the pictures failed"
  echo "results $O: $(ls $O/jpg 2>/dev/null | wc -l) pictures";;
clean) A40 "rm -rf $R; ls -d $R 2>&1; df -h /dev/shm | tail -1";;
run) run "$2" "$3" "${4:-1}";;
*) sed -n 2,8p "$0"; exit 2;;
esac; }
A40() { local big a40; read big a40 < "$(cd "$(dirname "$0")/../.." && pwd)/out/a40_ssh.txt" || { echo "INFRA: no out/a40_ssh.txt (jump host, A40 alias)"; return 2; }   # kept out of git
  ssh -o BatchMode=yes "$big" "ssh -o BatchMode=yes -o ServerAliveInterval=30 $a40 $(printf %q "$1")"; }
run() {   # KIND GPU TAG, on the A40
  local K=$1 GI=$2 d=$R/out/$1_$3 play test= inp= args="skipLogos skipTitle" ui= enter= every=150 lim
  export HOME=/dev/shm/t2home; renice -n 19 $$ > /dev/null 2>&1
  [ "$GI" = auto ] && GI=$(nvidia-smi --query-gpu=index,memory.free --format=csv,noheader,nounits | sort -t, -k2 -nr | head -1 | cut -d, -f1)
  local BUS=$(nvidia-smi -i $GI --query-gpu=pci.bus_id --format=csv,noheader | tr A-Z a-z | sed 's/^0000//;s/[:.]/_/g')
  case $K in
  ag)   play=360; test="mission=JM07;play=$play;end=1"; enter=5,8; ui="[airgroup]\r\ntest_actions=30:2,100:3,115:20,140:11\r\n";;
  arr|arr0) play=480; test="mission=JM07;play=$play;end=1"; enter=75,78; [ $K = arr0 ] && ui="[carrier]\r\nwires_visual=0\r\n";;   # arr0: the same flight without the wires' picture (its lines were never drawn, never removed)
  crew) play=300; test="mission=USN13;play=$play;end=1"; ui="[crew]\r\ndeck=2\r\n"; every=100;;
  menu) play=150; inp=$R/in/carrier4_menu.txt; args="skipLogos"; every=30;;
  panel) play=240; test="mission=JM07;play=$play;end=1"; inp=$R/in/carrier4_panel.txt; args="skipLogos"; every=60;;   # the player's own keys: Support Manager, F6 / F7 / F8, Shift+F5
  *) echo "unknown kind $K"; return 2;; esac
  lim=$((play * 3 + 400))
  rm -rf $d; mkdir -p $d/run/boot $d/save/user_folders/csidl_5/Battlestations-Pacific $d/shots; cp -r $R/in/${K%0}/. $d/save/
  [ -n "$ui" ] && printf "$ui" > $d/run/boot/bsp_user.ini
  unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
  local t0=$(date +%s); echo "carrier4 $K: package $(sha256sum $PKG/MANIFEST.tsv | cut -c1-16) $PKG, game data $GAME, GPU $GI pci-$BUS, start $(date +%T)"
  ( sleep 60; nvidia-smi --query-compute-apps=pid,gpu_bus_id,used_memory --format=csv,noheader; nvidia-smi | grep bsp_native ) > $d/gpu.txt 2>&1 &
  env BSP_GAME_DIR=$GAME BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 \
    DRI_PRIME=pci-$BUS XDG_DATA_HOME=$d/state XDG_CACHE_HOME=$d/cache BSP_RUN_DIR=$d/run BSP_SAVE_DIR=$d/save G64_LIMIT=$lim G64_ARGS="$args" ${test:+G64_TEST="$test"} ${enter:+G64_TEST_ENTER=$enter} ${inp:+G64_INPUT=$inp} \
    BSP_D3D9_EXTRA="shot_every=$every\nshot_dir=$d/shots" nice -n 19 timeout $((lim + 60)) xvfb-run -a -n 200 -s "-screen 0 1280x720x24" $PKG/bsp.sh > $d/out.txt 2>&1
  echo "exit $? after $(( $(date +%s) - t0 )) s, $(ls $d/shots | wc -l) shots, $(grep -c . $d/out.txt) lines"
  L="$d/out.txt"
  echo "faults: $(cat $L $d/run/*.log 2>/dev/null | grep -aE 'STOP:|guest fault|import without shim|found problems|K2_DEAD_CALL' | head -3 | cut -c1-200 | paste -sd'|')"
  grep -a 'MISSION RESULT\|MISSION start\|INPUT end' $L | cut -c1-200
  case $K in
  ag|panel) grep -a 'INPUT mark\|INPUT unit' $L | cut -c1-120; grep -a 'airgroup:' $L | grep -v PANEL | cut -c1-200 | head -60; grep -a 'PANEL' $L | grep -c 'rearm ';  grep -a 'PANEL' $L | grep -c 'airborne';;
  arr|arr0) grep -a 'guest memory:' $L | cut -c1-160; grep -a 'arrest:\|plane_flaps:\|ARR ERROR' $L | grep -v 'trace' | cut -c1-230 | head -60;;
  crew) grep -a 'deck_crew: gun crews\|deck_crew: on\|ships known\|SP ERROR' $L | cut -c1-260 | head -40;;
  menu) grep -a 'INPUT mark\|INPUT key\|INPUT state' $L | cut -c1-160;;
  esac; }
main "$@"
