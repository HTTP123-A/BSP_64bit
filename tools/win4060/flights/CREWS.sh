#!/bin/bash
# CREWS.sh PACKAGE_DIR [MACHINE=lenovo] [RUN]  - deck crew and AA crews in peace and at battle stations ([crew], own/ships/deck_crew.cpp, gun_crew.h), USN13 Truk.
#   PACKAGE_DIR = a package with the release data overlay in BSP64/user. The copy (CREW_COPY, default out/package_test/crew_pkg_<RUN>) gets usn_13_truk.lua =
#   the package's (else the game's) + crews_tail.lua and bin/boot/bsp_user.ini crew.deck=2; CREW_KV="sec.key=v .." = more ini keys (a plant: CREW_KV=crew.gun_crews=0
#   must FAIL), CREW_RES=1920x1080, CREW_CLOCK = mission s between pictures, CREW_WAIT = real s of flight.
#   Nothing is deleted here: a RUN whose copy or result exists is refused, the caller removes the copy after the verdict.
#   PASS = crew_judge.py: 0 ships at battle stations in peace, then the alarm, the gun crews fill up, three destroyed mounts lose their men, stand down, no fault,
#   no Lua error. Pictures in out/w4060/CREW_<RUN>/shots: the same cameras before and after the alarm (lines "CRW view").
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-lenovo}; RUN=${3:-RUN}; O=out/package_test; mkdir -p $O out/w4060
H=tools/win4060; FD=$H/flights; N=CREW_$RUN; T=${CREW_COPY:-$O/crew_pkg_$RUN}
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/usn/usn_13_truk.lua; INI=${CREW_SETINI:-D:/BSP_work/b209/flights/tools/setini.py}
python -B $FD/crew_judge.py --plant > /dev/null || { echo "CREWS INFRA the judge fails its own plants"; exit 2; }
for d in "$T" "out/w4060/$N"; do [ -e "$d" ] && { echo "CREWS INFRA $d exists: take another RUN name or remove it"; exit 2; }; done
cp -r "$PK" "$T" || exit 2; chmod -R u+w "$T"; L=$T/BSP64/user/$S; mkdir -p "$(dirname "$L")" "$T/BSP64/bin/boot"; [ -f "$L" ] || cp "$GAME/$S" "$L" || exit 2
{ echo; cat $FD/crews_tail.lua; } >> "$L"; U=$T/BSP64/bin/boot/bsp_user.ini; [ -f "$U" ] || : > "$U"; python -B "$INI" "$U" crew.deck=2 ${CREW_KV:-} || exit 2
echo "crews $(cat "$L" "$U" | sha256sum | cut -c1-16)" >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:${CREW_WAIT:-600};end"
W4060_SPEED=${W4060_SPEED:-1} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-3600} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} \
  W4060_HR_ARGS="-Shots 999999999 -ShotClock ${CREW_CLOCK:-2} -Res ${CREW_RES:-1920x1080}" bash $H/w4060_run.sh $N "$T" USN13 700 "$STEPS" 1500 > $O/r_$N.txt 2>&1
D=out/w4060/$N; V=$(tail -n1 $O/r_$N.txt | cut -c1-220)
grep -ah "CRW " $D/engine.log 2>/dev/null | cut -c25-260; grep -ah "deck_crew:" $D/guest64.log 2>/dev/null | cut -c1-230 | grep -v "fire teams: class\|post figure "
echo "runner: $V"; case "$V" in *"mission start=1 loaded=1"*) ;; *) echo "CREWS INFRA the mission did not run | $V"; exit 2;; esac
python -B $FD/crew_judge.py $D; R=$?; echo "pictures $D/shots, package copy $T"; exit $R
}
main "$@"
