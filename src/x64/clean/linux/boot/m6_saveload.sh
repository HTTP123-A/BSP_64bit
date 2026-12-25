#!/bin/bash
# m6_saveload.sh - linux_m5 (plan M6) on big in x64/ (through m1_run.sh, LB_NAME=lxm5, M1_EXTRA=test): save in a mission, quit, boot again, load. All runs hidden, audio off.
#   A: JM05 (campaign, planes in the air; Enter at mission clock 76 and 79 s after the intro film, G64_TEST_ENTER) with the Windows CHECKPOINT flight's Lua tail (m6_tail.lua): checkpoint 1 saved at mission clock 45 s and read back; 70 s, quit, exit.
#   B: a NEW process on A's profile (overlay kept), JM05 with resume=1 (the menu's "continue from checkpoint" Yes): the script loads the checkpoint; 40 s, quit.
#   M6_PLANT=1: C = B on A's profile with the save files' last byte flipped (block adler32), D = B on a fresh profile (no checkpoint): both must FAIL (CAUGHT).
# Result: runs6/{a,b,c,d}_boot.txt, saves_a/ (A's profile), m6_check.py verdict.
[ -f "$(dirname "$0")/play_guard.sh" ] && { . "$(dirname "$0")/play_guard.sh" || exit 75; }   # 23.12: no hidden run while the owner plays on big (play_guard.sh; a host without the guard: go)
H=$PWD/clean/linux/boot; BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20}; R=runs6; M=${M6_MISSION:-JM05}
rm -rf $R; mkdir -p $R/user
export M5_ARGS=${M6_ARGS:-skipLogos}   # NOT skipTitle: the game's press-start screen (PressStartScreen_ApplySignIn 0x67CC60) loads the profile and makes
# BSP_Chk_Save (Checkpoints::refresh 0x4374F0); with skipTitle Save/LoadCheckpoint fail in Lua ("attempt to index a nil value"), on Windows too
export G64_TEST_ENTER=${M6_ENTER:-76,79}   # JM05: the mission script starts after its 74 s intro film; Enter as the Windows CHECKPOINT flight presses it
J=$(cd $BASE && find . -ipath './scripts/missions/cotp-ijn/prcpijn/jm05.lua' | head -1); [ -n "$J" ] || { echo "M6 INFRA: no jm05.lua in $BASE"; exit 2; }
mkdir -p "$R/user/$(dirname "$J")"; cat "$BASE/$J" $H/m6_tail.lua > "$R/user/$J"; echo "test script $J + m6_tail.lua"
one() { local tag=$1; shift; M5_CHECK=0 M5_TAIL=${M6_TAIL:-12} M5_USER=$PWD/$R/user "$@"; cp $R/boot.txt $R/${tag}_boot.txt; grep -a 'lua: CKPT\|checkpoint probe\|MISSION resume' $R/${tag}_boot.txt | cut -c1-240; }
P5=overlay/user_folders/csidl_5/Battlestations-Pacific
echo "== A: save"; one a bash $H/m5_mission.sh $R $M ${M6_PLAY_A:-110} 600
rm -rf $R/saves_a; cp -r $R/$P5 $R/saves_a; (cd $R/saves_a && find . -type f -exec sha256sum {} + | sort -k2) > $R/a_files.txt; cat $R/a_files.txt
echo "== B: new process, load"; KEEP=1 one b bash $H/m5_mission.sh $R $M ${M6_PLAY_B:-100} 600 resume=1
(cd $R/$P5 && find . -type f -exec sha256sum {} + | sort -k2) > $R/b_files.txt
python3 $H/m6_check.py $R/a_boot.txt $R/b_boot.txt $R/saves_a; rc=$?
if [ -n "${M6_PLANT:-}" ]; then
  echo "== C (plant): A's profile with every save file's last byte flipped"
  rm -rf $R/$P5; cp -r $R/saves_a $R/$P5
  for f in $(cd $R/$P5 && find . -type f | grep -vi '\.txt$\|\.json$'); do python3 -c "import sys;p=sys.argv[1];b=bytearray(open(p,'rb').read());b[-1]^=1;open(p,'wb').write(b)" $R/$P5/$f; echo "flipped $f"; done
  KEEP=1 one c bash $H/m5_mission.sh $R $M ${M6_PLAY_B:-100} 600 resume=1
  python3 $H/m6_check.py $R/a_boot.txt $R/c_boot.txt $R/saves_a > $R/c_verdict.txt; c=$?
  echo "== D (plant): fresh profile, resume=1"
  one d bash $H/m5_mission.sh $R $M ${M6_PLAY_B:-100} 600 resume=1
  python3 $H/m6_check.py $R/a_boot.txt $R/d_boot.txt $R/saves_a > $R/d_verdict.txt; d=$?
  echo "C: $(cat $R/c_verdict.txt | tail -1 | cut -c1-200)"; echo "D: $(cat $R/d_verdict.txt | tail -1 | cut -c1-200)"
  [ $c != 0 ] && [ $d != 0 ] && echo "M6 PLANT CAUGHT (corrupt save and missing save both fail)" || echo "M6 PLANT MISSED (corrupt $c, missing $d)"
fi
exit $rc
