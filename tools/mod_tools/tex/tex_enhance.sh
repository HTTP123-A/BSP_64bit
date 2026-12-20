#!/bin/bash
# tex_enhance.sh <in_dir> <out_dir> [--scale 2|4] [--max 1024|2048] [--mode enhance|downscale] [--model x2plus|x4plus|general]
# Runs on the shared A40 host ONLY on GPU 2, nice 19. Lives in ~/bsp_farm/texenh. No sudo, no cron, no services.
set -e
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
[ $# -ge 2 ] || { sed -n '2,3p' "$0"; exit 1; }
export CUDA_VISIBLE_DEVICES=2          # GPUs 0,1 = coding LLM, never touch
export OMP_NUM_THREADS=4 MKL_NUM_THREADS=4
export TMPDIR=/dev/shm/bsp_farm/tmp; mkdir -p "$TMPDIR"
exec nice -n 19 "$HERE/venv/bin/python" -I "$HERE/tex_enhance.py" "$@"
