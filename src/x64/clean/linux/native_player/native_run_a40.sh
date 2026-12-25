#!/bin/bash
# native_run_a40.sh [plant] - step N2: bsp_native on a40 (Ubuntu 22.04, NVIDIA A40, no Wine). Takes bsp_native_a40 from big's build folder
# (native_run.sh must have built the host there; this script links bsp_native_a40 if it is older than the objects), ships it with the data it
# reads (~240 MB: exe image, one snapshot, game scripts, replace.ini, bsp_ultra.ini, settings keys) to a40 ~/bsp_farm/linux_native
# (only what changed, rsync), and runs two passes there:
#   gpu : headless (offscreen image) on the A40 (NATIVE_GPU=A40: the first A40 the loader lists)
#   xvfb: an SDL2 window on Xvfb with lavapipe (NVIDIA cannot show on Xvfb)
# Each pass ends with NATIVE PASS|FAIL (native_check.py). "plant": the gpu pass with NATIVE_PLANT=blank must be CAUGHT; "plant early": NATIVE_PLANT=early (renderer boots before the snapshot is mapped) must be CAUGHT.
# env: NP_FRAMES (200), NP_SNAP (snapshot name on big, ../linuxhost/snaps/snap_B1040_ijn12_60s_atomic.bin.gz), LH_CORE (core.a on big).
# a40 rules: nice 19, ~/bsp_farm only, /E is shared and nearly full (keep this folder small; it is replaced, not added to).
H="$(cd "$(dirname "$0")" && pwd)"; MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"
FRAMES="${NP_FRAMES:-200}"; SNAP="${NP_SNAP:-../linuxhost/snaps/snap_B1040_ijn12_60s_atomic.bin.gz}"
CORE="${LH_CORE:-\$HOME/bsp_ci/agents/faultsim/core_g2e6daa8a7b7_1216/core.a}"
PLANT=""; EXPECT=""; [ "$1" = plant ] && { PLANT="NATIVE_PLANT=${2:-blank} NATIVE_PPM=plant_first_frame.ppm"; EXPECT="--expect-fail"; }
REMOTE=$(cat <<EOF
set -o pipefail
[ -f clean/linux/native_player/native.mk ] || { echo "NATIVE INFRA: no build folder on big (run native_run.sh first)"; exit 2; }
nice -n 10 make -j8 -f clean/linux/native_player/native.mk R=../fn_ora CORE=$CORE bsp_native_a40 > native_make_a40.log 2>&1 || { echo "NATIVE BUILD FAILED (a40)"; grep -E 'error|undefined' native_make_a40.log | head; exit 1; }
if objdump -T bsp_native_a40 | grep -qE 'GLIBC_2\.(3[6-9]|[4-9][0-9])'; then echo "NATIVE INFRA: bsp_native_a40 needs a glibc newer than a40's 2.35:"; objdump -T bsp_native_a40 | grep -E 'GLIBC_2\.(3[6-9]|[4-9][0-9])' | head -5; exit 2; fi
rm -rf /dev/shm/bsp_np_a40 && mkdir -p /dev/shm/bsp_np_a40/{fn_ora,snaps,clean/linux/native_player} || exit 2
A40_SSH=\${A40_SSH:-\$(cat ~/.bsp_a40_alias 2>/dev/null || echo a40)}
S=/dev/shm/bsp_np_a40
ln -s \$PWD/bsp_native_a40 \$S/bsp_native; ln -s \$(readlink -f ../fn_ora/bsp_hybrid.exe) \$S/fn_ora/bsp_hybrid.exe; ln -s \$(readlink -f $SNAP) \$S/snaps/snap.bin.gz
ln -s \$PWD/game \$S/game; ln -s \$PWD/replace.ini \$S/replace.ini; ln -s \$PWD/bsp_ultra.ini \$S/bsp_ultra.ini
ln -s \$PWD/clean/linux/settings_keys.tsv \$S/clean/linux/settings_keys.tsv; ln -s \$PWD/clean/linux/native_player/native_check.py \$S/clean/linux/native_player/native_check.py
rsync -rLt --delete --exclude=/dxvk --exclude=/dxvk_probe --exclude=/r2 --exclude=/r3 -e "ssh -o BatchMode=yes" \$S/ \${A40_SSH}:bsp_farm/linux_native/ || { echo "NATIVE INFRA: copy to a40 failed"; rm -rf \$S; exit 2; }
rm -rf \$S
ssh -o BatchMode=yes \${A40_SSH} 'bash -s' <<'A40'
cd ~/bsp_farm/linux_native || exit 2
export ORA_EXE=\$PWD/fn_ora/bsp_hybrid.exe GAME=\$PWD/game/scripts KEYS=\$PWD/clean/linux/settings_keys.tsv G64_INI=\$PWD/bsp_ultra.ini LC_ALL=C LP_NUM_THREADS=4
export SNAP=snaps/snap.bin.gz SERVE_FRAMES=$FRAMES SERVE_PROFILE=0
PY=/usr/bin/python3
echo "== gpu (headless, A40)"
NATIVE_VIDEO=headless NATIVE_GPU=A40 $PLANT timeout 900 nice -n 19 setarch -R ./bsp_native serve > run_gpu.txt 2>&1
grep -E '^native:|^serve: [0-9]+ frames reached|^INFRA' run_gpu.txt | cut -c1-260; \$PY clean/linux/native_player/native_check.py run_gpu.txt $EXPECT
if [ -z "$EXPECT" ]; then
  echo "== xvfb (SDL2 window, lavapipe)"
  NATIVE_GPU=llvmpipe NATIVE_PPM=xvfb_first_frame.ppm timeout 900 xvfb-run -a -n 200 -s '-screen 0 1280x720x24' nice -n 19 setarch -R ./bsp_native serve > run_xvfb.txt 2>&1
  grep -E '^native: (boot|first|end)|^INFRA' run_xvfb.txt | cut -c1-260; \$PY clean/linux/native_player/native_check.py run_xvfb.txt
fi
A40
EOF
)
bash "$MOD/tools/autotest/ub.sh" big linux_native "$REMOTE"   # ub.sh: the host address, cd to the build folder, nice 10
