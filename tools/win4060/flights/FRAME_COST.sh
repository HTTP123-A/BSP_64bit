#!/bin/bash
# FRAME_COST.sh PACKAGE_DIR [MACHINE=win4060] [NAME=COST] [WINDOW="62 84"]  - where the game thread spends a frame: USN05 (Guadalcanal), 1920x1080, installed renderer settings, no fps limit, no pictures.
#   Prints: fps / ms a frame / renderer thread for three windows, and the table of the functions in tools/win4060/flights/time_calls_render.txt (calls a frame, ms with all below, ms without the other listed ones).
#   Compare only runs of the SAME machine. Reference B10.104b: runs WSt2, WSt3 (win4060, 21/12/2026). Give each package its own NAME.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; N=W${3:-COST}t9; read A B <<< "${4:-62 84}"; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights; T=$O/cost_pkg_${3:-COST}
rm -rf "$G/${T:?}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user" "$T/BSP64/bin/boot"; cp -r $FD/user_scripts "$T/BSP64/user/"; cp $FD/time_calls_render.txt "$T/BSP64/bin/boot/time_calls.txt"
[ -f "$T/BSP64/user/xlive_stub.ini" ] || cp C:/BSP/BSP_Source/out/game/xlive_stub.ini "$T/BSP64/user/"; sed -i 's/^fps=.*/fps=0/' "$T/BSP64/user/xlive_stub.ini"; echo "frame cost $(md5sum < $FD/time_calls_render.txt)" >> "$T/SHA256.txt"
OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1"
W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 0 -D3d9Extra 'time_frames=200;gpu_file=gpu.csv;gpu_clock=4;options=$OPT'" bash $H/w4060_run.sh $N $T USN05 108 "" 1300 > $O/r_$N.txt 2>&1
tail -n 1 $O/r_$N.txt | cut -c1-200; python -B $FD/ring_windows.py $N 43-60,64-80,84-99; python -B $FD/time_calls_table.py $N $A $B; rm -rf "$G/${T:?}"
}
main "$@"
