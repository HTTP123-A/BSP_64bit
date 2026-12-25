#!/bin/bash
# DDSHORE.sh PKG MACHINE RUN MISSION ENABLED [PLAY=900]  - one hidden flight of [ddshore]: do destroyers fire at guns on land?
#   MISSION PW04: scene and script come from this tree (ddshore_pw04.py; DDS_STAGE = a data stage; DDS_PREP=--buried = the fault of 24.12), the cruisers hold
#   fire, so all damage is the destroyers'. Any other mission (IJN29) is flown as it is. DDS_DATA = -Data folder on the machine.
# PASS (PW04): 4 or more of the 8 batteries damaged. With a package that has the tallies ("ddshore: t" lines) also shots > 0 for 4 or more targets.
# IJN29: PASS = shots > 0 at a target on land when one was in range. One flight proves nothing: 2-3 of each, ENABLED 0 and 1.
main() {
H=$(cd "$(dirname "$0")/.." && pwd); G=${G:-$(cd "$H/../.." && pwd -W 2>/dev/null || pwd)}; export G; cd "$G" || exit 2
PK=${1:?pkg}; M=${2:?machine}; RUN=${3:?run}; MI=${4:?mission}; EN=${5:?enabled}; PLAY=${6:-900}; SPEED=${W4060_SPEED:-2}
N=DDS_$RUN; T=${DDS_TMP:-D:/BSP_work/tmp}/dds_pkg_$RUN; O=out/package_test; mkdir -p "$O" out/w4060 "$(dirname "$T")"
STEPS=${DDS_STEPS:-"until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:400;w:$((PLAY / SPEED));end"}
[ -e "$T" ] && { echo "DDS $RUN: $T exists (another run?)"; exit 2; }
cp -r "$PK" "$T" || exit 2; trap 'rm -rf "${T:?}"' EXIT
python -B "$H/flights/ini_set.py" "$T/BSP64/bin/bsp_ultra.ini" ddshore.enabled=$EN ddshore.trace=1 || exit 2
[ "$MI" != PW04 ] || python -B "$H/flights/ddshore_pw04.py" "${DDS_STAGE:?a data stage}" "$T/BSP64/user" $DDS_PREP || exit 2
echo "ddshore enabled=$EN trace=1 user $(cd "$T/BSP64/user" && find . -type f -print0 | sort -z | xargs -0 sha256sum | sha256sum | cut -c1-16)" >> "$T/SHA256.txt"
W4060_SPEED=$SPEED W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} \
  W4060_HR_ARGS="-Shots 999999999 -ShotClock 30 ${DDS_DATA:+-Data '$DDS_DATA'}" bash "$H/w4060_run.sh" "$N" "$T" "$MI" "$PLAY" "$STEPS" $((PLAY + 900)) > "$O/r_$N.txt" 2>&1
python -B "$H/flights/ddshore_judge.py" "out/w4060/$N" "$MI"; RC=$?
echo "DDS $RUN $MI enabled=$EN | runner: $(tail -n1 "$O/r_$N.txt" | cut -c1-240)"; exit $RC
}
main "$@"
