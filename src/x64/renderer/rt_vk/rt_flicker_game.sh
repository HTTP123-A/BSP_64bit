#!/bin/bash
# rt_flicker_game.sh - the in-game flicker gate of ray-traced shadows on pctest (RTX 2080 Ti, Linux), hidden (private Xvfb), audio off, nice 10.
# Still ships + still script camera (tools/texmip/flicker_scene.py, branch shimmer), one run per variant at 1280x720, a burst of every frame of
# mission seconds 24..28, flicker_frames.py's numbers per box, then rt_flicker_judge.py: every RT level must stay within the run noise of RT off.
#   main PC (Git Bash):  bash rt_flicker_game.sh go SCENE NAME [VARIANT...]     SCENE ww2 | modern; NAME = results folder; default variants
#                        base_1 base_2 base_3 rt_1 rtq1_1 rtq2_1. Stages, starts it detached on pctest, polls, copies tables / logs / one frame a run
#                        to $RF_OUT/NAME (default out/rt_flicker/NAME). env RF_PKG = package on pctest (default ~/bsp_release_test/L20.11b;
#                        rt_lane_pctest.sh build makes one of this tree), RF_OPT = more [v] options for the RT variants (",rt_bias=40"), RF_INI = more
#                        [d3d9] keys for every variant ("less_ab=1000000": less_draws off, all four shadow cascades drawn every frame).
#   on pctest:           bash rt_flicker_game.sh run SCENE NAME VARIANT...   |   judge SCENE NAME
#   variants (suffix _N repeats): base (rt=0) | rt (rt=1, menu Low) | rtq1 (Medium) | rtq2 (High)
# Verdict lines: "RT FLICKER GAME PASS|FAIL ...", "RT FLICKER GAME PLANT CAUGHT|MISSED" (rt_flicker_judge.py; exit 0 only for PASS + CAUGHT).
# The shimmer tools are called from this tree's tools/texmip when it has them (after the merge), else from RF_TEXMIP (default the shimmer worktree).
H="$(cd "$(dirname "$0")" && pwd)"; W='bsp_ci/agents/rtlow/fly'
MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; J="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" 2>/dev/null | cut -d= -f2)"   # jump host: pctest is reached through it only
scene() { case $1 in   # classes + camera of flicker_scene.py; boxes = pixels at 1280x720 (ships at rest; rock = the static noise floor)
  ww2) CL="23,39,15,814"; CAM=""; BOXES="isub=955,580,1280,680 hospital=420,290,780,378 rock=820,255,1270,305";;
  modern) CL="992,982,1012,969,974"; CAM="--gap 160 --dist 520"; BOXES="kirov=0,259,370,355 kongo=490,285,783,373 burke=595,365,966,445 typhoon=775,470,1280,650 rock=760,262,1151,305";;
  *) echo "scene ww2 | modern"; exit 2;; esac; }
pc() { ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=30 $J "ssh -o BatchMode=yes pctest $(printf %q "$1")"; }
case "$1" in
go)
  S=$2; N=${3:?name}; shift 3; scene $S; V=${*:-base_1 base_2 base_3 rt_1 rtq1_1 rtq2_1}; R="$(cd "$H/../../../.." && pwd)"
  TM="$R/tools/texmip"; [ -f "$TM/flicker_scene.py" ] || TM="${RF_TEXMIP:-/c/BSP/w/shimmer/tools/texmip}"; [ -f "$TM/flicker_scene.py" ] || { echo "RT FLICKER INFRA: no flicker_scene.py ($TM)"; exit 2; }
  O="${RF_OUT:-$R/out/rt_flicker}/$N"; mkdir -p "$O"; T=$(mktemp -d); mkdir -p $T/s
  python -B "$TM/flicker_scene.py" "$(cygpath -w $T/s)\\$S.lua" $CL $CAM > /dev/null || exit 2
  cp "$TM/flicker_frames.py" "$H/rt_flicker_game.sh" "$H/rt_flicker_judge.py" $T/s/; sed -i 's/\r$//' $T/s/*.sh $T/s/*.py
  tar -C $T/s -cz . | ssh -o BatchMode=yes $J "ssh -o BatchMode=yes pctest 'mkdir -p ~/$W && tar -C ~/$W -xz'" || exit 2; rm -rf $T
  pc "{ cd ~/$W && mkdir -p $N && rm -f $N/DONE && RF_PKG='$RF_PKG' RF_OPT='$RF_OPT' RF_INI='$RF_INI' setsid bash rt_flicker_game.sh run $S $N $V > $N/run.txt 2>&1; echo done > $N/DONE; } < /dev/null > /dev/null 2>&1 &" || exit 2
  [ -n "$RF_NOWAIT" ] && { echo "started $N on pctest (poll ~/$W/$N/run.txt)"; exit 0; }
  while ! pc "test -f ~/$W/$N/DONE"; do sleep 20; done
  exec bash "$0" fetch $S $N;;
fetch)
  N=$3; R="$(cd "$H/../../../.." && pwd)"; O="${RF_OUT:-$R/out/rt_flicker}/$N"; mkdir -p "$O"
  pc "cd ~/$W/$N && tar -cz --exclude=shots --exclude=save --exclude=state --exclude=run ." | tar -C "$O" -xz; pc "cat ~/$W/$N/run.txt" | tee "$O/run.txt"
  grep -q "RT FLICKER GAME PASS" "$O/run.txt" && grep -q "PLANT CAUGHT" "$O/run.txt";;
run)
  S=$2; N=$3; shift 3; scene $S; B=$HOME/$W; P=${RF_PKG:-$HOME/bsp_release_test/L20.11b}; P=${P/#\~/$HOME}
  # game_data_b2011's unitlib.lua stops L20.11b at boot now and then (lua64: attempt to index / call ...; fixed in code by f28f97867): b2011u
  G=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b2011u}; cd $B || exit 2
  [ $(df --output=avail -BG ~ | tail -1 | tr -dc 0-9) -ge 45 ] || { echo "RT FLICKER INFRA: under 45 GB free"; exit 2; }
  # the renderer options of bsp.sh's release line, as flicker_linux.sh (owner's: aniso 16, msaa 4, thin AA 2, sun post)
  OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,ocean_v5_region=1,ocean_v5_shore=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1,thin=2,post_sun=1"
  echo "package $P: $(grep -h renderer_id $P/BUILD.txt) game $G"
  for v in "$@"; do
    case ${v%%_*} in base) X="";; rt) X=",rt=1$RF_OPT";; rtq1) X=",rt=1,rt_q=1$RF_OPT";; rtq2) X=",rt=1,rt_q=2$RF_OPT";; *) echo "unknown variant $v"; continue;; esac
    for i in $(seq 90); do pgrep -x bsp_native > /dev/null || break; [ $i = 1 ] && echo "waiting: another bsp_native runs on this machine"; sleep 10; done   # one game on the GPU at a time
   for try in 1 2 3; do   # a game that does not reach the scene is started again (each such start is printed: it is a fault of its own, not a flicker result)
    D=$B/$N/$v; rm -rf $D; mkdir -p $D/shots $D/save/scripts/missions/traininggrounds; cp $S.lua $D/save/scripts/missions/traininggrounds/community_allied.lua
    printf '[d3d9]\nrenderer=2\noffscreen=1\nsync=0\nmsaa=4\nanalysis=%s\noptions=%s\nburst_clock=24\nburst_secs=4\nburst_every=1\nshot_dir=%s\n' "$P/game/analysis" "$OPT$X" "$D/shots" > $D/d3d9.ini; [ -n "$RF_INI" ] && echo "$RF_INI" | tr ' ' '\n' >> $D/d3d9.ini
    env -u DISPLAY -u WAYLAND_DISPLAY BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 \
      XDG_DATA_HOME=$D/state BSP_RUN_DIR=$D/run BSP_SAVE_DIR=$D/save G64_D3D9_INI=$D/d3d9.ini G64_ARGS="skipLogos skipTitle" G64_TEST="mission=TRN9;play=45;end=1" G64_LIMIT=600 \
      nice -n 10 timeout 700 xvfb-run -a -n 200 -s "-screen 0 1280x720x24" $P/bsp.sh > $D/boot.txt 2>&1
    rc=$?; F=$(ls $D/shots/frame_*.png 2>/dev/null | wc -l)
    [ $F -ge 3 ] && break; echo "$v start $try: rc $rc, no burst: $(grep -ahE 'STOP|Lua error|guest fault|INFRA' $D/boot.txt | tail -1 | cut -c1-160)"; cp $D/boot.txt $B/$N/${v}_failed$try.txt
   done
    grep -ahE "RT (shadows|unavailable|on|CPU|geometry|RACE|23)|RT:|rt=off|renderer frame|gpuprof" $D/run/*.log 2>/dev/null | cut -c1-600 > $D/rt_lines.txt
    A=(); for b in $BOXES; do A+=(--box $b); done
    for try in 1 2; do PYTHONPATH=/usr/lib/python3/dist-packages $HOME/bsp_ci/venv/bin/python3 -B flicker_frames.py $D/shots "${A[@]}" --json $D/flicker.json > $D/flicker.txt 2>&1 && break
      echo "$v measure $try failed: $(tail -1 $D/flicker.txt | cut -c1-120)"   # 23.12: one PNG of 101 "broken data stream" (this machine corrupts memory now and then)
      for f in $D/shots/frame_*.png; do PYTHONPATH=/usr/lib/python3/dist-packages python3 -c 'import sys; from PIL import Image; Image.open(sys.argv[1]).load()' $f 2>/dev/null || { echo "$v unreadable, burst cut there: $(basename $f)"; mkdir -p $D/cut; k=; for g in $(ls $D/shots/frame_*.png | sort -V); do [ $g = $f ] && k=1; [ -n "$k" ] && mv $g $D/cut/; done; break; }; done; done
    f1=$(ls $D/shots/frame_*.png 2>/dev/null | sort -V | head -1); [ -n "$f1" ] && cp $f1 $D/first.png
    # bursts are ~0.3 GB: only the first base run's stays (the plant is made from it)
    [ "$v" = "$(echo "$@" | tr ' ' '\n' | grep -m1 '^base')" ] || [ -n "$RF_KEEP" ] || rm -rf $D/shots $D/cut
    echo "$v rc $rc frames $F scene lines $(grep -hac FLICKERSCENE $D/run/guest64.log 2>/dev/null) rt: $(grep -c . $D/rt_lines.txt) lines, shaders missing $(grep -h 'SHADER CACHE MISS' $D/run/bsp_r4lib.log 2>/dev/null | grep -vc 'compile failed')"
  done
  bash rt_flicker_game.sh judge $S $N;;
judge)
  S=$2; N=$3; scene $S; cd $HOME/$W || exit 2
  PYTHONPATH=/usr/lib/python3/dist-packages $HOME/bsp_ci/venv/bin/python3 -B rt_flicker_judge.py $N;;
*) sed -n 2,15p "$0"; exit 2;;
esac
