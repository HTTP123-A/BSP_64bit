#!/bin/bash
# CONTINUE.sh PACKAGE_DIR [MACHINE=win4060]  (ONLY="yes no": only these)  - "continue from the checkpoint?" the PLAYER's way (JM05), as P_CONTINUE / P_CONTINUE_NO of tools/linuxfly/player on Linux
#   Single Player > Japan & Axis > Invasion of Port Moresby > briefing ... difficulty > the mission saves its checkpoint 1 (continue_tail.lua) > pause > QUIT MISSION > YES. The game is then in the MAIN menu
#   (0x59054F), so the way to the mission is gone again; its row asks (0x599340). yes: the same stage, a unit that lives. no: the briefing, the mission from its beginning.
# PASS: checkpoint 1 saved by the mission's own rules; yes: "same stage as saved true", "lives true", one beginning; no: two beginnings, no load; no STOP / fault line. Pictures: out/w4060/CONT_<what>/shots
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; O=out/package_test; mkdir -p $O out/w4060; H=${W4060_KIT:-tools/win4060}; P=tools/linuxfly/player
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/COTP-IJN/PRCPIJN/jm05.lua; T=${CONT_TMP:-$G/$O}/cont_pkg_$$; bad=0
[ -n "$BSP_TESTDLL" ] || bash tools/win4060/build_testdll.sh --if-old >/dev/null 2>&1 || { echo "CONTINUE FAIL $(basename "$PK") | build of the test dll failed"; return 1; }
export W4060_MACHINE=$M BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000}
rm -rf "${T:?}"; mkdir -p "$(dirname "$T")"; if [ -f tools/win4060/pkg_variant.py ]; then python -B tools/win4060/pkg_variant.py "$PK" "$T"; else cp -rl "$PK" "$T" 2>/dev/null || { rm -rf "${T:?}"; cp -r "$PK" "$T"; }; fi || return 2
mkdir -p "$T/BSP64/user/$(dirname $S)"; rm -f "$T/BSP64/user/$S"; cp "$T/SHA256.txt" "$T/SHA256.new"; rm -f "$T/SHA256.txt"; mv "$T/SHA256.new" "$T/SHA256.txt"   # the copy may be hard links: write no file in place
cat "$GAME/$S" $P/continue_tail.lua > "$T/BSP64/user/$S"; echo "cont $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"                             # the script is part of the package hash
n() { local s=""; for _ in $(seq "$1"); do s="$s$2;w:0.35;"; done; printf %s "$s"; }
BEGIN="until:profile: screen open:300;w:2;key:13;until:signed in as:30;w:14;key:13;w:9;"
PAGE="key:13;w:7;$(n 2 key:40)key:13;w:7;"                                                                          # Single Player, side missions Japan & Axis (these lists open at their first row)
UP="$(n ${ROWS_UP:-7} key:38)w:3;"                                                                                   # the missions open at the last one the profile played: the test profile's is row 17 (Solomons Skirmish), JM05 is row 10; once JM05 was played the page opens at it
ACCEPT="key:13;w:5;key:13;w:5;key:13;"                                                                               # from the objectives: units, difficulty, start (Enter = CONTINUE)
PLAY="w:75;key:13;w:3;key:13;"                                                                                    # the loading screen, its Enter, the start message
LEAVE="key:27;w:3;$(n 2 key:38)key:13;w:3;key:37;w:1;key:13;w:20;"                                                # pause: up from RESUME comes EXIT PROGRAM, then QUIT MISSION
FIRST="$BEGIN$PAGE$UP""key:13;w:6;key:13;w:5;$ACCEPT$PLAY""w:150;$LEAVE$PAGE$UP""w:3;key:13;w:4;"
fly() {   # NAME STEPS BEGINNINGS
  case " $ONLY " in *" $1 "*) ;; *) return;; esac; local r=out/w4060/CONT_$1 w="" k l; rm -rf "${r:?}"
  W4060_HR_ARGS="-Shots 999999999 -ShotClock 20 -D3d9Extra 'shot_every=150'" bash $H/w4060_run.sh CONT_$1 "$T" NONE 60 "$FIRST$2" 1500 > $O/r_CONT_$1.txt 2>&1
  l=$(cat $r/engine.log $r/guest64.log 2>/dev/null); has() { grep -aqF "$1" <<< "$l" || w="$w not in the log: $1;"; }
  has "CONT saved checkpoint 1"; k=$(grep -ac "CONT from the beginning" $r/engine.log); [ "${k:-0}" = "$3" ] || w="$w ${k:-0} beginnings, wanted $3;"
  if [ $1 = yes ]; then has "same stage as saved true"; has "lives true"; elif grep -aq "CONT loaded" <<< "$l"; then w="$w the checkpoint was loaded after NO;"; fi
  k=$(grep -a -m1 "STOP:\|guest fault\|effects outlive the mission" <<< "$l"); [ -z "$k" ] || w="$w $k;"
  grep -a "CONT " $r/engine.log 2>/dev/null | cut -c1-240; [ -z "$w" ] || bad=1; echo "CONTINUE $1 $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") on $M |$w"; }
ONLY=${ONLY:-yes no}
fly yes "key:37;w:1;key:13;$PLAY""w:40;end" 1
fly no "key:13;w:6;key:13;w:4;$ACCEPT$PLAY""w:120;end" 2
rm -rf "${T:?}"; return $bad
}
main "$@"; exit $?
