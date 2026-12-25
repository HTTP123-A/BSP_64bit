#!/bin/bash
# input_run.sh - plan L5 check: builds input_test (native_input + imports/linux/user_sdl, no game, no oracle) on big in ~/bsp_ci/agents/${LH_NAME:-lx5} and runs it under
# Xvfb, then once per plant (the list below) with --expect-fail. Prints the INPUT lines and ends with
#   INPUT_RUN PASS   (the real run passes and every plant is CAUGHT)   |   INPUT_RUN FAIL <what>
# env: LH_HOST (user@host of big, required, as in the ssh list of the coordinator), LH_NAME (lx5). nice 10, g++ one job. Nothing else on big is touched.
H="$(cd "$(dirname "$0")" && pwd)"; X="$(cd "$H/../../.." && pwd)"
HOST="${LH_HOST:?set LH_HOST=user@host of big}"; NAME="${LH_NAME:-lx5}"; D="bsp_ci/agents/$NAME/input"
tar -C "$X" -czf - clean/linux/native_player/native_input.h clean/linux/native_player/native_input.cpp clean/linux/native_player/input_test.cpp clean/linux/native_player/two_monitors.c clean/linux/native_player/look_test.cpp clean/linux/native_player/look_watch.py clean/linux/native_player/look_check.sh clean/linux/native_player/miniwm.py clean/linux/native_player/dik.tsv clean/linux/native_player/input_keys.tsv imports/linux/user_sdl.h imports/linux/x11_desk.h imports/linux/user_sdl.cpp imports/linux/winkeynames.inc imports/linux/winkeynames.tsv |
  ssh -o BatchMode=yes "$HOST" "rm -rf ~/$D && mkdir -p ~/$D && tar -C ~/$D -xzf -" || { echo "INPUT_RUN FAIL no ssh/copy"; exit 2; }
ssh -o BatchMode=yes "$HOST" bash -s "$D" <<'REMOTE'
cd ~/$1 || exit 2
N="nice -n 10"; G="g++ -std=c++20 -O2 -g1 -Wall -Wno-unused-variable -pthread -Iclean/linux/native_player -Iimports/linux"
$N $G -c clean/linux/native_player/native_input.cpp -o ni.o && $N $G -c imports/linux/user_sdl.cpp -o us.o && $N $G -o input_test clean/linux/native_player/input_test.cpp ni.o us.o -ldl || { echo "INPUT_RUN FAIL build"; exit 1; }
export INPUT_DATA=clean/linux/native_player; XV="timeout 300 xvfb-run -a -n 200"
$N $XV ./input_test > run.txt 2>&1; rc=$?; cat run.txt | cut -c1-300
bad=""; [ $rc -eq 0 ] || bad="$bad real($rc)"
for p in key text grab keyup keyname layout full steal ime; do
  NATIVE_INPUT_PLANT=$p $N $XV ./input_test --expect-fail > plant_$p.txt 2>&1; echo "plant $p: $(grep '^INPUT PLANT' plant_$p.txt) | $(grep '^  FAIL' plant_$p.txt | cut -c3-90 | tr '\n' '|')"
  grep -q '^INPUT PLANT CAUGHT' plant_$p.txt || bad="$bad plant_$p"
done
# two monitors, the main one not at 0,0: number 0, 1 and one that is not there; the plant is L20.13, which opened on the side monitor
mkdir -p xr && gcc -shared -fPIC -w -o xr/libXrandr.so.2 clean/linux/native_player/two_monitors.c || bad="$bad two_monitors(build)"
for m in 0 1 7; do $N env LD_LIBRARY_PATH=$PWD/xr timeout 60 xvfb-run -a -n 200 -s "-screen 0 2000x1152x24" ./input_test --monitors $m > mon_$m.txt 2>&1 || bad="$bad monitors_$m"; echo "monitor=$m: $(tail -1 mon_$m.txt)"; done
NATIVE_INPUT_PLANT=monitor $N env LD_LIBRARY_PATH=$PWD/xr timeout 60 xvfb-run -a -n 200 -s "-screen 0 2000x1152x24" ./input_test --monitors 0 > mon_plant.txt 2>&1; echo "plant monitor: $(tail -1 mon_plant.txt)"; grep -q '^INPUT MONITORS FAIL' mon_plant.txt || bad="$bad plant_monitor"
# the mouse look: the desktop's pointer stays in the middle of the window; the plants are L20.13d (pin) and SDL's word for the sizes
$N $G -o look_test clean/linux/native_player/look_test.cpp ni.o us.o -ldl && $N bash clean/linux/native_player/look_check.sh window ./look_test $PWD/xr $PWD/look || bad="$bad look"
[ -z "$bad" ] && echo "INPUT_RUN PASS" || echo "INPUT_RUN FAIL$bad"
REMOTE
