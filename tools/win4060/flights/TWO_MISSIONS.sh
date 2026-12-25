#!/bin/bash
# TWO_MISSIONS.sh PACKAGE_DIR [MACHINE=win4060]  (ONLY="prcp bsm restart": only these)  - two missions in one start of the game, ships burning at the change (TRAIN.md rule 19)
#   The owner's crash of 25.12 (BSM 6 won, then BSM 7): effects of ours outlived their mission and the job threads read them in the first frame of the next one. No flight saw it, each flew one mission.
#   prcp    PRCP06 > PRCP02 (the ships near the camera get fire hoses)     bsm     BSM06 > BSM07 (the owner's pair)
#   restart JM05: a checkpoint saved and read back, then pause > RESTART MISSION > YES, twice (the engine's clock runs on over a restart)
#   The package copy gets tools/linuxfly/player/fires_tail.lua behind the first mission's script. PASS: every mission loaded, "effects let go" at a mission end, no STOP / fault line and
#   no "effects outlive the mission" in guest64.log. The same on Linux, with more pairs: tools/linuxfly/player/player_fly.sh ... M_*.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; P=tools/linuxfly/player
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; ONLY=${ONLY:-prcp bsm restart}; bad=0; TMPD=${TWO_TMP:-$G/out/package_test}; mkdir -p "$TMPD"   # TWO_TMP: a folder on the package's drive (hard links)
[ -n "$BSP_TESTDLL" ] || bash $H/build_testdll.sh --if-old >/dev/null 2>&1 || { echo "TWO_MISSIONS FAIL $(basename "$PK") | build of the test dll failed"; return 1; }
export W4060_MACHINE=$M BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000}
at() { awk "BEGIN { printf \"at:%.3f:%.3f;w:0.6\", $1 / 620, $2 / 465 }"; }   # x,y of a 620x465 picture of the 4:3 menu; the runner steers by the game's own pointer
fly() {   # NAME SCRIPT MISSIONS LOADS STEPS MORE_TAIL SECONDS   (SECONDS of the mission, then the test ends it: a list goes on with the next one)
  case " $ONLY " in *" $1 "*) ;; *) return;; esac
  local n=TWO_$1 t=$TMPD/two_pkg_$1_$$ s=scripts/missions/$2 v l w="" k
  rm -rf "${t:?}" "out/w4060/${n:?}"
  if [ -f $H/pkg_variant.py ]; then python -B $H/pkg_variant.py "$PK" "$t"; else cp -r "$PK" "$t"; fi || { bad=1; echo "TWO_MISSIONS $1 FAIL | no copy of the package"; return; }
  mkdir -p "$t/BSP64/user/$(dirname "$s")"; rm -f "$t/BSP64/user/$s"; cp "$t/SHA256.txt" "$t/SHA256.new"; rm -f "$t/SHA256.txt"; mv "$t/SHA256.new" "$t/SHA256.txt"   # the copy may be hard links: write no file in place
  cat "$GAME/$s" ${6:-} $P/fires_tail.lua > "$t/BSP64/user/$s"; echo "two $(sha256sum < "$t/BSP64/user/$s" | cut -c1-16)" >> "$t/SHA256.txt"   # the script is part of the package hash
  W4060_HR_ARGS="-Shots 999999999 -ShotClock 30" bash $H/w4060_run.sh $n "$t" "$3" "$7" "$5" 1500 > $O/r_$n.txt 2>&1
  l=out/w4060/$n/guest64.log; v=$(tail -n1 $O/r_$n.txt | cut -c1-120)
  [ -s $l ] || w="no guest64.log ($v);"
  k=$(grep -ac "MISSION loaded" $l 2>/dev/null); [ "${k:-0}" -ge "$4" ] || w="$w missions loaded ${k:-0}/$4;"
  k=$(grep -ac "effects let go" $l 2>/dev/null); [ "${k:-0}" -ge 1 ] || w="$w no effect was alive at a mission end: the flight proves nothing;"
  k=$(grep -a -m1 "STOP:\|guest fault\|effects outlive the mission" $l 2>/dev/null); [ -z "$k" ] || w="$w $k;"
  [ -z "$w" ] || bad=1
  echo "TWO_MISSIONS $1 $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") | $w"; rm -rf "${t:?}"; }
BEGIN="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION loaded:240"
LIST="$BEGIN;until:MISSION back at the menu:400;w:150;end"   # until: looks at the whole log, so a second "MISSION loaded" cannot be waited for: 150 s cover the load and the first minute (loads are counted below)
PLAY="w:75;key:13;w:3;key:13;w:20"; RESTART="key:27;w:3;$(at 310 246);click:150;w:3;$(at 250 311);click:150;w:20"
fly prcp COTP-USN/PRCPUS/prcpus_engano.lua PRCP06,PRCP02 2 "$LIST" "" 90
fly bsm bsm/bsm_06_holding_lombok.lua BSM06,BSM07 2 "$LIST" "" 90
fly restart COTP-IJN/PRCPIJN/jm05.lua JM05 3 "$BEGIN;$PLAY;$RESTART;$PLAY;$RESTART;$PLAY;end" $H/flights/checkpoint_tail.lua 1200
return $bad
}
main "$@"; exit $?
