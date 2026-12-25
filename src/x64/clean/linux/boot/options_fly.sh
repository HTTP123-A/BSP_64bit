#!/bin/bash
# options_fly.sh PKG OUT [WIN_ROWS] - linuxopts 23.12 (pctest; hidden as l2011_checks.sh: the package through its bsp.sh only, private Xvfb 1280x720,
# the NVIDIA card off screen, SDL audio dummy, live window/films/sound 0, nice 10, game data read only): the Options pages on Linux.
#   run 1: options_input.txt (title, main menu > OPTIONS, Graphics with two arrow clicks, Sea and weather, Realism, Game with the Performance Overlay row
#          flipped twice, Graphics again), G64_ROWS_LIST=OUT/opts/rows_list.txt (clean/replace.cpp: every row that runs), a picture every second
#   run 2: a short start of the same run folder: bsp.sh must hand the [render] keys of run/boot/bsp_user.ini to the renderer (options= of run/d3d9.ini)
# One line "OPTS PASS|FAIL ...". PASS needs: the three pages built ("video_page: page 8|9|10 built"), their rows by name (Muzzle blast, Flags, Upscaler,
# Anti-aliasing, Ray traced shadows, Graphics card, Sea shader, Night lights, Deck crew), "video caps: ... Vulkan", the options rows on in rows_list
# (005F54F0 BuildMainList, 005F7C40 ActivateListRow, 005F58F0 BuildGamePage, 005F42D0 AdjustFocusedValue), no guest fault / STOP. Reported, not
# gating (they hang on click positions): bsp_user.ini written by the arrows, perf_option lines, run 2's options. WIN_ROWS (logs\rows_list.txt of a
# Windows flight of the same train): rows_parity.py WIN LIN, its last line is part of the PASS.
P=${1:?package}; O=${2:?out}; WR=$3; H="$(cd "$(dirname "$0")" && pwd)"; G=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b2011}; mkdir -p $O
export BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY G64_TEST
O=$(cd "$O" && pwd) || exit 2; d=$O/opts; rm -rf "$d"; mkdir -p $d/run/boot $d/save/user_folders/csidl_5/Battlestations-Pacific $d/shots
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > $d/save/user_folders/csidl_5/Battlestations-Pacific/options.txt
t0=$(date +%s)
env XDG_DATA_HOME=$d/state BSP_RUN_DIR=$d/run BSP_SAVE_DIR=$d/save G64_LIMIT=300 G64_ARGS="skipLogos" G64_INPUT=$H/options_input.txt G64_ROWS_LIST=$d/rows_list.txt \
    BSP_D3D9_EXTRA="shot_every=60\nshot_dir=$d/shots" nice -n 10 timeout 600 xvfb-run -a -s "-screen 0 1280x720x24" $P/bsp.sh > $d/out.txt 2>&1; rc=$?
L="$d/out.txt $d/run"
g() { grep -rah "$@" $L 2>/dev/null; }
V=PASS; why=""
PAGES=0; for p in 8 9 10; do g -q "video_page: page $p built" && PAGES=$((PAGES + 1)); done; [ $PAGES = 3 ] || { V=FAIL; why="$why pages $PAGES/3;"; }
ROWS=$(g -E 'video_page: page [0-9]+ rows:' | sed 's/.*rows: //' | tr '\n' '|')
MISSING=""; for n in "Muzzle blast" "Flags" "Upscaler" "Anti-aliasing" "Ray traced shadows" "Graphics card" "Sea shader" "Night lights" "Deck crew"; do
  case "$ROWS" in *"$n"*) ;; *) MISSING="$MISSING${MISSING:+, }$n";; esac; done
[ -z "$MISSING" ] || { V=FAIL; why="$why rows missing: $MISSING;"; }
CAPS=$(g -m1 'video caps:' | sed 's/.*video caps: //' | cut -c1-140); case "$CAPS" in *Vulkan*) ;; *) V=FAIL; why="$why no Vulkan caps line;";; esac
RL=0; for a in 005F54F0 005F7C40 005F58F0 005F42D0; do grep -q "^$a " $d/rows_list.txt 2>/dev/null && RL=$((RL + 1)); done; [ $RL = 4 ] || { V=FAIL; why="$why options rows on $RL/4;"; }
ON=$(g -m1 -oE 'clean C\+\+: [0-9]+ functions on, [0-9]+ off, [0-9]+ refused')
FAULT=$(g -m1 -E 'guest fault|STOP:|found problems' | cut -c1-160); [ -z "$FAULT" ] || { V=FAIL; why="$why FAULT $FAULT;"; }
PERF=$(g -c 'perf_option: Options > Game > Performance Overlay' | paste -sd+ | bc); PSH=$(g -m1 -oE 'event (shared with the renderer|local \(no renderer here\))')
UI=$d/run/boot/bsp_user.ini; UIW=$(g -E 'video_page: [a-z_]+ -> ' | grep -vc 'NOT written')
PAR=""; if [ -n "$WR" ]; then PAR=$(python3 $H/rows_parity.py "$WR" $d/rows_list.txt 2>&1 | tail -1); case "$PAR" in "ROWS PARITY SAME"*) ;; *) V=FAIL; why="$why parity: $PAR;";; esac; fi
# run 2: bsp.sh's d3d9.ini of a new start carries the menu's [render] keys
UOPT=""; R2=""
if [ -s $UI ]; then
  UOPT=$(sed -n '/^\[render\]/I,/^\[/{s/\r$//;/^\[/d;/^[;#]/d;s/[[:space:]]//g;/^[^,]*=[^,]*$/p}' $UI | paste -sd, -)
  env XDG_DATA_HOME=$d/state BSP_RUN_DIR=$d/run BSP_SAVE_DIR=$d/save G64_LIMIT=20 G64_ARGS="skipLogos" nice -n 10 timeout 120 xvfb-run -a -s "-screen 0 1280x720x24" $P/bsp.sh > $d/out2.txt 2>&1
  OPTL=$(sed -n 's/^options=//p' $d/run/d3d9.ini); R2="options carry the menu keys"; for kv in $(echo "$UOPT" | tr , ' '); do case ",$OPTL," in *",$kv,"*) ;; *) R2="options LACK $kv";; esac; done
fi
echo "OPTS $V${why:+ (${why%;} )} pages $PAGES/3, rows by name ${MISSING:+missing $MISSING}${MISSING:-ok}, caps: ${CAPS:-none}; options rows on $RL/4 (${ON:-no clean C++ line})${PAR:+; parity: $PAR}; bsp_user.ini $([ -s $UI ] && echo "written ($UIW arrow lines; [render] ${UOPT:-none}; run 2: ${R2:-not run})" || echo "not written ($UIW arrow lines: the arrow clicks missed? see shots)"); perf overlay flips ${PERF:-0} (${PSH:-no event line}); shots $(ls $d/shots 2>/dev/null | wc -l); $(( $(date +%s) - t0 )) s, exit $rc"
[ $V = PASS ]
