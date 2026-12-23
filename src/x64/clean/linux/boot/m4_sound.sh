#!/bin/bash
# m4_sound.sh - plan M4 headless on big in x64/ (through m1_run.sh, M1_EXTRA="d3d9 test"): a mission with SOUND ON and no sound card - the game's
# options SoundEnabled 1, live sound=2 (imports/imp_fmod.cpp: the 64-bit mixer runs and mixes in real time on its own thread, no audio device is
# opened at all; SDL audio is the dummy driver as well), null renderer, SDL offscreen: nothing is heard, nothing is shown.
# The mixer's meter ("sound meter: ... rms, peak, hash, event starts, channels") every 5 s, the input script's meter (shells) every second -> m4_check.py.
#   m4_sound.sh RUN [MISSION] [PLAY_S]      M4_PLANT=1: every event bank (.fsb) refused (G64_PLANT_FMOD_NOBANKS); M4_PLANT=limiter: the master
#   limiter off (G64_SOUND_LIMITER=0): the check must FAIL (CAUGHT). Also: m4_limiter_test.cpp (the limiter alone, bit-for-bit below full scale)
R=${1:?run}; M=${2:-IJN11}; P=${3:-120}; X=$PWD
rm -rf $R/overlay; P5=$R/overlay/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > $P5/options.txt
KEEP=1 M5_CHECK=0 M5_TAIL=3 M5_ENV="G64_LIVE_sound=2 G64_RENDERER=0 G64_INPUT=$X/clean/linux/boot/m4_meter.txt $([ "$M4_PLANT" = limiter ] && echo G64_SOUND_LIMITER=0 || { [ -n "$M4_PLANT" ] && echo G64_PLANT_FMOD_NOBANKS=1; })" bash clean/linux/boot/m5_mission.sh $R $M $P $((P + 240))
grep -a "sound: mixer\|sound meter" $R/boot.txt | cut -c19-200 | awk 'NR<=2 || NR%4==0' | head -12
python3 clean/linux/boot/m4_check.py $R/boot.txt ${M4_PLANT:+--expect-fail}
