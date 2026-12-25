#!/bin/bash
# SKYBAND.sh PACKAGE_DIR [MACHINE=win4060] [RUN] [PLAY_S=260]  - the owner's sky band of 23.12 (B20.11: a wide flat blue-grey band straight across the
#   sky while flying a J7W1 Shinden at 1,282 m in IJN20 Fiji, an F4U 0.2 km away, B-17s far away). The test package gets
#   scripts/missions/ijn/ijn_20_fiji.lua = the game's own + tools/win4060/flights/skyband_tail.lua (J7W1 x3 at 1,300 m selected at 15 s,
#   F4U x4 at 900 m, B-17 x3 15 km out; at 150 s a J7W1 + F4U pair at 8,000 m, selected: the AI dives from 8 km, the view sweeps the horizon).
#   One picture every 3 s of mission clock. Cause found 23.12: the sky dome's fog skirt painted in the UNDERWATER fog colour past the sea's far
#   edge (bsp_r4host.cpp fogSkirtPatch, [v] fog_skirt). Judge: PASS = the J7W1 was selected, 0 Lua errors, no guest fault, the runner's
#   verdict, and tools/win4060/flights/skirt_check.py: no dark teal sheet over half the view in any picture (SKB_EXPECT_SHEET=1, the plant run
#   with SKB_INI="v.fog_skirt=0": there must be one). SKB_INI="section.key=value ..." = settings of the test package's bsp_ultra.ini.
#   Lines and pictures: out/w4060/SKB_<RUN>/. Run it on a flight machine, never on the main PC (MACHINE=main is refused here).
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights; N=SKB_${3:-RUN}; T=$O/skb_pkg_${3:-RUN}; PLAY=${4:-260}
[ "$M" = main ] && { echo "SKYBAND REFUSED: never on the main PC"; exit 2; }
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/ijn/ijn_20_fiji.lua
rm -rf "$G/${T:?}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user/$(dirname $S)"; cat "$GAME/$S" $FD/skyband_tail.lua | sed "s/hiAt = 150,/hiAt = ${SKB_HIAT:-150},/" > "$T/BSP64/user/$S"; echo "skb $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"
# SKB_INI="section.key=value ..." (A/B of one setting, e.g. scale_fire.display_far=20000): written into the test package's bin/bsp_ultra.ini only.
# v.KEY=VALUE (renderer [v] keys, e.g. the plant v.fog_skirt=0): harness 24.12 (train1 SKB_T1PLANT: 'fog skirt: on' with fog_skirt=0 in bsp_ultra.ini [v]):
# boot.exe's renderer never reads bsp_ultra.ini [v]; its options are the shipped OPT + [render] of bin\boot\bsp_user.ini (d3d9/ring.cpp
# user_render_options, a later key wins, parseV). So v.* go into bin/boot/bsp_user.ini [render], and the run must show them in the line
# 'ring: the player's picture settings' (else the setting did not reach the renderer: INCONCLUSIVE, never a verdict on the build).
SKB_V=""; SKB_U=""; for kv in ${SKB_INI:-}; do case "$kv" in v.*) SKB_V="$SKB_V ${kv#v.}";; *) SKB_U="$SKB_U $kv";; esac; done
if [ -n "$SKB_U" ]; then python -B $FD/ini_set.py "$T/BSP64/bin/bsp_ultra.ini" $SKB_U || exit 2; fi
if [ -n "$SKB_V" ]; then mkdir -p "$T/BSP64/bin/boot"; { printf '[render]\r\n'; for kv in $SKB_V; do printf '%s\r\n' "$kv"; done; } > "$T/BSP64/bin/boot/bsp_user.ini"; fi
[ -n "${SKB_INI:-}" ] && echo "skb_ini $SKB_INI" >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:$PLAY;end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-1} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock ${SKB_SHOT_CLOCK:-3}" bash $H/w4060_run.sh $N "$T" IJN20 $((PLAY + 40)) "$STEPS" $((PLAY + 600)) > $O/r_$N.txt 2>&1
D=out/w4060/$N; V=$(tail -n1 $O/r_$N.txt | cut -c1-160)
grep -ah "SKB " $D/engine.log 2>/dev/null | cut -c25-300 | head -60
sel=$(grep -ah "SKB selected true" $D/engine.log 2>/dev/null | wc -l)
sk=$(python -B $FD/skirt_check.py $D/shots 0 "${SKB_SKIRT_WIDE:-50}" | tee $D/skirt_check.txt | head -1); fs=$(grep -ah "fog skirt:" $D/*.log $D/*.txt 2>/dev/null | head -1 | sed 's/.*fog skirt:/fog skirt:/')
le=$(grep -aci "lua error\|LUA ERR\|SKB ERROR" $D/engine.log 2>/dev/null); gf=$(grep -ac "guest fault" $D/guest64.log 2>/dev/null)
w=""; [ "$sel" -ge 1 ] || w="$w the J7W1 was not selected;"
inf=""; ps=$(grep -ah "ring: the player's picture settings" $D/guest64.log 2>/dev/null | tail -1)
for kv in $SKB_V; do case ",${ps##*: }," in *",$kv,"*) ;; *) inf="$inf v.$kv did not reach the renderer (no '$kv' in the run's picture settings line);";; esac; done
case " $SKB_V " in *" fog_skirt=0 "*) case "$fs" in *OFF*) ;; *) inf="$inf fog_skirt=0 asked, renderer says '${fs:-no fog skirt line}';";; esac;; esac
if [ "${SKB_EXPECT_SHEET:-0}" = 1 ]; then case "$sk" in *FAIL) ;; *) w="$w PLANT NOT SEEN: no teal sheet with the plant ($sk);";; esac
else case "$sk" in *PASS) ;; *) w="$w $sk;";; esac; fi
[ "${le:-0}" = 0 ] || w="$w $le Lua errors;"; [ "${gf:-0}" = 0 ] || w="$w $gf guest faults;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
[ -n "$inf" ] && w="INFRA:$inf$w"
echo "SKYBAND $([ -n "$inf" ] && echo INCONCLUSIVE || ([ -z "$w" ] && echo PASS || echo FAIL)) $(basename "$PK") [$M] ${SKB_INI:+ ($SKB_INI)} |${w:- J7W1 selected, 0 Lua errors; $sk} | ${fs:-no fog skirt line} | pictures $D/shots"; rm -rf "$G/${T:?}"
}
main "$@"
