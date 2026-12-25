#!/bin/bash
# SEARCHLIGHT.sh PACKAGE_DIR [MACHINE=win4060] [RUN] [PLAY_S=165]  - the owner's searchlight beam of 24.12 (IJN11, Zao at night: "foggy, hides the ships in
#   front, square blocks"). The test package gets the package's own ijn_11_operation_to.lua + tools/win4060/flights/searchlight_tail.lua: a lamp ship lights
#   an enemy cruiser 1,000 m ahead, three fixed poses of 30 s from mission clock 45 on (along the beam, from the side, at the target), then the player's
#   ship (key O = the player's own lamp). Hidden, 1920x1080, one picture every SLT_SHOT_CLOCK (30) s of mission clock
#   (60 90 120 150 = one per pose + the player's ship: TRAIN.md rule 16, only the needed pictures come back), [v] night_probe=1, GPU time per group.
# Verdict: light records reached the renderer and passes were drawn (that one of them is the BEAM: the pictures against SLT_OFF), 0 Lua errors (SLT ERROR / lua error), no guest fault, the runner's verdict, and
#   tools/win4060/flights/searchlight_judge.py on the pictures (contrast of the ship in the beam, steps along the cone border). SLT_EXPECT_OLD=1 = the
#   plant: the package of train 3 with the old additive beam, there the picture judge must FAIL. SLT_REJUDGE=1 = no flight, judge RUN's results again.
#   SLT_PRESTAGE=script TEST_PACKAGE MACHINE: the test package is made without the big data, this script completes it on the machine from a staged one.
# SLT_INI="section.key=value ..." = settings of the test package's bsp_ultra.ini; SLT_KEYS="k=v ..." = more renderer [v] keys (bin/boot/bsp_user.ini).
# Tools: SLT_TOOLS (default tools/win4060 of this tree; a tree with the slots branch flies MACHINE=win4060_2). Results: $G/out/w4060/SLT_<RUN>/
#   (G = the folder for results and test packages, default this tree). Never on the main PC. The lock of the machine is waited for, never taken over.
main() {
HERE=$(cd "$(dirname "$0")" && (pwd -W 2>/dev/null || pwd)); TREE=$(cd "$HERE/../../.." && (pwd -W 2>/dev/null || pwd)); export G=${G:-$TREE}
PK=${1:?package dir}; M=${2:-win4060}; N=SLT_${3:-RUN}; PLAY=${4:-165}; H=${SLT_TOOLS:-$TREE/tools/win4060}; O=$G/out/package_test; T=$O/slt_pkg_${3:-RUN}
[ "$M" = main ] && { echo "SEARCHLIGHT REFUSED: never on the main PC"; exit 2; }
mkdir -p "$O" "$G/out/w4060"; S=user/scripts/missions/ijn/ijn_11_operation_to.lua
[ -f "$PK/BSP64/$S" ] && SRC="$PK/BSP64/$S" || SRC="${BSP_GAME:-C:/BSP/BSP_Source/out/game}/${S#user/}"
[ -f "$SRC" ] || { echo "SEARCHLIGHT INFRA: no $SRC"; exit 2; }
D=$G/out/w4060/$N
if [ "${SLT_REJUDGE:-0}" = 0 ]; then
# the test package: hard links to the package (same disk; else a copy); the changed files are removed first and written new, never through a link
rm -rf "${T:?}"
if [ -n "${SLT_PRESTAGE:-}" ]; then   # lean: exe, inis and scripts only; SLT_PRESTAGE completes it on the machine from the staged base package (a copy of 1.4 GB took > 15 min on a busy disk)
  python -B - "$PK" "$T" <<'PY' || exit 2
import glob, os, shutil, sys
s, t = sys.argv[1:3]; b = s + '/BSP64/'; L = lambda p: '\\\\?\\' + os.path.abspath(p) if os.name == 'nt' else p
f = [b + 'Battlestations Pacific x64.exe', b + 'boot.ini', b + 'bin/build.txt'] + glob.glob(b + 'bin/*.ini') + [os.path.join(r, x) for r, _, n in os.walk(b + 'user/scripts') for x in n]
for p in f:
    q = t + '/' + os.path.relpath(p, s); os.makedirs(L(os.path.dirname(q)), exist_ok=True)
    try: os.link(L(p), L(q))
    except OSError: shutil.copyfile(L(p), L(q))
print('lean test package: %d files' % len(f))
PY
else cp -al "$PK" "$T" 2>/dev/null || { rm -rf "${T:?}"; cp -r "$PK" "$T"; } || exit 2; fi
fresh() { mkdir -p "$(dirname "$1")"; cat > "$1.new" && rm -f "$1" && mv "$1.new" "$1"; }
cat "$SRC" "$HERE/searchlight_tail.lua" | fresh "$T/BSP64/$S"
{ printf '[render]\r\n'; for kv in night_probe=1 ${SLT_KEYS:-}; do printf '%s\r\n' "$kv"; done; } | fresh "$T/BSP64/bin/boot/bsp_user.ini"
if [ -n "${SLT_INI:-}" ]; then cat "$PK/BSP64/bin/bsp_ultra.ini" | fresh "$T/BSP64/bin/bsp_ultra.ini"; python -B "$HERE/ini_set.py" "$T/BSP64/bin/bsp_ultra.ini" $SLT_INI || exit 2; fi
{ cat "$PK/SHA256.txt" 2>/dev/null; echo "slt $(sha256sum < "$T/BSP64/$S" | cut -c1-16) ${SLT_INI:-} ${SLT_KEYS:-}"; } | fresh "$T/SHA256.txt"
[ -z "${SLT_PRESTAGE:-}" ] || bash "$SLT_PRESTAGE" "$T" "$M" || { echo "SEARCHLIGHT INFRA: prestage failed"; exit 2; }   # a lean package must never be sent as it is
ROOT=$(sed -n "s/^M_ROOT='\([^']*\)'.*/\1/p" "$H/machines/$M.env"); OWN=${SLT_OWN_AT:-140}
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:$OWN;key:79;w:$((PLAY > OWN ? PLAY - OWN : 1));end"
HR="-Res 1920x1080 -Shots 999999999 -ShotClock ${SLT_SHOT_CLOCK:-30}"; [ "${SLT_GPU:-1}" = 1 ] && HR="$HR -D3d9Extra 'gpu_file=$ROOT\\runs\\$N\\BSP64\\logs\\gpu.csv;gpu_clock=50;gpu_until=130'"
rm -rf "${D:?}"
W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$TREE/out/testdll/bsp_test.dll} W4060_HR_ARGS="$HR" bash "$H/w4060_run.sh" $N "$T" IJN11 $((PLAY + 60)) "$STEPS" $((PLAY + 700)) > "$O/r_$N.txt" 2>&1
fi
V=$(tail -n1 "$O/r_$N.txt" | cut -c1-260); cat "$D"/*.log "$D/out.txt" 2>/dev/null > "$D/all_logs.txt"   # out.txt = the renderer's own lines
A=$D/all_logs.txt
grep -ah "SLT " "$A" 2>/dev/null | cut -c1-200 | sort -u | head -40; grep -ah "night light" "$A" 2>/dev/null | cut -c1-240 | sort -u | head -20
w=""; inf=""; n() { grep -aci "$1" "$A" 2>/dev/null; }
[ -s "$A" ] || inf="$inf no logs;"
np=$(grep -aoE 'night lights: [0-9]+ records .*passes drawn.*' "$A" 2>/dev/null | tail -1 | tr -d '\r'); nd=$(echo "$np" | sed -n 's/.*, \([0-9]*\) passes drawn.*/\1/p')
if [ "${SLT_NOJUDGE:-0}" = 1 ]; then [ "${nd:-0}" = 0 ] || w="$w the reference without lights drew $nd passes;"
else [ "${nd:-0}" -ge 1 ] || w="$w no night light pass drawn;"; case "$np" in *"(0 bad)"*) ;; *) w="$w bad light records;";; esac
  [ -n "${SLT_OFF:-}" ] || inf="$inf no SLT_OFF: the logs do not tell a beam from a flare, only the picture against the flight without lights does;"; fi
[ "$(n 'SLT pose along.*camera true')" -ge 1 ] 2>/dev/null || w="$w the camera pose was not taken;"
le=$(n 'lua error\|LUA ERR\|SLT ERROR'); gf=$(n 'guest fault'); [ "${le:-0}" = 0 ] || w="$w $le Lua errors;"; [ "${gf:-0}" = 0 ] || w="$w $gf guest faults;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
# the picture judge (searchlight_judge.py) on pose 1 (down the beam, clock 60 s) and pose 3 (the lit ship, 120 s): boxes over the ship's hull
# and over plain beam beside it, ring 1 further left than in SEARCHLIGHT_LINUX.sh: the ship is drawn wider here (same scene, 1920x1080). SLT_OFF = results of the same flight with SLT_KEYS="night_lights=0": the view without a beam.
[ "${SLT_NOJUDGE:-0}" = 1 ] && jp="" || jp=1   # SLT_NOJUDGE=1: the flight without a beam (night_lights=0) is only the reference
pj=""; bad=0; jn=0; : > "$D/judge.txt"
for q in "along:6[01]?:${SLT_SHIP1:-880,540,1060,568}:${SLT_RING1:-700,520,780,580}" "target:12[01]?:${SLT_SHIP3:-740,560,1260,670}:${SLT_RING3:-700,725,1300,785}"; do [ -n "$jp" ] || break; IFS=: read -r pn clk box ring <<< "$q"
  pic=$(ls "$D"/shots/*clock$clk.png 2>/dev/null | head -1); [ -n "$pic" ] || { inf="$inf $pn: no picture at clock $clk;"; continue; }
  off=""; [ -z "${SLT_OFF:-}" ] || off=$(ls "$SLT_OFF"/shots/*clock$clk.png 2>/dev/null | head -1); [ -z "${SLT_OFF:-}" ] || [ -n "$off" ] || { inf="$inf $pn: no picture in $SLT_OFF;"; continue; }
  r=$(python -B "$HERE/searchlight_judge.py" "$pic" --ship $box --ring $ring $([ "$pn" = along ] && echo "--edge ${SLT_EDGE:-820,590,1120,710}") ${off:+--off "$off"} 2>&1); rc=$?
  [ $rc = 0 ] || bad=$((bad + 1)); jn=$((jn + 1)); echo "$pn: $(basename "$pic") $(echo "$r" | tail -1)" >> "$D/judge.txt"; done
pj=$(tr '\n' ' ' < "$D/judge.txt" | cut -c1-600)
if [ -z "$jp" ]; then pj="pictures not judged"; elif [ "${SLT_EXPECT_OLD:-0}" = 1 ]; then [ $jn -gt 0 ] && [ $bad = $jn ] && pj="PLANT CAUGHT in $bad of $jn poses: $pj" || w="$w PLANT NOT CAUGHT in every pose ($bad of $jn);"
elif [ $bad != 0 ]; then w="$w picture judge failed in $bad of $jn poses;"; fi
gp=$(python -B - "$D" <<'PY'
import csv, glob, sys
f = glob.glob(sys.argv[1] + '/**/gpu.csv', recursive=True); s = {}
if f:
    for r in csv.DictReader(open(f[0], errors='replace')):
        try: s.setdefault(r['pass'] or '', []).append(float(r['gpu_ms']))
        except (TypeError, ValueError, KeyError): pass
print(' '.join('%s %.3f' % (k, sorted(v)[len(v) // 2]) for k, v in sorted((x for x in s.items() if x[0])) if k in ('post', 'total', 'misc')) or 'none')
PY
)
echo "SEARCHLIGHT $([ -n "$inf" ] && [ -z "$w" ] && echo INCONCLUSIVE || ([ -z "$w" ] && echo PASS || echo FAIL)) $(basename "$PK") [$M]${SLT_EXPECT_OLD:+ (plant: old beam expected)} |${inf:+ INFRA:$inf}${w:- $([ "${SLT_NOJUDGE:-0}" = 1 ] && echo "reference without lights: no pass drawn" || echo "light passes drawn"), 0 Lua errors, no fault} | $np | $pj | GPU ms (median) $gp | pictures $D/shots"; rm -rf "${T:?}"
}
main "$@"
