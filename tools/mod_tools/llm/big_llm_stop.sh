#!/bin/bash
# HOST-SIDE (big). Stop the CPU llama-server tmux session.
tmux kill-session -t bsp_llm_cpu 2>/dev/null && echo stopped || echo "not running"
pkill -u "$USER" -x llama-server 2>/dev/null; true
