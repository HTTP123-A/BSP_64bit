#!/bin/bash
# m2_stage.sh - on the main PC: stages the d3d9 facade's Linux build closure (d3d9/linux/l4_stage.py: d3d9/, renderer/linux, host sources, ...) of this
# tree to big ~/bsp_ci/agents/${LB_NAME:-lxm1}/l4 (as src/), where m2_build.sh builds it with L4's build_l4.sh. clean/gen_src (generated) and gen/ (fxc
# headers) come from L4's lane on big.
H="$(cd "$(dirname "$0")" && pwd)"; MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; T="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" | cut -d= -f2)";   # big, as ub.sh names it
 X64="$(cd "$H/../../.." && pwd)"; L="$(mktemp)"
(cd "$X64" && python -B d3d9/linux/l4_stage.py "$L" > /dev/null) || exit 1
grep -v '^x64/clean/gen_src/' "$L" | tar -C "$X64/.." -czf - -T - | ssh -o BatchMode=yes $T "mkdir -p ~/bsp_ci/agents/${LB_NAME:-lxm1}/l4 && tar -C ~/bsp_ci/agents/${LB_NAME:-lxm1}/l4 -xzmf -" || exit 1
echo "m2_stage: $(grep -vc '^x64/clean/gen_src/' "$L") files"; rm -f "$L"
