#!/bin/bash
# CHECKPOINT.sh PACKAGE_DIR [MACHINE=win4060]  - mission checkpoint save and read-back, then RESTART MISSION, in a campaign mission with planes in the air (JM05 Port Moresby / Coral Sea).
#   The test package gets scripts/missions/COTP-IJN/PRCPIJN/jm05.lua = the game's own jm05.lua + tools/win4060/flights/checkpoint_tail.lua (package only, no game data change):
#   checkpoint 1 is saved as soon as the mission thinks (luaCheckpoint), 15 s later LoadCheckpoint() reads it back and is compared with what was saved; planes are listed before and after.
#   Then pause > RESTART MISSION > YES, the mission runs again and does the same. PASS = two saves, two read-backs "same as saved true", two loads of the mission, 0 Lua errors, runner verdict not FAIL (K3 lines are reported, not judged here).
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights; N=CKPT_${3:-RUN}; T=$O/ckpt_pkg_${3:-RUN}
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/COTP-IJN/PRCPIJN/jm05.lua
rm -rf "$G/${T:?}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user/$(dirname $S)"; cat "$GAME/$S" $FD/checkpoint_tail.lua > "$T/BSP64/user/$S"; echo "ckpt $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"   # the test script is part of the package hash (the machine reuses an unpacked package of the same hash)
at() { python -c "import sys; print('at:%.4f:%.4f;w:0.6' % (int(sys.argv[1]) / 620, int(sys.argv[2]) / 465))" $1 $2; }   # x,y of a 620x465 picture (4:3) -> menu units, the same place at every resolution
[ -n "$BSP_TESTDLL" ] || bash $H/build_testdll.sh --if-old >/dev/null 2>&1 || { echo "CHECKPOINT FAIL $(basename "$PK") | build of the test dll failed"; return 1; }   # at: needs its gui=1
SP=${W4060_SPEED:-1}; sc() { python -c "import math,sys;print(math.ceil(float(sys.argv[1])/float(sys.argv[2]))+(0 if float(sys.argv[2])==1 else int(sys.argv[3])))" $1 $SP $2; }   # W4060_SPEED=2: mission waits shrink with the game clock
PLAY="w:$(sc 75 5);key:13;w:3;key:13;w:$(sc 45 8)"                                                    # intro, start message, 45 s of mission (save and read back at once)
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;$PLAY;key:27;w:3;$(at 310 246);click:150;w:3;$(at 250 311);click:150;w:20;$PLAY;end"
rm -rf "out/w4060/${N:?}"; W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 5" bash $H/w4060_run.sh $N "$T" JM05 900 "$STEPS" 1500 > $O/r_$N.txt 2>&1
E=out/w4060/$N/engine.log; V=$(tail -n1 $O/r_$N.txt | cut -c1-160)
sv=$(grep -ac "CKPT saved true" $E); rb=$(grep -ac "same as saved true" $E); ld=$(sed -n "s/.*loaded=\([0-9]*\).*/\1/p" $O/r_$N.txt | tail -1); ld=${ld:-0}; le=$(grep -aci "lua error\|LUA ERR\|CKPT.*FAILED\|CKPT.*ERROR" $E)
grep -a "CKPT" $E | cut -c25-260
w=""; [ "$sv" -ge 2 ] || w="$w saves $sv/2;"; [ "$rb" -ge 2 ] || w="$w read-backs $rb/2;"; [ "$ld" -ge 2 ] || w="$w mission loads $ld/2;"; [ "$le" = 0 ] || w="$w $le Lua errors;"
case "$V" in *PASS*) ;; *"mission start=1 loaded="*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac   # no mission result is normal here (restart, quit by end); K3 lines are reported, not judged
echo "CHECKPOINT $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") |${w:- saves 2, read-backs 2, loads 2, 0 Lua errors}"; rm -rf "$G/${T:?}"
}
main "$@"
