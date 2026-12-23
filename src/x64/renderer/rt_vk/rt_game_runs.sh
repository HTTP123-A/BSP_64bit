#!/bin/bash
# rt_game_runs.sh - RT phase 2 (22.12; 23.12: i_ef0 / i_ef2 / i_ef3 = rt_eflush=0 / 2 / 3, i_dyn1 / i_chkd1 = rt_dyn=1 (dynamic vertex buffers) for the A/B; phase 5: i_q0w0 / i_q1w0 / i_chkw0 / u_q0w0 = rt_worker=0 for comparison, i_race = race plant rt_plant=4): the in-game RT sun-shadow runs on big (M5 GPU runner, hidden Xvfb, audio off).
# Run from the staged lane (x64/) after m2_build.sh with R4_OWN=1:  bash renderer/rt_vk/rt_game_runs.sh [name ...]
# Each run: m5_gpu.sh run_<name> <mission> <seconds> 300 with M5_OPT_EXTRA = its options; VRAM of the game process sampled every 2 s.
set -u
runs=(
  "u_off   USN05 rt=0,gpu_file=gpu.csv,gpu_clock=20"
  "u_q0    USN05 rt=1,rt_check=3734,gpu_file=gpu.csv,gpu_clock=20"
  "u_q1    USN05 rt=1,rt_q=1,rt_check=3734,gpu_file=gpu.csv,gpu_clock=20"
  "u_q0rt  USN05 rt=1,rt_mix=0,rt_check=3734,gpu_file=gpu.csv,gpu_clock=20"
  "u_q1rt  USN05 rt=1,rt_q=1,rt_mix=0,gpu_file=gpu.csv,gpu_clock=20"
  "u_plt   USN05 rt=1,rt_check=3734,rt_plant=1"
  "u_noext USN05 rt=1,rt_plant=2"
  "u_lowvr USN05 rt=1,rt_plant=3"
  "i_off   IJN11 rt=0,gpu_file=gpu.csv,gpu_clock=20"
  "i_q0    IJN11 rt=1,gpu_file=gpu.csv,gpu_clock=20"
  "i_q1    IJN11 rt=1,rt_q=1,gpu_file=gpu.csv,gpu_clock=20"
  "i_chk   IJN11 rt=1,rt_check=1500"
  "i_plt   IJN11 rt=1,rt_check=1500,rt_plant=1"
  "i_far0  IJN11 rt=1,rt_check=1500,rt_far=0"
  "i_q1nm  IJN11 rt=1,rt_q=1,rt_motion=0,gpu_file=gpu.csv,gpu_clock=20"
  "i_q1chk IJN11 rt=1,rt_q=1,rt_check=1500"
  "i_q0w0  IJN11 rt=1,rt_worker=0,gpu_file=gpu.csv,gpu_clock=20"
  "i_q1w0  IJN11 rt=1,rt_q=1,rt_worker=0,gpu_file=gpu.csv,gpu_clock=20"
  "i_chkw0 IJN11 rt=1,rt_check=1500,rt_worker=0"
  "i_race  IJN11 rt=1,rt_check=1500,rt_plant=4"
  "u_q0w0  USN05 rt=1,rt_worker=0,rt_check=3734,gpu_file=gpu.csv,gpu_clock=20"
  "i_ef0   IJN11 rt=1,rt_eflush=0,gpu_file=gpu.csv,gpu_clock=20"
  "i_ef2   IJN11 rt=1,rt_eflush=2,gpu_file=gpu.csv,gpu_clock=20"
  "i_ef3   IJN11 rt=1,rt_eflush=3,gpu_file=gpu.csv,gpu_clock=20"
  "i_dyn1  IJN11 rt=1,rt_dyn=1,gpu_file=gpu.csv,gpu_clock=20"
  "i_chkd1 IJN11 rt=1,rt_check=1500,rt_dyn=1"
  "i_q0b   IJN11 rt=1,gpu_file=gpu.csv,gpu_clock=20"
)
want=" ${*:-} "
for r in "${runs[@]}"; do
  set -- $r; n=$1; m=$2; o=$3
  [ "$want" != "  " ] && [[ "$want" != *" $n "* ]] && continue
  rm -rf "run_$n"
  ( while sleep 2; do nvidia-smi --query-compute-apps=pid,process_name,used_memory --format=csv,noheader 2>/dev/null; nvidia-smi 2>/dev/null | grep -E 'bsp_boot|bsp_guest' ; done ) > "vram_$n.txt" &
  vp=$!
  LB_NAME=rt_vk SHOT_CLOCK=30 SHOTS=3734 M5_OPT_EXTRA=$o bash clean/linux/boot/m5_gpu.sh "run_$n" "$m" 70 300 > "m5_$n.txt" 2>&1
  kill $vp 2>/dev/null; wait $vp 2>/dev/null
  vr=$(grep -oE '[0-9]+MiB' "vram_$n.txt" | tr -d MiB | sort -n | tail -1)
  echo "== $n $m $o"; tail -1 "m5_$n.txt"; echo "VRAM game process max ${vr:-?} MiB"
  grep -hE "RT skipped|RT on|RT: |RT unavailable|unavailable|RT GAME|RT DISTANCE|gpuprof summary|gpuprof   (total|world|shadow)" "run_$n/r4lib.log" 2>/dev/null | cut -c15-330 | head -8
  grep -hE "last 600|RT CPU|RT RACE|RT geometry" "run_$n/r4lib.log" 2>/dev/null | tail -5 | cut -c15-460
done
