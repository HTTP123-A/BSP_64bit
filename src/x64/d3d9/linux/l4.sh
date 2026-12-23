#!/bin/bash
# l4.sh "CMD" (linux_p L4, from the repo root on the main PC): stages the files of l4_stage.py to big ~/bsp_ci/agents/linux_p_l4 and runs CMD there
# (default: build_l4.sh). The ssh login of big: BIG_SSH, else the first field of SSH_LIST (the coordinator's a40_ssh.txt). Needs clean/gen_src (python -B src/x64/clean/port.py overlay, run once).
H="$(cd "$(dirname "$0")" && pwd)"; X="$H/../.."; S="$X/.."; T="${BIG_SSH:-$(awk 'NR==1{print $1}' "${SSH_LIST:-/c/BSP/g2d_wt/out/a40_ssh.txt}")}"; L=bsp_ci/agents/${L4_NAME:-linux_p_l4}
[ -d "$X/clean/gen_src" ] || (cd "$X/clean" && python -B port.py overlay > /dev/null) || { echo "L4 INFRA: port.py overlay failed"; exit 2; }
LST="$(mktemp)"; (cd "$X" && python -B d3d9/linux/l4_stage.py "$LST") || exit 2
ssh -o BatchMode=yes $T "mkdir -p ~/$L" || exit 2
tar -C "$S" -czf - -T "$LST" | ssh -o BatchMode=yes $T "tar -xzmf - -C ~/$L" || exit 2; rm -f "$LST"
ssh -o BatchMode=yes $T "cd ~/$L && renice -n 10 \$\$ > /dev/null; ${1:-bash x64/d3d9/linux/build_l4.sh}"
