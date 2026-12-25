#!/bin/bash
# SEARCHLIGHT_LINUX.sh RUN [PKG] [PLAY_S=150]  - the searchlight flight (searchlight_tail.lua, IJN11 at night: the owner's scene of 24.12) on the A40,
#   headless and hidden (big = jump host only). Every ssh goes through the lane shim (SLT_SHIM), which runs it on the A40 in the RAM home.
#   RUN  result name -> D:/BSP_work/ng2_searchlight/C/<RUN>/ (SLT_OUT; shots/*.png, run/*.log, out.txt, gpu.csv, VERDICT.txt)
#   PKG  package folder on the A40, home-relative (default the frozen train 3 package); only read, never written.
#   The mission script + tail lie in the run's own overlay (its save folder); game data SLT_GAME read only. 1920x1080, a shot every 5 s of mission
#   clock, GPU = the least busy card, nice 19 + 10, private Xvfb (xvfb-run -a -n 200), no sound. SLT_ROPT="k=v,..." = more renderer options.
#   SEARCHLIGHT_LINUX.sh build TAG   links a test package of this tree's night-light files on the A40 (not a lane build): ~/bsp_ci/agents/ng2sl/pkg_TAG
#     SLT_SHADER_DIR=folder: night_light.hlsl + night_light_ps.h (and bsp_r4host_night.inl, if it is there) come from that folder instead
#   SLT_REJUDGE=1 = no flight: judge RUN's results on the A40 again and fetch them
#   PASS = the mission ran to its end, the enemy was placed and the three poses came, night-light records and passes drawn, 0 Lua errors, no fault,
#   no D3D11 / DXVK error, and searchlight_judge.py (when it lies beside this script). SLT_EXPECT_FAIL=1 (the plant: the old opaque beam, i.e. the
#   package before the fix): the judge must FAIL, then the line says PLANT CAUGHT.
jump() {   # the jump host: SLT_HOST or the first word of out/win4060_ssh.txt (not in git)
  local f h=${SLT_HOST:-}; for f in "$HERE/../../../out/win4060_ssh.txt" C:/BSP/g2d_wt/out/win4060_ssh.txt; do [ -n "$h" ] || h=$(awk '{print $1; exit}' "$f" 2>/dev/null); done
  [ -n "$h" ] && echo "$h" || { echo "SEARCHLIGHT_LINUX INFRA: no jump host (SLT_HOST or out/win4060_ssh.txt)" >&2; return 1; }; }
build() {   # this tree's night-light files -> test package ~/bsp_ci/agents/ng2sl/pkg_TAG on the A40 (searchlight_lx_build.sh)
  local X=$HERE/../../../src/x64 T=$(mktemp -d) A=bsp_ci/agents/ng2sl; case "$1" in ''|*[!A-Za-z0-9_]*) echo "build TAG: letters, digits, _"; return 2;; esac
  local D=${SLT_SHADER_DIR:-$X/renderer/src/host_dx11}   # a candidate shader (night_light.hlsl + _ps.h) from another folder
  cp $X/renderer/src/host_dx11/{bsp_r4host_night.inl,night_light_packet.h} "$D"/night_light.hlsl "$D"/night_light_ps.h $X/clean/own/fx/night_light.{h,cpp} "$HERE/searchlight_lx_build.sh" $T/ && { [ ! -f "$D/bsp_r4host_night.inl" ] || cp "$D/bsp_r4host_night.inl" $T/; } && sed -i 's/\r$//' $T/searchlight_lx_build.sh || return 2
  tar -C $T -cf - . | ssh -o BatchMode=yes $H "rm -rf ~/$A/src; mkdir -p ~/$A/src && tar -C ~/$A/src -xf -"; rm -rf $T
  ssh -o BatchMode=yes $H "bash ~/$A/src/searchlight_lx_build.sh ${SLT_LANE:-bsp_ci/agents/t3lx} ${SLT_BASE:-bsp_ci/agents/t3lx/release/t3_5c0514240} $A/pkg_$1 $1" < /dev/null
}
main() {
HERE=$(cd "$(dirname "$0")" && pwd); if [ "$1" = build ]; then export PATH=$(cygpath -u "${SLT_SHIM:-D:/BSP_work/ops/train_results/train3/lx/shim_a40}"):$PATH; H=$(jump) || exit 2; build "$2"; exit $?; fi
N=${1:?run name}; PKG=${2:-bsp_ci/agents/t3lx/release/t3_5c0514240}; PLAY=${3:-150}
SHIM=${SLT_SHIM:-D:/BSP_work/ops/train_results/train3/lx/shim_a40}; export PATH=$(cygpath -u "$SHIM"):$PATH; H=$(jump) || exit 2
L=${SLT_OUT:-D:/BSP_work/ng2_searchlight/C}/$N; R=bsp_ci/agents/ng2sl/runs/$N; GAME=${SLT_GAME:-/dev/shm/memguard/data_game_data_b2011}; S=scripts/missions/ijn/ijn_11_operation_to.lua
if [ "${SLT_REJUDGE:-0}" = 0 ]; then   # SLT_REJUDGE=1: the run is on the A40 already
rm -rf "${L:?}"; mkdir -p "$L"
ssh -o BatchMode=yes $H "rm -rf ~/$R && mkdir -p ~/$R/save/$(dirname $S) ~/$R/shots && test -x ~/$PKG/bsp.sh && test -f $GAME/$S && cp $GAME/$S ~/$R/save/$S && cat >> ~/$R/save/$S" < "$HERE/searchlight_tail.lua" || { echo "SEARCHLIGHT_LINUX INFRA: staging failed (package ~/$PKG, game $GAME)"; exit 2; }
ssh -o BatchMode=yes $H "bash -s > ~/$R/remote.txt 2>&1" <<REMOTE
O=\$HOME/$R; P=\$HOME/$PKG; G=\$(nvidia-smi --query-gpu=index,pci.bus_id,memory.used,utilization.gpu --format=csv,noheader,nounits | awk -F', *' '{print \$3 + 100 * \$4, \$1, tolower(\$2)}' | sort -n | head -1)
BUS=\$(echo "\$G" | awk '{print \$3}' | sed 's/^0000//'); DP="pci-\${BUS//[:.]/_}"; echo "GPU \$(echo "\$G" | awk '{print \$2}') \$DP load \$(echo "\$G" | awk '{print \$1}')"; echo "package \$(sha256sum \$P/MANIFEST.tsv | cut -c1-16) native \$(sha256sum \$P/bin/bsp_native | cut -c1-16)"
U=\$O/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p \$U; : > \$O/save/antialias_by_player
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1920 1080\r\nVsync 0\r\nShaderModel 2\r\nAntialias 8\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n' > \$U/options.txt
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
env DRI_PRIME=\$DP BSP_GAME_DIR=$GAME BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 \
  XDG_DATA_HOME=\$O/state BSP_RUN_DIR=\$O/run BSP_SAVE_DIR=\$O/save BSP_RENDER_OPTIONS="night_probe=1${SLT_ROPT:+,$SLT_ROPT}" \
  BSP_D3D9_EXTRA="shots=999999999\nshot_clock=5\nshot_dir=\$O/shots\ngpu_file=\$O/gpu.csv\ngpu_clock=${SLT_GPU_FROM:-50}\ngpu_until=${SLT_GPU_TO:-130}" \
  G64_ARGS="skipLogos skipTitle" G64_TEST="mission=IJN11;play=$PLAY;end=1" G64_LIMIT=$((PLAY + 400)) \
  nice -n 10 timeout $((PLAY + 520)) xvfb-run -a -n 200 -s "-screen 0 1920x1080x24" \$P/bsp.sh > \$O/out.txt 2>&1; echo "rc \$?"; ls \$O/shots | wc -l
# the renderer writes 8 MB uncompressed pictures: pack them here (lossless), the line home is slow
python3 -B - \$O/shots <<'PY'
import concurrent.futures as F, glob, sys
from PIL import Image
def one(p): Image.open(p).convert('RGB').save(p, compress_level=6)
with F.ThreadPoolExecutor(8) as x: n = len(list(x.map(one, glob.glob(sys.argv[1] + '/*.png'))))
print('packed', n)
PY
REMOTE
fi
# home: the logs + one picture of each pose (all pictures stay in ~/$R/shots on the A40); SLT_ALLSHOTS=1: every picture
rm -rf "${L:?}/shots" "$L/run"; mkdir -p "$L"
ssh -o BatchMode=yes $H "cd ~/$R && ls shots | wc -l > nshots.txt && tar -czf - nshots.txt run/*.log run/d3d9.ini out.txt gpu.csv remote.txt $([ "${SLT_ALLSHOTS:-0}" = 1 ] && echo shots || echo 'shots/*clock5[4-6]?.png shots/*clock8[4-6]?.png shots/*clock12[4-6]?.png') 2>/dev/null" > "$L/r.tgz"; tar -C "$(cygpath -u "$L")" -xzf - < "$L/r.tgz" 2>/dev/null; rm -f "$L/r.tgz"
A="$L/out.txt $L/run/guest64.log $L/run/engine.log $L/run/bsp_r4lib.log"; c() { cat $A 2>/dev/null | grep -aiE "$1" | sort -u | wc -l; }
ns=$(cat "$L/nshots.txt" 2>/dev/null || echo 0); poses=$(c 'SLT pose (along|side|target)'); w=""
[ "$(c 'SLT placed')" -ge 1 ] || w="$w the enemy was not placed;"; [ "$poses" -ge 3 ] || w="$w $poses of 3 poses;"; [ "$ns" -ge 15 ] || w="$w $ns pictures;"
np=$(cat $A 2>/dev/null | grep -aoE 'night lights: pass [0-9]+, frame.*' | sort -u | tail -1)
case ",${SLT_ROPT:-}," in *,night_lights=0,*) [ -z "$np" ] && np="night lights off (the view without a beam)" || w="$w night_lights=0 asked, but a pass was drawn;";;
*) [ "$(c 'night light.*first lights')" -ge 1 ] || w="$w no light record sent;"; [ -n "$np" ] || w="$w no night-light pass drawn;";; esac
le=$(c 'lua error|SLT ERROR'); [ "$le" = 0 ] || w="$w $le Lua error lines;"; gf=$(c 'guest fault|STOP:'); [ "$gf" = 0 ] || w="$w $gf fault lines;"
de=$(cat $A "$L"/run/*d3d11.log "$L"/run/*dxgi.log 2>/dev/null | grep -aE '^err:|night lights: .*(not created|off$)' | sort -u | head -3); [ -z "$de" ] || w="$w D3D11 / DXVK: $(echo "$de" | tr '\n' '|' | cut -c1-200);"
# the picture judge on pose 1 (down the beam, clock ~55 s) and pose 3 (the lit ship, ~125 s): box over the ship's hull, ring = the
# lit air / sea beside it without any ship in it; SLT_OFF = run name of the
# same flight with SLT_ROPT=night_lights=0 (the view without any beam: how much light the beam adds, is the ship's own texture still there)
: > "$L/judge.txt"; jbad=0; jn=0
if [ "${SLT_NOJUDGE:-0}" = 0 ]; then
  ssh -o BatchMode=yes $H "cat > ~/$R/judge.py" < "$HERE/searchlight_judge.py"
  ssh -o BatchMode=yes $H "bash -s" > "$L/judge.txt" 2>&1 <<JUDGE
cd ~/$R; for q in "along:5[4-6]?:${SLT_SHIP1:-880,540,1060,568}:${SLT_RING1:-790,520,830,580}" "target:12[4-6]?:${SLT_SHIP3:-740,560,1260,670}:${SLT_RING3:-700,725,1300,785}"; do IFS=: read -r pn clk box ring <<< "\$q"
  pic=\$(ls shots/*clock\$clk.png 2>/dev/null | head -1); [ -n "\$pic" ] || { echo "NOJUDGE \$pn: no picture"; continue; }
  off=; [ -z "${SLT_OFF:-}" ] || { off=\$(ls ../${SLT_OFF:-}/shots/*clock\$clk.png 2>/dev/null | head -1); [ -n "\$off" ] || { echo "NOJUDGE \$pn: no picture without the beam in ${SLT_OFF:-}"; continue; }; }
  echo "\$pn: \$(python3 -B judge.py \$pic --ship \$box --ring \$ring \$([ \$pn = along ] && echo "--edge ${SLT_EDGE:-820,590,1120,710}") \${off:+--off \$off} 2>&1 | tail -1)"
done
JUDGE
  jn=$(grep -cE '^(along|target): SEARCHLIGHT (PASS|FAIL)' "$L/judge.txt"); jbad=$(grep -cE '^(along|target): SEARCHLIGHT FAIL' "$L/judge.txt"); [ $jn = 2 ] || jbad=9; fi
J=$(tr '\n' ' ' < "$L/judge.txt"); [ $jbad -lt 9 ] || w="$w judge could not measure;"
if [ "${SLT_NOJUDGE:-0}" = 1 ]; then J="pictures not judged"; elif [ "${SLT_EXPECT_FAIL:-0}" = 1 ]; then [ $jbad = $jn ] && J="PLANT CAUGHT in $jbad of $jn poses: $J" || w="$w PLANT NOT CAUGHT in every pose;"
elif [ $jbad != 0 ]; then w="$w picture judge failed;"; fi
V="SEARCHLIGHT_LINUX $([ -z "$w" ] && echo PASS || echo FAIL) $N |${w:- $ns pictures, 3 poses, 0 Lua errors, no fault} | $J | ${np:-no pass line} | $(grep -a '^GPU\|^package\|^rc' "$L/remote.txt" | tr '\n' ' ')| $L/shots"
echo "$V" | tee "$L/VERDICT.txt"; [ -z "$w" ]
}
main "$@"
