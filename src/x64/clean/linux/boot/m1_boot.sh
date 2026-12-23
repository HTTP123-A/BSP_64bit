#!/bin/bash
# the lane's own replace.ini ($L/replace.ini, the tree's config/game one; linux_rows) when present, else linux_p's
# m1_boot.sh - on big, in x64/ of the lane (run through m1_run.sh): one hidden boot of bsp_boot_rows (no window: SDL offscreen; no sound: dummy driver,
# live.ini sound/window 0), game folder G64_BASE (ext4 copy), writes into a fresh overlay; prints the M1 lines. Args: [seconds] [extra env words]
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; S=${1:-60}; shift
mkdir -p runr/clean && cd runr && cp $([ -f $L/replace.ini ] && echo $L || echo $HOME/bsp_ci/agents/linux_p)/replace.ini clean/replace.ini && cp ../PATCHES.tsv . && rm -rf overlay && mkdir -p overlay
# a profile as after a first start (no options.txt: the game asks a 0 x 0 device): windowed 1280x720, no sound
P=overlay/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > $P/options.txt
env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=offscreen G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$L/bsp_ultra.ini G64_BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20} G64_OVERLAY=$PWD/overlay \
    G64_ARGS="skipLogos skipTitle" G64_FILE_LOG=1 G64_IMPORT_ORDER=${M1_ORDER:-1} G64_LIMIT=$S "$@" nice -n 10 timeout $((S + 60)) ../bsp_boot_rows > boot.txt 2>&1; echo "exit $?"
echo "imports called: $(grep -c 'IMPORT ORDER' boot.txt)"; grep -E 'MARK|STOP|unhandled|guest fault|QUIT: code|ring: |Present|files: |d3d9: frame' boot.txt | cut -c1-220 | tail -25
grep 'IMPORT ORDER' boot.txt | tail -4 | cut -c1-160
f=$(grep -m1 'd3d9: frame 1,' boot.txt | grep -o '^\[ *[0-9.]*' | tr -d '[ '); [ -n "$f" ] && echo "boot: first present at $(awk -v s=$f 'BEGIN{printf "%d", s*1000}') ms" || echo "boot: no present"
echo "imports: $(grep -c 'IMPORT ORDER' boot.txt) called, $(grep -c 'import without shim' boot.txt) open"
# M1 check: PASS = a first present and no import without a shim. M1_PLANT=1: the same boot with one import the boot calls left open (G64_UNBIND):
# it must stop at that import and reach no present (CAUGHT)
if grep -q 'd3d9: frame 1,' boot.txt && ! grep -q 'import without shim' boot.txt; then echo 'M1 PASS'; else echo 'M1 FAIL'; fi
if [ -n "$M1_PLANT" ]; then
  env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=offscreen G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$L/bsp_ultra.ini G64_BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20} G64_OVERLAY=$PWD/overlay \
      G64_ARGS="skipLogos skipTitle" G64_UNBIND=kernel32!queryperformancefrequency G64_LIMIT=30 nice -n 10 timeout 90 ../bsp_boot_rows > plant.txt 2>&1
  grep -q 'import without shim: kernel32!queryperformancefrequency' plant.txt && ! grep -q 'd3d9: frame 1,' plant.txt && echo 'M1 PLANT CAUGHT (kernel32!queryperformancefrequency left open: stop named, no present)' || echo 'M1 PLANT MISSED'
fi
# sound-off check (sound=0 = FMOD without output): PASS = the event project loaded, N >= 1 event groups loaded with no error, no guest fault.
# SOUND_PLANT=1: the old sound=0 refusal of the project (G64_PLANT_FMOD_NOPROJECT): no group may load, or the run faults (CAUGHT)
ng=$(grep -c 'loadEventData ok' boot.txt); nb=$(grep -c 'loadEventData error' boot.txt)
if grep -q 'FMOD events .*: [0-9]* events' boot.txt && [ "$ng" -ge 1 ] && [ "$nb" = 0 ] && ! grep -q 'guest fault' boot.txt; then echo "SOUND OFF PASS ($ng event groups loaded, 0 errors, no fault)"; else echo "SOUND OFF FAIL ($ng groups ok, $nb errors)"; fi
if [ -n "$SOUND_PLANT" ]; then
  env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=offscreen G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$L/bsp_ultra.ini G64_BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20} G64_OVERLAY=$PWD/overlay \
      G64_ARGS="skipLogos skipTitle" G64_PLANT_FMOD_NOPROJECT=1 G64_LIMIT=$S nice -n 10 timeout $((S + 60)) ../bsp_boot_rows > splant.txt 2>&1
  if grep -q 'loadEventData ok' splant.txt && ! grep -q 'guest fault' splant.txt; then echo 'SOUND PLANT MISSED'; else echo "SOUND PLANT CAUGHT (project refused: $(grep -c 'loadEventData ok' splant.txt) groups, $(grep -c 'guest fault' splant.txt) faults)"; fi
fi
