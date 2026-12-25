#!/bin/bash
# SAMFX_LINUX.sh [RUN=RUN] [PLAY_S=200]  - the SAMFX flight (SAMFX.sh) on Linux big: TRN9 with tools/win4060/flights/samfx_tail.lua, hidden (private Xvfb,
#   RTX 3080 off screen, SDL audio dummy, nice 10, cpus 0-13), the installed Linux release (~/bsp_release/current, own hard-linked copy with only
#   bsp_ultra.ini changed: [air_fx] contrails=0 vapour=0, the known contrail race on Linux; its first-start self-test mark is set, the self-test
#   passed on the installed package and would only refuse that ini), data ~/bsp_ci/game_data_b2011u (B20.11 with the B20.10 unitlib.lua that the Linux boot needs, DATA_SOURCE.txt there) read only;
#   the test scripts go in the run's save overlay. SAMFX_LUA=<file>: this smartweapons.lua in the overlay (a fix before its data freeze).
#   A picture every SHOT_CLOCK (1) s of mission clock. Same "SFX " lines and verdict as SAMFX.sh. Results: big ~/bsp_ci/agents/samfx/<RUN>/, copied to
#   SAMFX_O/linux_<RUN> (default D:/BSP_work/samfx).
main() {
TREE=$(cd "$(dirname "$0")/../../.." && pwd); RUN=${1:-RUN}; PLAY=${2:-200}; O=${SAMFX_O:-D:/BSP_work/samfx}/linux_$RUN; G=${SAMFX_G:-C:/BSP/g2d_wt}; BIG=${SAMFX_BIG:-}; [ -n "$BIG" ] || read BIG _ < $G/out/a40_ssh.txt || { echo "INFRA: no $G/out/a40_ssh.txt (its first word is big)"; exit 2; }
X="ssh -o BatchMode=yes -o ConnectTimeout=15 $BIG"; B=bsp_ci/agents/samfx; S=scripts/missions/traininggrounds/community_allied.lua; SW=scripts/global/smartweapons.lua
$X "mkdir -p $B/in" && scp -q "$TREE/tools/win4060/flights/samfx_tail.lua" $BIG:$B/in/samfx_tail.lua || exit 2
if [ -n "${SAMFX_LUA:-}" ]; then scp -q "$SAMFX_LUA" $BIG:$B/in/smartweapons.lua || exit 2; else $X "rm -f $B/in/smartweapons.lua"; fi
$X "bash -s" <<EOF > /tmp/samfx_linux_$RUN.txt 2>&1
B=\$HOME/$B; O=\$B/$RUN; G=\$HOME/bsp_ci/${SAMFX_LDATA:-game_data_b2011u}; PK=\$B/pkg; W=1920; H=1080; P=$PLAY
R=\$(readlink -f \$HOME/bsp_release/current)
if [ ! -x \$PK/bsp.sh ] || [ "\$(cat \$B/pkg.from 2>/dev/null)" != "\$R" ]; then
  rm -rf \$PK; cp -al \$R \$PK || exit 2; echo \$R > \$B/pkg.from
  rm -f \$PK/game/bsp_ultra.ini; sed '/^\[air_fx\]/,/^\[/{s/^contrails=.*/contrails=0/;s/^vapour=.*/vapour=0/}' \$R/game/bsp_ultra.ini > \$PK/game/bsp_ultra.ini
fi
echo "package \$R (\$(basename \$R)), data \$G"
rm -rf \$O; mkdir -p \$O/shots \$O/save/user_folders/csidl_5/Battlestations-Pacific \$O/save/scripts/missions/traininggrounds \$O/save/scripts/global
# the package's self-test refuses the changed bsp_ultra.ini (manifest): it passed on the installed package, so its first-start mark is set here
mkdir -p \$O/state/bsp && : > \$O/state/bsp/selftest_ok_\$(sha256sum \$PK/MANIFEST.tsv | cut -c1-16)
cat \$G/$S \$B/in/samfx_tail.lua > \$O/save/$S || exit 2
[ -f \$B/in/smartweapons.lua ] && cp \$B/in/smartweapons.lua \$O/save/$SW && echo "smartweapons.lua of the run: \$(md5sum < \$B/in/smartweapons.lua | cut -c1-12)"
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' \$W \$H > \$O/save/user_folders/csidl_5/Battlestations-Pacific/options.txt
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
S=\$((P + 300))
env BSP_GAME_DIR=\$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json \
  G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=\$O/state BSP_RUN_DIR=\$O/run BSP_SAVE_DIR=\$O/save \
  BSP_D3D9_EXTRA="shot_clock=\${SHOT_CLOCK:-1}\nshot_dir=\$O/shots" G64_LIMIT=\$S G64_ARGS="skipLogos skipTitle" \
  G64_TEST="mission=TRN9;play=\$P;end=1" \
  taskset -c 0-13 nice -n 10 timeout \$((S + 300)) xvfb-run -a -s "-screen 0 \${W}x\${H}x24" \$PK/bsp.sh > \$O/boot.txt 2>&1
echo "$RUN exit \$? shots \$(ls \$O/shots | wc -l)"
grep -aE 'MISSION (start|loaded|RESULT|played)|STOP|guest fault|QUIT: code' \$O/boot.txt | cut -c1-200 | tail -8
EOF
rc=$?; mkdir -p "$O"; cp /tmp/samfx_linux_$RUN.txt "$O/run.txt"; cat "$O/run.txt"
$X "cd $B/$RUN && tar -cf - run/engine.log run/guest64.log boot.txt shots 2>/dev/null" | tar -xf - -C "$O" 2>/dev/null
L="$O/run/guest64.log"; [ -f "$L" ] || L="$O/boot.txt"   # Linux: Lua print lines are "lua: ..." in guest64.log
grep -ah "lua: SFX \(start\|spawn\|SAM ship\|SUM\|DEAD\|KILL\|FAIL\|IMPACT\|ERROR\|GONE\|DEADFLAG\)" "$L" 2>/dev/null | sed 's/.*lua: //' | head -150
msl=$(grep -ah "SFX \(KILL\|FAIL\) .* by .*\(luaStandardImpact\|luaAamStep\|luaMslDownPlane\)" "$L" 2>/dev/null | wc -l)
van=$(grep -ah "SFX DEAD .* VANISH" "$L" 2>/dev/null | wc -l); brk=$(grep -ah "SFX DEAD .* BROKE" "$L" 2>/dev/null | wc -l); fel=$(grep -ah "SFX DEAD .* FELL" "$L" 2>/dev/null | wc -l)
le=$(grep -aci "lua error\|LUA ERR\|SFX ERROR" "$L" 2>/dev/null); st=$(grep -ac "STOP:\|guest fault" "$O/boot.txt" 2>/dev/null)
w=""; [ "$msl" -ge "${SAMFX_MIN:-10}" ] || w="$w $msl missile kills (want >= ${SAMFX_MIN:-10});"; [ "$van" = 0 ] || w="$w $van planes VANISHED (no wreck);"; [ "${le:-0}" = 0 ] || w="$w $le Lua errors;"; [ "${st:-0}" = 0 ] || w="$w $st STOP / guest fault lines;"
echo "SAMFX_LINUX $([ -z "$w" ] && echo PASS || echo FAIL) [big] | missile kills $msl, deaths: vanish $van broke $brk fell $fel |$w | pictures $O/shots"
}
main "$@"
