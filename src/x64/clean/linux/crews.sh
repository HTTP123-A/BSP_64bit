#!/bin/bash
# crews.sh [COMMANDS]: builds the gun crew test (tests/writer/crews_test.cpp) on pctest in the folder linux_sim.sh made there (LH_HOST=small LH_ORA=fn_ora_big
# LH_NAME=g3wpn, once), from this tree's weapons, names, tests; then runs COMMANDS (default: the test). LH_HOST=big|small, LH_NAME, LH_ORA as in linux_sim.sh.
C="$(cd "$(dirname "$0")/.." && pwd)"; cd "$C" || exit 2; ORA="${LH_ORA:-fn_ora_big}"; T="$C/../../../out/linux/crews"; mkdir -p "$T"
UB="${UB:-$C/../../../tools/autotest/ub.sh}"; [ -f "$UB" ] || UB="$MOD/tools/autotest/ub.sh"; [ -f "$UB" ] || { echo "INFRA: no ub.sh (set MOD)"; exit 2; }
WHAT="own/shared own/native64 own/ships own/*.h own/*.cpp"; [ -n "$QUICK" ] && WHAT=""       # QUICK=1: only the weapons, the names and the tests changed since the last run
tar -czf "$T/crews.tgz" own/weapons own/ai/*.h own/menu/hud_aim.h own/exe $WHAT tests/writer linux/crews.mk linux/crews_plants.py linux/linux_sim.mk || exit 1
bash "$UB" "${LH_HOST:-small}" "${LH_NAME:-g3wpn}" "ulimit -s unlimited; [ -d clean/gen_src ] || { echo 'INFRA: run linux_sim.sh once with the same LH_NAME'; exit 2; }
rm -rf newc && mkdir newc && tar -xzf crews.tgz -C newc && rsync -rc newc/ clean/ && rm -rf newc; cp clean/linux/linux_sim.mk .
rm -f crews; make -k -j6 -f clean/linux/crews.mk R=../$ORA crews > crews.log 2>&1 || { echo BUILD FAILED; grep -E 'error|Error' crews.log | head -40 | cut -c1-300; exit 1; }
export ORA_EXE=\$PWD/../$ORA/bsp_hybrid.exe LC_ALL=C; ${1:-nice -n 19 setarch -R ./crews crews; for t in isLineFree isBlocked mayShootAt; do setarch -R ./crews sight \$t; done; DDSHORE=1 setarch -R ./crews shore; CIWS=1 setarch -R ./crews ciws}" "$T/crews.tgz"
