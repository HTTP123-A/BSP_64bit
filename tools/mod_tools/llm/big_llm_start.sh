#!/bin/bash
# HOST-SIDE (big). Start llama.cpp server (Qwen3-Coder-30B-A3B Q4_K_M, CPU) in tmux session bsp_llm_cpu.
# 127.0.0.1:8766 only, nice 19, 8 threads max. Run by hand; no cron/systemd. Owner approval 19/12.
B=$HOME/llm
PORT=${PORT:-8766}
if tmux has-session -t bsp_llm_cpu 2>/dev/null; then echo "already running (tmux bsp_llm_cpu)"; exit 0; fi
tmux new-session -d -s bsp_llm_cpu "cd $B; nice -n 19 $B/llama.cpp/build/bin/llama-server \
 -m $B/models/Qwen3-Coder-30B-A3B-Instruct-Q4_K_M.gguf --alias qwen3-coder-cpu \
 --host 127.0.0.1 --port $PORT -t 8 -tb 8 -c 16384 -np 1 --jinja 2>&1 | tee $B/serve.log; echo exited; sleep 3600"
echo "started in tmux bsp_llm_cpu; log $B/serve.log (ready when 'server is listening')"
