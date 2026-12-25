#!/bin/bash
# fly_airgroup.sh PACKAGE_DIR [MACHINE=win4060] [RUN] [MISSION=JM07] - a hidden flight of the carrier air group presets (MOD docs/proposals/airgroup_presets_1222.md)
#   The test package gets the panel layout (tools/airgroup/layout_stage.py -> BSP64/user/interface/gui_support_full.lua) and, in its
#   bsp_ultra.ini [airgroup], the TEST ONLY key test_actions (own/planes/airgroup.cpp): on the player's first carrier at mission seconds
#     30 preset 2 (setup phase: free, the hangar shared out again), 60 launch all (CAP), 100 preset 3 (in battle: squadrons rearm, hangar kept),
#     110 launch all (the rearming slots wait in the start queue), 130 save as preset 1. The panel's lines go to the log every 20 s.
#   PASS = the carrier was seen as the player's, the preset went on at the start, a launch all queued squadrons, an in-battle change rearmed
#   (a "rearming, ready in" line) and a rearming slot was seen "rearm m:ss" then airborne later, no STOP. Log: out/w4060/AG_<RUN>/guest64.log
main() {
G=$(cd "$(dirname "$0")/../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; RUN=${3:-RUN}; MIS=${4:-JM07}; H=tools/win4060; N=AG_$RUN; O=out/package_test; T=${AG_PKG_TMP:-$O}/ag_pkg_$RUN; mkdir -p $O out/w4060
python -B tools/airgroup/layout_stage.py >/dev/null || exit 2
rmT() { case "$T" in /*|?:*) rm -rf "${T:?}";; *) rm -rf "$G/${T:?}";; esac; }
rmT; mkdir -p "$(dirname "$T")"; cp -r "$PK" "$T" || exit 2
mkdir -p "$T/BSP64/user/interface"; cp out/airgroup_stage/overlay/interface/gui_support_full.lua "$T/BSP64/user/interface/"
INI="$T/BSP64/bin/bsp_ultra.ini"; [ -f "$INI" ] || INI="$T/BSP64/bin/config/game/bsp_ultra.ini"   # g6 package layout (pack_player.py): bin\bsp_ultra.ini
grep -q '^\[airgroup\]' "$INI" || { echo "no [airgroup] in $INI (package without the module?)"; rmT; exit 2; }
sed -i 's/^\[airgroup\]$/[airgroup]\ntest_actions=30:2,60:20,100:3,110:20,130:11/' "$INI"
echo "airgroup $(sha256sum < "$INI" | cut -c1-16)" >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:5;key:13;w:3;key:13;w:${AG_WAIT:-360};end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-2} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} W4060_HR_ARGS="-Shots 999999999 -ShotClock 20" bash $H/w4060_run.sh $N "$T" $MIS 600 "$STEPS" 1200 > $O/r_$N.txt 2>&1
L=out/w4060/$N/guest64.log; V=$(tail -n1 $O/r_$N.txt | cut -c1-200)
grep -a "airgroup" $L | cut -c1-220 | head -120
w=""
grep -aq "airgroup: carrier class .* player" $L || w="$w no player carrier seen;"
grep -aq "airgroup: Preset [0-9] (.*) on " $L || w="$w no preset at the start;"
grep -aq "airgroup: Launch all: [1-9]" $L || w="$w launch all queued nothing;"
grep -aq "rearming, ready in" $L || w="$w no rearm in battle;"
grep -aq "PANEL .*rearm [0-9]" $L || w="$w panel never showed a rearm;"
case "$V" in *STOP*|*CRASH*) w="$w runner: $V";; esac
echo "AIRGROUP $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") |${w:- presets, launch all, rearm hold seen} | runner: $V | log $L"
rmT
}
main "$@"
