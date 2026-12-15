#!/bin/bash
# one boot round: add the functions named on the command line, translate, build, run. usage: go.sh [VA ...]
cd "$(dirname "$0")"; for v in "$@"; do grep -qi "^$v" lifter/extra_vas.txt || echo "$v run" >> lifter/extra_vas.txt; done
python -B lifter/gen_more.py
python -B build.py 2>&1 | tail -${BT:-6} | cut -c1-900 || exit 1
timeout ${T:-60} ./boot.exe > obj/run.txt 2>&1; echo "exit $?"; cut -c1-${W:-420} obj/run.txt | tail -n +10 | tail -${N:-40}
