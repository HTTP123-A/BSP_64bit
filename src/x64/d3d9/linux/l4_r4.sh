#!/bin/bash
# l4_r4.sh [plant] (linux_p L4) - the facade with the DX11 renderer in the same process (d3d9_replay_r4): the Windows game's records turned into D3D9
# calls, the facade's records into bsp_r4lib through DXVK-native, off screen (no window, no swap chain); PNG of frames SHOTS, compared with the
# Windows goldens (GOLDEN: replay.exe shots of the same trace, same options) by renderer/linux/r3_check.py. "plant": the shader cache folder is empty,
# which the check must catch. env: TRACE, FRAMES (12), SHOTS (3,10), GOLDEN (./golden), ANALYSIS (./analysis), BSP_GPU_INDEX (A40: which card), XV (xvfb-run -a -n 200).
TRACE="${TRACE:-$HOME/bsp_ci/agents/linuxhost/traces/trace.rec}"; FR="${FRAMES:-12}"; SH="${SHOTS:-3,10}"; H="$PWD"
OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1"   # the Windows golden run's options
# owner's rule (22.12): runs on big stay hidden and silent. Sound off always; a window only inside Xvfb (invisible) unless the owner allowed a visible one
export SDL_AUDIODRIVER=dummy
if [ -n "$L4_WINDOW" ] && [ -n "${XV+x}" ] && [[ "$XV" != *xvfb* ]] && [ "$L4_VISIBLE_OK" != 1 ]; then echo "L4 R4 REFUSED: a visible window needs the owner's permission (L4_VISIBLE_OK=1)"; exit 2; fi
D="$H/r4run${1:+_$1}"; rm -rf "$D"; mkdir -p "$D"; cd "$D" || exit 2
[ "$1" = plant ] && { mkdir -p empty_cache; export BSP_SHADER_CACHE_DIR="$D/empty_cache"; }
R4=1 L4_ANALYSIS="${ANALYSIS:-$H/analysis}" L4_OPTIONS="$OPT" L4_MSAA=1 L4_SHOTS="$SH" L4_SHOT_DIR="$D" LP_NUM_THREADS=4 timeout 1800 ${XV:-xvfb-run -a -n 200 -s '-screen 0 1280x720x24'} nice -n "${NICE:-19}" \
  "$H/d3d9_replay_r4" "$TRACE" /dev/null "$FR" "$D/replay.log" > "$D/replay.txt" 2>&1
grep -E "^d3d9_replay|^SHOT|^SUMMARY|gpu_pick" "$D/replay.txt"
for n in ${SH//,/ }; do [ -f "frame_$n.png" ] && mv "frame_$n.png" "shot_$n.png"; done; sed -i 's|/frame_\([0-9]*\)\.png|/shot_\1.png|' "$D/replay.txt"
python3 "$H/x64/renderer/linux/r3_check.py" "$D/replay.txt" "$D/bsp_r4lib.log" --golden "${GOLDEN:-$H/golden}" $([ "$1" = plant ] && echo --expect-fail) | sed 's/^R3 /L4 R4 /; s/^PLANT /L4 R4 PLANT /'
# the present path: off screen = no window and no swap chain made (no CreateSwapChain lines); L4_WINDOW = a swap chain on the SDL window, presents without failure
L="$D/bsp_r4lib.log"
if [ -n "$L4_WINDOW" ]; then grep -q "swap chain on the caller's SDL window" "$L" && grep -q "present: BSP.exe window" "$L" && ! grep -qi "CreateSwapChain failed\|Present failed" "$L" && echo "L4 R4 WINDOW PASS: swap chain on the SDL window, presents without failure" || echo "L4 R4 WINDOW FAIL (see $L)"
else grep -qi "CreateSwapChain\|CreateWindowEx" "$L" && echo "L4 R4 OFFSCREEN FAIL: window / swap chain calls off screen" || echo "L4 R4 OFFSCREEN PASS: no window, no swap chain"; fi
