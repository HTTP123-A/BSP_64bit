#!/bin/bash
# fly.sh KIND(ag|arr) MACHINE RUN  - CARRIERPROOF hidden flights of the B20.11 package (C:\BSP\g2d_wt\out\package\B20.11 + data B2011 overlay) in JM07.
#   ag : [airgroup] test_actions=30:2,100:3,115:20,140:11 (setup preset 2; in battle, nothing launched yet, preset 3 -> free slots change -> rearm;
#        launch all while they rearm -> held "rearm m:ss" -> airborne; save as preset 1) + the panel layout + camera over the decks (ag_cam_tail.lua)
#   arr: arr_flaps_tail.lua (launch, take-off camera, a dive bomber on a target, everyone lands, camera behind the stern)
# Package copy on D:\BSP_work\carrierproof\pkg_<RUN>; results moved to D:\BSP_work\carrierproof\runs\<NAME>.
export TMPDIR=/d/BSP_work/tmp; G=${CP_G:-$(cd "$(dirname "$0")/../../../.." && (pwd -W 2>/dev/null || pwd))}; export G; K=${1:?ag|arr}; M=${2:-lenovo}; RUN=${3:-1}; TL=$(cd "$(dirname "$0")" && pwd)
PK=${CP_PKG:-D:/BSP_work/train3/package/TRAIN3}; OV=/d/BSP_work/b2011/data_B2011/overlay; GAME=C:/BSP/BSP_Source/out/game; T=/d/BSP_work/carrierproof/pkg_${K}_$RUN
S=scripts/missions/COTP-IJN/PRCPIJN/prcpijn_midway.lua; src=$OV/$S; [ -f "$src" ] || src=$GAME/$S
rm -rf "$T"; mkdir -p "$T"; cp -r "$PK/BSP64" "$PK/SHA256.txt" "$T/" || exit 2; cp -r "$OV"/. "$T/BSP64/user/" || exit 2
mkdir -p "$T/BSP64/user/interface"; cp ${CP_LAYOUT:-/d/BSP_work/carrierproof/layer_airgroup/overlay}/interface/gui_support_full.lua "$T/BSP64/user/interface/" || exit 2   # the data-stage layer 35 airgroup_layout
INI=$T/BSP64/bin/bsp_ultra.ini
if [ "$K" = ag ]; then
  { cat "$src"; echo; cat $TL/ag_cam_tail.lua; } > "$T/BSP64/user/$S"
  sed -i 's/^\[airgroup\]\r\?$/[airgroup]\ntest_actions=30:2,100:3,115:20,140:11/' "$INI"; grep -q '^test_actions=' "$INI" || { echo "no [airgroup] in ini"; exit 2; }
  N=CP_AG_$RUN; STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:5;key:13;w:3;key:13;w:${AG_WAIT:-360};end"; SC=5; PLAY=600
else
  { cat "$src"; echo; cat $TL/arr_flaps_tail.lua; } > "$T/BSP64/user/$S"
  N=CP_ARR_$RUN; STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:75;key:13;w:3;key:13;w:${ARR_WAIT:-480};end"; SC=2; PLAY=900
fi
echo "carrierproof $K $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16) $(sha256sum < "$INI" | cut -c1-16)" >> "$T/SHA256.txt"
cd $G; rm -rf "out/w4060/${N:?}"
W4060_SPEED=${W4060_SPEED:-2} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} \
  W4060_HR_ARGS="-Shots 999999999 -ShotClock $SC" bash tools/win4060/w4060_run.sh $N "$T" JM07 $PLAY "$STEPS" 1500 > /d/BSP_work/carrierproof/r_$N.txt 2>&1
echo "rc=$? $(tail -n1 /d/BSP_work/carrierproof/r_$N.txt | cut -c1-300)"
mkdir -p /d/BSP_work/carrierproof/runs; rm -rf /d/BSP_work/carrierproof/runs/$N; mv "out/w4060/$N" /d/BSP_work/carrierproof/runs/ && echo "results /d/BSP_work/carrierproof/runs/$N"
rm -rf "$T"
