#!/bin/bash
# input_run.sh - plan L5 check: builds input_test (native_input + imports/linux/user_sdl, no game, no oracle) on big in ~/bsp_ci/agents/${LH_NAME:-lx5} and runs it under
# Xvfb, then once per plant (key, text, grab, keyup) with --expect-fail. Prints the INPUT lines and ends with
#   INPUT_RUN PASS   (the real run passes and every plant is CAUGHT)   |   INPUT_RUN FAIL <what>
# env: LH_HOST (user@host of big, required, as in the ssh list of the coordinator), LH_NAME (lx5). nice 10, g++ one job. Nothing else on big is touched.
H="$(cd "$(dirname "$0")" && pwd)"; X="$(cd "$H/../../.." && pwd)"
HOST="${LH_HOST:?set LH_HOST=user@host of big}"; NAME="${LH_NAME:-lx5}"; D="bsp_ci/agents/$NAME/input"
tar -C "$X" -czf - clean/linux/native_player/native_input.h clean/linux/native_player/native_input.cpp clean/linux/native_player/input_test.cpp clean/linux/native_player/dik.tsv clean/linux/native_player/input_keys.tsv imports/linux/user_sdl.h imports/linux/user_sdl.cpp imports/linux/winkeynames.inc imports/linux/winkeynames.tsv |
  ssh -o BatchMode=yes "$HOST" "rm -rf ~/$D && mkdir -p ~/$D && tar -C ~/$D -xzf -" || { echo "INPUT_RUN FAIL no ssh/copy"; exit 2; }
ssh -o BatchMode=yes "$HOST" bash -s "$D" <<'REMOTE'
cd ~/$1 || exit 2
N="nice -n 10"; G="g++ -std=c++20 -O2 -g1 -Wall -Wno-unused-variable -pthread -Iclean/linux/native_player -Iimports/linux"
$N $G -c clean/linux/native_player/native_input.cpp -o ni.o && $N $G -c imports/linux/user_sdl.cpp -o us.o && $N $G -o input_test clean/linux/native_player/input_test.cpp ni.o us.o -ldl || { echo "INPUT_RUN FAIL build"; exit 1; }
export INPUT_DATA=clean/linux/native_player; XV="timeout 300 xvfb-run -a -n 200"
$N $XV ./input_test > run.txt 2>&1; rc=$?; cat run.txt | cut -c1-300
bad=""; [ $rc -eq 0 ] || bad="$bad real($rc)"
for p in key text grab keyup keyname; do
  NATIVE_INPUT_PLANT=$p $N $XV ./input_test --expect-fail > plant_$p.txt 2>&1; echo "plant $p: $(grep '^INPUT PLANT' plant_$p.txt) | $(grep '^  FAIL' plant_$p.txt | cut -c3-90 | tr '\n' '|')"
  grep -q '^INPUT PLANT CAUGHT' plant_$p.txt || bad="$bad plant_$p"
done
[ -z "$bad" ] && echo "INPUT_RUN PASS" || echo "INPUT_RUN FAIL$bad"
REMOTE
