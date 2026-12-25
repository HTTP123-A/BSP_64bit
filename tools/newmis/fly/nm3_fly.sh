#!/bin/bash
# nm3_fly.sh ID RUN [PLAY_S] [SPEED] - one hidden flight of a new mission ON pctest (Linux, RTX 2080 Ti), B20.12 NEWMIS3 (as claude2_pw04's
# pw04_fly.sh); called by lx_fly.sh out of the machine's kit (~/bsp_kit/kit/current/newmis_fly). Refuses every other machine (big = the owner's play machine).
# Package: NM3_PKG (a Linux package folder on pctest) as a hard-linked copy with [air_fx] contrails=0 vapour=0 in ~/bsp_ci/agents/claude2_newmis3/pkg_<name>;
# without NM3_PKG the copy made before (pkg = L20.10), else ~/bsp_kit/builds/current. Game data NM3_GAME (default ~/bsp_ci/game_data_b2010, read only;
# B20.11 and later: ~/bsp_ci/game_data_b2011u) + RUN/ov.tar (this layer's newmis files of a stage) in the save overlay; the
# mission's script gets RUN/tail.lua (NMA auto-play, tools/newmis/flight_tail.py) appended. Private Xvfb (display 200 and up), off screen, audio dummy, nice 10,
# one game at a time on the card, game clock x SPEED (test key speed=). The flight ends 30 s after the script prints "NEWMIS <ID> won|lost", or at PLAY_S of game time.
# NM3_DRY=1: everything but the game's start (package gate, overlay, script with tail) -> "NM3 <ID> DRY ok". ID GATE: the package gate only.
# Output: RUN/boot.txt, RUN/run/engine.log, RUN/summary.txt (the NEWMIS / NMA lines + one verdict line "NM3 <ID> ...").
[ "$(hostname)" = pctest ] || { echo "NM3 REFUSED: this is $(hostname): the flights run on pctest only (big is the owner's play machine)"; exit 2; }
ID=${1:?id}; RUN=${2:?run folder}; P=${3:-1560}; SP=${4:-3}; W=1280; H=720
B=$HOME/bsp_ci/agents/claude2_newmis3; O=$RUN; G=${NM3_GAME:-$HOME/bsp_ci/game_data_b2010}; G=${G/#\~/$HOME}; SRC=${NM3_PKG:-}; SRC=${SRC/#\~/$HOME}   # B2011 data needs the B20.11 exe (inputs.lua): L20.10 STOPs at boot on it
PK=${NM3_PKGDIR:-$B/pkg${SRC:+_$(basename "$SRC")}}; [ -n "$SRC" ] || SRC=$HOME/bsp_kit/builds/current
[ -d "$G/scripts" ] || { echo "NM3 $ID INFRA no game data $G"; exit 2; }
[ "$(df --output=avail -BG $HOME | tail -1 | tr -dc 0-9)" -ge 15 ] || { echo "NM3 $ID INFRA less than 15 GB free on $HOME"; exit 2; }
if [ -n "${NM3_PKG:-}" ] && [ -z "${NM3_PKGDIR:-}" ] && [ -d "$PK" ]; then   # the source package was built again under the same name: the copy is made again
  [ "$(sha256sum < "$SRC/MANIFEST.tsv")" = "$(cat "$PK.src" 2>/dev/null)" ] || rm -rf "${PK:?}"
fi
if [ ! -x $PK/bsp.sh ]; then
  R=$(readlink -f "$SRC"); [ -x "$R/bsp.sh" ] || { echo "NM3 $ID INFRA no package $SRC on pctest (NM3_PKG=<folder>, see fly/pc_prep.sh)"; exit 2; }
  mkdir -p $B; rm -rf "${PK:?}.part"; cp -al $R $PK.part || cp -a $R $PK.part || exit 2
  rm -f $PK.part/game/bsp_ultra.ini; sed '/^\[air_fx\]/,/^\[/{s/^contrails=.*/contrails=0/;s/^vapour=.*/vapour=0/}' $R/game/bsp_ultra.ini > $PK.part/game/bsp_ultra.ini
  # the self-test compares every file with MANIFEST.tsv: the changed ini gets its own hash in a NEW manifest file (the hard-linked one is the
  # installed package's; smoke flight 23.12: "FAIL game/bsp_ultra.ini: content differs from the manifest")
  H=$(sha256sum $PK.part/game/bsp_ultra.ini | cut -c1-64); Z=$(stat -c %s $PK.part/game/bsp_ultra.ini)
  awk -F'\t' -v OFS='\t' -v h=$H -v z=$Z '$1 == "game/bsp_ultra.ini" {$2 = z; $3 = h} {print}' $R/MANIFEST.tsv > $PK.part/MANIFEST.new && rm -f $PK.part/MANIFEST.tsv && mv $PK.part/MANIFEST.new $PK.part/MANIFEST.tsv
  sha256sum < $R/MANIFEST.tsv > $PK.src; mv $PK.part $PK
fi
# gate (23.12): the package must pass its own self-test, else bsp.sh stops before the game and the flight says only "no start line"
SELF=$($PK/bsp.sh --selftest 2>&1 | tail -1); case "$SELF" in *"SELFTEST PASS"*) ;; *) echo "NM3 $ID INFRA package self-test: $SELF ($(XDG_DATA_HOME=/nonexistent $PK/bsp.sh --selftest 2>&1 | grep -m1 '^FAIL'))"; exit 2;; esac
[ "$ID" = GATE ] && { echo "NM3 GATE ok: $SELF"; exit 0; }
if [ -z "${NM3_JUDGE_ONLY:-}" ]; then   # NM3_JUDGE_ONLY=1: judge the logs already in RUN (test_fly.sh plants)
cd $O || exit 2; rm -rf save run state shots; mkdir -p shots save/user_folders/csidl_5/Battlestations-Pacific
tar xf ov.tar -C save || exit 2; rm -f ov.tar
L=${NM3_LUA:+save/$NM3_LUA}; [ -n "$L" ] || L=$(ls save/scripts/missions/newmis/*.lua | while read f; do grep -l "NEWMIS $ID start" "$f"; done | head -1)   # NM3_LUA: a stock script (experiments)
[ -n "$L" ] || { echo "NM3 $ID INFRA no script with 'NEWMIS $ID start' in ov.tar"; exit 2; }
cat tail.lua >> "$L"
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H > save/user_folders/csidl_5/Battlestations-Pacific/options.txt
if [ -n "${NM3_DRY:-}" ]; then
  tail -c 400 "$L" | grep -qF "$(tail -n 1 tail.lua)" || { echo "NM3 $ID DRY FAIL: the script does not end with the tail"; exit 1; }
  echo "NM3 $ID DRY ok: $PK, data $G, $(find save -type f | wc -l) overlay files, script $L $(wc -l < "$L") lines with the tail, game not started"; exit 0
fi
for i in $(seq 90); do pgrep -x bsp_native > /dev/null || break; [ $i = 1 ] && echo "waiting: another bsp_native runs on this machine"; [ $i = 90 ] && { echo "NM3 $ID INFRA pctest busy for 15 min (another bsp_native)"; exit 2; }; sleep 10; done
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
S=$(( P / SP + 400 ))
env BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json \
  G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=$O/state BSP_RUN_DIR=$O/run BSP_SAVE_DIR=$O/save \
  BSP_D3D9_EXTRA="shot_clock=${SHOT_CLOCK:-120}\nshot_dir=$O/shots" G64_LIMIT=$S G64_ARGS="skipLogos skipTitle" \
  G64_TEST="mission=$ID;play=$P;end=1;speed=$SP" \
  setsid taskset -c ${NM3_CPUS:-0-$(($(nproc) - 1))} nice -n 10 timeout -k 30 $((S + 300)) xvfb-run -a -n 200 -s "-screen 0 ${W}x${H}x24" $PK/bsp.sh > $O/boot.txt 2>&1 &
GP=$!; echo $GP > $O/pid.txt; END=""
while kill -0 $GP 2>/dev/null; do
  sleep 10
  if [ -z "$END" ] && grep -aqE "NEWMIS $ID (won|lost)" $O/run/engine.log $O/run/guest64.log $O/boot.txt 2>/dev/null; then END=$(date +%s); fi
  if [ -n "$END" ] && [ $(( $(date +%s) - END )) -ge 30 ]; then kill -TERM -- -$GP 2>/dev/null; sleep 15; kill -KILL -- -$GP 2>/dev/null; break; fi
done
wait $GP 2>/dev/null; RC=$?
else cd $O || exit 2; RC=0; fi
LG=$(cat $O/run/engine.log $O/run/guest64.log $O/boot.txt 2>/dev/null)
{ echo "$ID exit $RC shots $(ls $O/shots 2>/dev/null | wc -l) on $(hostname)"
  echo "$LG" | grep -aE 'MISSION (start|loaded|RESULT|played)|STOP|guest fault|QUIT: code' | cut -c1-200 | tail -6
  echo "$LG" | grep -aiE 'lua error|LUA ERR|NMA ERROR|attempt to (call|index|compare|perform)' | sort -u | head -5 | cut -c1-300
  echo "$LG" | grep -a "NEWMIS $ID\|NMA " | sed 's/.*\(NEWMIS\|NMA\)/\1/' | awk '!s[$0]++' | tail -80
} > $O/summary.txt
st=$(echo "$LG" | grep -ac "NEWMIS $ID start"); won=$(echo "$LG" | grep -a "NEWMIS $ID won" | head -1 | sed 's/.*NEWMIS/NEWMIS/' | cut -c1-120)
lost=$(echo "$LG" | grep -a "NEWMIS $ID lost" | head -1 | sed 's/.*NEWMIS/NEWMIS/' | cut -c1-120)
# Lua errors count only up to the mission's end line: after a win the way through the debriefing back to the menu (game state 13 -> 5) STOPs
# with "attempt to index a nil value" in this package for every mission started by the test driver, the stock IJN11 too (experiments XDEB_A
# round-1 WW2SAVO / XDEB_B IJN11, 23.12) - not the mission's fault; it is reported on its own line ("after the end").
ERR='lua error|LUA ERR|NMA ERROR|attempt to (call|index|compare|perform)'
PRE=$(for f in $O/run/engine.log $O/run/guest64.log $O/boot.txt; do [ -f $f ] && awk -v id="NEWMIS $ID (won|lost)" '$0 ~ id {exit} {print}' $f; done)
le=$(echo "$PRE" | grep -aciE "$ERR"); post=$(echo "$LG" | grep -aciE "$ERR"); post=$((post - le))
[ "$post" -gt 0 ] && echo "after the end: $post Lua error lines (debriefing STOP of the test-driver path, see XDEB): $(echo "$LG" | grep -a -m1 'STOP:' | sed 's/.*STOP/STOP/' | cut -c1-100)" >> $O/summary.txt
tw=$(echo "$won" | grep -o 't=[0-9]*' | head -1 | cut -c3-); last=$(echo "$LG" | grep -a "NMA t " | tail -1 | sed 's/.*NMA /NMA /')
w=""; [ "${st:-0}" -ge 1 ] || w="$w no start line;"; [ "${le:-1}" = 0 ] || w="$w $le Lua errors;"; [ -n "$won" ] || w="$w not won (${lost:-no end});"
[ -z "$won" ] || [ -z "$tw" ] || [ "$tw" -le 1500 ] || w="$w won only at t=$tw s (> 25 min);"
echo "NM3 $ID $([ -z "$w" ] && echo PASS || echo FAIL) |${w:- $won} | last: $last" | tee -a $O/summary.txt
