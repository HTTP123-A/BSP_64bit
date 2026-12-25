#!/bin/bash
# PLAYER_QUIT.sh PACKAGE_DIR [MACHINE=lg]  (ONLY="quit apply mission close": only these)  - the game ended by the PLAYER, not by the runner's stop event (25.12: "call of 00BF5B81" at the quit and
#   "call of 00C2B50F" at Apply reached the owner: every flight ended with the stop event, which leaves out WinMain's return and the atexit functions, and none had pressed Accept).
#   quit    main menu > QUIT > YES            apply   Options: Accept on Game, Audio and Video, then QUIT > YES
#   mission Training > first range, half a minute, pause menu > EXIT GAME > YES
#   close   the window's close button in the main menu: NO, once more: YES
# By keys only: a list does not go round, so many Up / Down reach its first / last row. PASS: exit code 0 without our stop event, "QUIT: code 0" by the game itself, no STOP / fault line, every stop of
# the way out closed in time (player_check.py --windows). Pictures: out/w4060/PQ_<what>/shots. One line "PLAYER_QUIT PASS|FAIL package ...". The same paths on Linux, and 30 more: tools/linuxfly/player.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-lg}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060
[ -n "$BSP_TESTDLL" ] || bash $H/build_testdll.sh --if-old >/dev/null 2>&1 || { echo "PLAYER_QUIT FAIL $(basename "$PK") | build of the test dll failed"; return 1; }
export W4060_MACHINE=$M BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000}
n() { local s=""; for _ in $(seq "$1"); do s="$s$2;w:0.35;"; done; printf %s "$s"; }
top=$(n 12 key:38); bottom=$(n 12 key:40); d=$(n 1 key:40); yes="w:3;key:37;w:1;key:13;w:60"
BEGIN="until:profile: screen open:300;w:2;key:13;until:signed in as:30;w:14;key:13;w:9;"
QUIT="$bottom""key:13;$yes"
APPLY="$top$d$d""key:13;w:5;"                                               # OPTIONS
APPLY="$APPLY$top""key:13;w:4;$top$d$d""key:39;w:1;key:13;w:6;"             # Game: subtitles, ACCEPT (Enter on any row)
APPLY="$APPLY$top$d""key:13;w:4;$top""key:37;w:1;key:13;w:6;"               # Audio: volume, ACCEPT
APPLY="$APPLY$top$d$d""key:13;w:4;$top$(n 11 key:40)key:39;w:1;key:13;w:10;"   # Video: motion blur, ACCEPT
APPLY="$APPLY""key:27;w:4;$QUIT"
MISSION="$top""key:13;w:7;$top$(n 5 key:40)key:13;w:7;$top""key:13;w:4;key:13;until:MISSION loaded:240;$(for _ in 1 2 3 4 5 6; do printf 'w:5;key:13;'; done)w:30;key:27;w:3;$bottom""key:13;$yes"
CLOSE="close;w:3;key:39;w:1;key:13;w:5;close;$yes"
ONLY=${ONLY:-quit apply mission close}; R=()
fly() { case " $ONLY " in *" $1 "*) ;; *) return;; esac; rm -rf "$G/out/w4060/PQ_${1:?}"; R+=("out/w4060/PQ_$1")
  W4060_HR_ARGS="-Shots 999999999 -ShotClock 20 -D3d9Extra 'shot_every=60'" bash $H/w4060_run.sh PQ_$1 "$PK" NONE 60 "$BEGIN$2" ${3:-420} > $O/r_pq_$1.txt 2>&1; }
fly quit "$QUIT"; fly apply "$APPLY"; fly mission "$MISSION" 900; fly close "$CLOSE"
python -B tools/linuxfly/player/player_check.py --windows "$PK" "${R[@]}"
}
main "$@"; exit $?
