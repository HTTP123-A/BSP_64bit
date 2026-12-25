#!/bin/bash
# ONLY="siege11 siege1 island" in the environment: only these battles (default these three). Also row3 / row4 = the first map of the 3rd / 4th skirmish
#   row (Competitive and Duel; the rows are Escort, Siege, Competitive, Duel, Island Capture; the line prints the mode the engine loaded, e.g. _scene1SiE).
# SIEGE_RES=1920x1080 in the environment: fly at this size, a wide one with the game's wide layout (hidden_run.ps1 -Wide 1), as on a wide monitor: LG / win4060 have a 1024x768 desktop
#   and show the 4:3 menu otherwise, the main PC has its monitor's shape.
# SIEGE_PLANT=counts: START is aimed by the fixed mouse counts used until 24.12; with SIEGE_RES=1920x1080 the line must be FAIL "the menu never started the battle".
# JUDGE_ONLY=1 in the environment: no flight, judge the files that are there.
# SIEGE_REL.sh PACKAGE_DIR [PLAY_S=370] [MACHINES="lg win4060"]  - fixed part of every release: skirmish battles with AI commanders, started through the menu as a player does.
#   Siege map 11 (Midway Islands, scene11), Siege map 1 (Dreadnought, scene1), Island Capture (first map). Each is a game start of its own, so one crash does not hide the others.
#   PASS needs: the game ended by itself with exit 0, no STOP / fault in guest64.log, no Lua error in engine.log, the right scene was loaded and the mission clock reached 3/4 of PLAY_S (wall-time wait, slow machines tick slower).
#   One summary line: "SIEGE_REL PASS|FAIL package ...". Results: out/w4060/SREL_<what>. The three flights are spread over the machines given.
#   Why: B10.104b died 3 s after the start of Siege map 11 (coord.cpp called the exe address 00A371A0); no flight of a release had ever started an AI commander battle.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; PLAY=${2:-370}; MA=(${3:-lg win4060}); O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights
# the test module of this tree, built when it is missing or old: the step over: needs its gui=1 (once here, the flights run side by side)
[ -n "$BSP_TESTDLL" ] || [ "$JUDGE_ONLY" = 1 ] || bash $H/build_testdll.sh --if-old >/dev/null 2>&1 || { echo "SIEGE_REL FAIL $(basename "$PK") | build of the test dll failed: bash $H/build_testdll.sh"; return 1; }
export BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000}
d="key:40;w:0.5;"; r="key:39;w:0.7;"
# 23.12 (B20.11b siege 3/3 FAIL, IJN_SeaTraining loaded): the Single Player list has 8 rows since the side campaign pages (Japanese, United States,
# Side Japan & Axis, Side Allies, Post-war, Training, Challenges, Skirmish): SKIRMISH is 7 Down from the top, 5 Down opened TRAINING
BEGIN="until:profile: screen open:300;w:2;key:13;until:signed in as:30;w:14;key:13;w:9;key:13;w:8;$d$d$d$d$d$d$d""w:0.5;key:13;w:7;"     # main menu, SINGLE PLAYER, SKIRMISH
# 24.12 (B20.11c siege11 on the main PC): fixed mouse counts from the left edge missed START in the wide layout; over: steers onto the widget itself (hidden_run.ps1)
START="over:Left2_pc_FrameBox:60;w:0.4;click:150;w:45;key:13;w:$PLAY;end"
E="move:-5000:-5000;w:0.3"; [ "$SIEGE_PLANT" = counts ] && START="$E;move:300:300;w:0.3;move:-230:130;w:0.4;${START#*;w:0.4;}"   # START: click START, load, any key, battle
MAP11="key:39;w:1;key:13;w:3;key:38;w:1;$r$r$r$r$r$r$r$r$r""w:1;key:13;w:3;key:37;w:1;"
ONLY=${ONLY:-siege11 siege1 island}; export ONLY; WIDE=""; [ -n "$SIEGE_RES" ] && [ $((${SIEGE_RES%x*} * 3)) -gt $((${SIEGE_RES#*x} * 4)) ] && WIDE=" -Wide 1"
fly() { # name machine steps
 case " $ONLY " in *" $1 "*) ;; *) return;; esac
 rm -rf "$G/out/w4060/SREL_${1:?}"; local lim=$((PLAY + 360)); W4060_MACHINE=$2 W4060_HR_ARGS="-Shots 999999999 -ShotClock 20 -D3d9Extra 'shot_every=1800'${SIEGE_RES:+ -Res $SIEGE_RES}$WIDE" bash $H/w4060_run.sh SREL_$1 "$PK" NONE 60 "$3" $lim > $O/r_srel_$1.txt 2>&1
 # no battle loaded and no fault: a key was lost in the menu (slow start, 21/12 on the LG). Fly once more; a real menu fault fails twice.
 # 23.12: another scene loaded (a menu row moved) is no lost key: flying again would fail the same way
 if [ -z "$4" ] && [ -z "$SIEGE_PLANT" ] && ! grep -aq "Loading scene " out/w4060/SREL_$1/engine.log && ! grep -aqE "STOP:|guest fault" out/w4060/SREL_$1/guest64.log; then fly "$1" "$2" "$3" again; fi; }
S11="$BEGIN${d}key:13;w:9;$MAP11$START"; S1="$BEGIN${d}key:13;w:9;$START"; IC="$BEGIN$d$d$d${d}key:13;w:9;$START"
R3="$BEGIN$d${d}key:13;w:9;$START"; R4="$BEGIN$d$d${d}key:13;w:9;$START"
if [ "$JUDGE_ONLY" = 1 ]; then :; elif [ ${#MA[@]} -gt 1 ]; then ( fly siege11 ${MA[0]} "$S11" ) & ( fly siege1 ${MA[1]} "$S1"; fly island ${MA[1]} "$IC"; fly row3 ${MA[1]} "$R3"; fly row4 ${MA[1]} "$R4" ) & wait
else fly siege11 ${MA[0]} "$S11"; fly siege1 ${MA[0]} "$S1"; fly island ${MA[0]} "$IC"; fly row3 ${MA[0]} "$R3"; fly row4 ${MA[0]} "$R4"; fi
python -B $FD/siege_judge.py "$PK" $PLAY   # any Lua error fails the battle (24.12, siege11)
}
main "$@"; exit $?   # one line: bash has read it before main starts, a script saved during a flight changes nothing
