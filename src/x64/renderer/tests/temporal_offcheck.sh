#!/bin/bash
# temporal_offcheck.sh - taa 22/12: proof that upscaler=off draws the same pixels as before the taa branch. On big (lane ~/bsp_ci/agents/taa, after
# temporal_linux.sh built st/r4core.o): L4's d3d9 replay (linux_p_l4 o/, the recorded Windows trace, 12 frames, shots 3 and 10) linked twice -
# with L4's r4core.o (before) and with this branch's (after) - both off screen in Xvfb, same options; PNG sha256 must be equal. Then the same
# replay with upscaler=taa (must differ: the plant that the comparison sees a change) and with the frame cap off for the GPU time lines.
#   bash "$UB" big taa "bash up/temporal_offcheck.sh"
L4=$HOME/bsp_ci/agents/linux_p_l4; DXVK=/mnt/bspfast/bsp_native/dxvk-native; H=$PWD/rp; TRACE=$HOME/bsp_ci/agents/linuxhost/traces/trace.rec
OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1"
mkdir -p "$H" && cd "$H" && rm -rf o && cp -r $L4/o o || exit 2
lk() { nice -n 10 g++ -o "$1" o/test/d3d9_replay_r4.o o/test/rt_stub.o o/test/win_shim_impl.o o/d3d9/*.o o/r4/*.o -L$DXVK/lib/x86_64-linux-gnu -ldxvk_d3d11 -ldxvk_dxgi -ldl -lpthread -Wl,-rpath,"$DXVK/lib/x86_64-linux-gnu" 2> "$1.err" || { echo "LINK $1 FAILED"; head -5 "$1.err"; exit 1; }; }
lk replay_before; cp ../st/r4core.o o/r4/r4core.o; lk replay_after
run() {   # run NAME BINARY EXTRA_OPTIONS FRAMES
    local D="$H/run_$1"; rm -rf "$D"; mkdir -p "$D"; cd "$D"
    SDL_AUDIODRIVER=dummy VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json R4=1 L4_ANALYSIS="$L4/analysis" L4_OPTIONS="$OPT$3" L4_MSAA=1 L4_SHOTS=3,10 L4_SHOT_DIR="$D" LP_NUM_THREADS=4 \
        timeout 1200 xvfb-run -a -n 200 -s '-screen 0 1280x720x24' nice -n 10 "$H/$2" "$TRACE" /dev/null "${4:-12}" "$D/replay.log" > "$D/replay.txt" 2>&1
    echo "$1: exit $?, $(grep -c . "$D/replay.txt") lines; $(cd "$D" && sha256sum frame_*.png 2>/dev/null | cut -c1-16 | tr '\n' ' ')"
    grep -a "temporal\|frametime session" "$D/bsp_r4lib.log" 2>/dev/null | cut -c1-300 | tail -6; cd "$H"
}
run before replay_before ""; run after_off replay_after ",upscaler=off"; run after_taa replay_after ",upscaler=taa"; run after_taa_native replay_after ",upscaler=taa,upscaler_quality=native"; run after_fsr2 replay_after ",upscaler=fsr2"
for n in 3 10; do a=$(sha256sum run_before/frame_$n.png | cut -c1-64); b=$(sha256sum run_after_off/frame_$n.png | cut -c1-64); c=$(sha256sum run_after_taa/frame_$n.png | cut -c1-64)
    [ -n "$a" ] && [ "$a" = "$b" ] && echo "OFF IDENTICAL frame $n: $a" || echo "OFF DIFFERS frame $n: before $a after $b"
    [ "$a" != "$c" ] && echo "taa differs from before at frame $n (plant: the comparison sees a change)" || echo "PLANT NOT SEEN frame $n"; done
