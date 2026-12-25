#!/bin/bash
# SKYBAND_LINUX.sh RUN [PLAY_S=260] [PKG=current] [INI="section.key=value ..."]  - the SKYBAND flight (SKYBAND.sh) on big (Linux, RTX 3080), hidden:
#   private Xvfb 1600x900, the card off screen, SDL audio dummy, through the package's bsp.sh (~/bsp_release/PKG). IJN20 + skyband_tail.lua in the
#   run's own overlay (G64_OVERLAY = its save folder), game data ~/bsp_ci/$SKBL_GAME (default game_data_b207; read only). INI: A/B of one setting in a COPY of the
#   package (its bsp_ultra.ini only; the copy's self-test mark is written, the installed package is never touched). A shot every 3 s of mission clock.
#   SKBL_NATIVE=<path on big>: that bsp_native in the copy (a test build: skyband_lx_build.sh); SKBL_SC=<local dir>: its *.dxbc + index.tsv added
#   to the copy's shader cache (skirt_cache.py); SKBL_ROPT="k=v ...": renderer [v] options (BSP_RENDER_OPTIONS).
#   Verdict: the J7W1 selected, no guest fault, pictures, and skirt_check.py (no dark teal sheet over half the view; SKB_EXPECT_SHEET=1 for the
#   plant run: there must be one). Result on this PC: out/linux/SKBL_<RUN>/ (shots, logs) and one line "SKYBAND_LINUX PASS|FAIL ...".
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; N=SKBL_${1:?run}; PLAY=${2:-260}; PKG=${3:-current}; INI=${4:-}
H=$(grep -oE '^T=[^;[:space:]]+' "${BSP_MOD:-C:/BSP/Battlestation Pacifics/MOD}/tools/autotest/ub.sh" | cut -c3-); [ -n "$H" ] || { echo "SKYBAND_LINUX INFRA: no big host"; exit 2; }
R=bsp_ci/agents/skyband/$N; L=out/linux/$N; rm -rf "$L"; mkdir -p "$L"
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/ijn/ijn_20_fiji.lua
cat "$GAME/$S" tools/win4060/flights/skyband_tail.lua | sed "s/hiAt = 150,/hiAt = ${SKB_HIAT:-150},/" > "$L/mission.lua"
ssh -o BatchMode=yes $H "rm -rf ~/$R && mkdir -p ~/$R/save/scripts/missions/ijn ~/$R/shots ~/$R/sc" && scp -q "$L/mission.lua" $H:$R/save/$S && scp -q tools/win4060/flights/ini_set.py $H:$R/ini_set.py || { echo "SKYBAND_LINUX INFRA: copy to big failed"; exit 2; }
[ -z "${SKBL_SC:-}" ] || scp -q "$SKBL_SC"/* $H:$R/sc/ || { echo "SKYBAND_LINUX INFRA: shader cache entries"; exit 2; }
ssh -o BatchMode=yes $H "bash -s" > "$L/remote.txt" 2>&1 <<EOF
set -u; O=\$HOME/$R; P=\$HOME/bsp_release/$PKG; INI="$INI"; NAT="${SKBL_NATIVE:-}"; SC="${SKBL_SC:-}"
if [ -n "\$INI\$NAT\$SC" ]; then cp -a "\$(readlink -f \$P)" \$O/pkg && P=\$O/pkg
  [ -z "\$INI" ] || python3 -B \$O/ini_set.py \$P/game/bsp_ultra.ini \$INI || exit 2
  [ -z "\$NAT" ] || { cp "\$NAT" \$P/bin/bsp_native && echo "native: \$NAT (\$(grep -aoE 'BSP_R4_SRC_ID=[0-9a-f]{16}' \$P/bin/bsp_native | head -1))"; }
  [ -z "\$SC" ] || { cp \$O/sc/*.dxbc \$P/shader_cache/ && cat \$O/sc/index.tsv >> \$P/shader_cache/index.tsv && echo "shader cache: +\$(ls \$O/sc/*.dxbc | wc -l) entries"; }
  mkdir -p \$O/state/bsp && : > \$O/state/bsp/selftest_ok_\$(sha256sum \$P/MANIFEST.tsv | cut -c1-16); fi
P5=\$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p \$P5
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1600 900\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow ${SKBL_SHADOW:-1}\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > \$P5/options.txt
env BSP_GAME_DIR=\$HOME/bsp_ci/${SKBL_GAME:-game_data_b207} BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json \
  G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=\$O/state BSP_RUN_DIR=\$O/run BSP_SAVE_DIR=\$O/save ${SKBL_ROPT:+BSP_RENDER_OPTIONS=$SKBL_ROPT} BSP_D3D9_EXTRA="shot_clock=${SKB_SHOT_CLOCK:-3}\nshot_dir=\$O/shots" \
  G64_ARGS="skipLogos skipTitle" G64_TEST="mission=IJN20;play=$PLAY;end=1" G64_LIMIT=$((PLAY + 600)) \
  nice -n 10 timeout $((PLAY + 900)) xvfb-run -a -s "-screen 0 1600x900x24" \$P/bsp.sh > \$O/out.txt 2>&1; echo "rc \$?"
rm -rf \$O/pkg
EOF
scp -q "$H:$R/out.txt" "$H:$R/run/*.log" "$H:$R/run/*.txt" "$L/" 2>/dev/null; mkdir -p "$L/shots"; scp -q "$H:$R/shots/*" "$L/shots/" 2>/dev/null
sel=$(grep -ah "SKB selected true" "$L"/*.log "$L/out.txt" 2>/dev/null | wc -l); gf=$(grep -ahc "guest fault" "$L/guest64.log" 2>/dev/null); ns=$(ls "$L/shots" | wc -l)
sk=$(python -B tools/win4060/flights/skirt_check.py "$L/shots" 0 "${SKB_SKIRT_WIDE:-50}" | tee "$L/skirt_check.txt" | head -1); fs=$(grep -ah "fog skirt:" "$L"/*.log "$L"/*.txt 2>/dev/null | head -1 | sed 's/.*fog skirt:/fog skirt:/')
w=""; [ "$sel" -ge 1 ] || w="$w the J7W1 was not selected;"; [ "${gf:-0}" = 0 ] || w="$w $gf guest faults;"; [ "$ns" -ge 5 ] || w="$w $ns pictures;"
if [ "${SKB_EXPECT_SHEET:-0}" = 1 ]; then case "$sk" in *FAIL) ;; *) w="$w PLANT NOT SEEN: no teal sheet with the plant ($sk);";; esac
else case "$sk" in *PASS) ;; *) w="$w $sk;";; esac; fi
echo "SKYBAND_LINUX $([ -z "$w" ] && echo PASS || echo FAIL) $PKG${INI:+ ($INI)}${SKBL_ROPT:+ [v] $SKBL_ROPT} |${w:- J7W1 selected, $ns pictures; $sk} | ${fs:-no fog skirt line} | $(tail -1 "$L/remote.txt") | pictures $L/shots"
}
main "$@"
