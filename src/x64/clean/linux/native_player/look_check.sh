#!/bin/bash
# look_check.sh - the mouse look (look_watch.py) on two monitors, private Xvfb of 2000 x 1152 with miniwm.py; ends with "LOOK_CHECK PASS|FAIL ...". A planted fault (L20.13d: NATIVE_INPUT_PLANT=pin) must fail.
#   look_check.sh window LOOK_TEST XRANDR_DIR OUT          a window of imports/linux/user_sdl alone, about 65 s; also usr::screenSizes() on a scaled monitor
#   look_check.sh game "COMMAND" XRANDR_DIR OUT LOG...     the game (rel_fly.sh look): COMMAND starts it, the look begins when a LOG has a mission clock above 0
# XRANDR_DIR holds the libXrandr.so.2 of two_monitors.c (gcc -shared -fPIC -w -o XRANDR_DIR/libXrandr.so.2 two_monitors.c)
H="$(cd "$(dirname "$0")" && pwd)"; K=$1 CMD=$2 XR=$3 O=$4; shift 4; mkdir -p "$O"; bad=""; export H CMD XR O SDL_VIDEODRIVER=x11 LOGS="$*"; unset DISPLAY WAYLAND_DISPLAY
one() {   # NAME PLANT SECONDS WATCH_ARGS
  export N=$1 P=$2 S=$3 WA=$4 K
  timeout -k 10 $((S + ${LOOK_WAIT:-30} + 60)) xvfb-run -a -n 200 -s "-screen 0 2000x1152x24" bash -c '
    python3 $H/miniwm.py > $O/$N.wm.txt 2>&1 & w=$!; sleep 1
    if [ $K = window ]; then NATIVE_INPUT_PLANT=$P LD_LIBRARY_PATH=$XR $CMD $((S + 13)) > $O/$N.txt 2>&1 & g=$!; sleep 1.5
    else for l in $LOGS; do rm -f $l; done; NATIVE_INPUT_PLANT=$P LD_LIBRARY_PATH=$XR $CMD > $O/$N.txt 2>&1 & g=$!
      for i in $(seq ${LOOK_WAIT:-240}); do grep -aqsE "mission clock ([1-9]|0\.[1-9])" $O/$N.txt $LOGS && break; kill -0 $g 2>/dev/null || break; sleep 1; done; fi
    python3 $H/look_watch.py --secs $S $WA > $O/$N.watch.txt 2>&1; [ $K = game ] && kill $g; wait $g; kill $w' > $O/$N.x.txt 2>&1
  tail -1 $O/$N.watch.txt; }
r=$(one real "" ${LOOK_SECS:-12} --away); case "$r" in "LOOK PASS"*) ;; *) bad="$bad look";; esac; echo "look: $r"
p=$(one plant pin ${LOOK_PLANT_SECS:-6} ""); case "$p" in "LOOK FAIL focus"*) ;; *) bad="$bad plant_missed";; esac; echo "plant pin: $p"
if [ $K = window ]; then k=$(one keylost keylost 1 --away); case "$k" in "LOOK FAIL"*" lostkey 1; "*) ;; *) bad="$bad keylost_missed";; esac; echo "plant keylost: $k"
  export TWO_SCALED=1 LOOK_SIZES="960x540 1280x720 1280x720"
  one sizes "" 1 --still > /dev/null; one sizes_plant sizes 1 --still > /dev/null; echo "sizes: $(grep -h '^SIZES\|^sizes' $O/sizes.txt | tr '\n' ' '); plant: $(grep -h '^SIZES\|^sizes' $O/sizes_plant.txt | tr '\n' ' ')"
  grep -q '^SIZES PASS' $O/sizes.txt || bad="$bad sizes"; grep -q '^SIZES FAIL' $O/sizes_plant.txt || bad="$bad sizes_plant"; fi
[ -z "$bad" ] && echo "LOOK_CHECK PASS ${r#LOOK PASS }; plant caught" || { echo "LOOK_CHECK FAIL$bad"; exit 1; }
