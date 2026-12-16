# regress_A.sh [JUDGE_DIR=dir] [SWITCHES=replace.ini: the bodies the game runs, else lane C's choice ORA_ONLY]: regression test #1 of fault sim A (the lane C quit crash, 0xBCCB20 zalloc without edx). compress() 0xBC9610 of real game files
# (realdata/setup_BC9610.cpp, FS_DATA=zdata) with every G20 body (--all, ORA_ONLY) under the guarded heap. Bodies with the bug: OVERRUN by the C++
# (first writer send_tree 0xBCE270, block made by zalloc 0xBCCDA0) -> exit 1. Bodies with lane C's fix (lanec2 85e46288c) must give no CPP row -> exit 0.
cd ~/bsp_ci/agents/faultsim || exit 2; J=${JUDGE_DIR:-$HOME/bsp_ci/agents/autocpp_judge/fsall}; echo BC9610 > z.lst; rm -f out/regA.fs
env ORA=$J/judge ORA_GUARD=1 ORA_GUARD_BT=1 ORA_FS_OUT=$PWD/out/regA.fs ${SWITCHES:+ORA_SWITCHES=$SWITCHES} $([ -z "$SWITCHES" ] && echo ORA_ONLY=$PWD/out/allsel_fsall.only) FS_DATA=$PWD/zdata nice -n 19 python3 orabatch.py --list z.lst -j 1 --timeout 800 --n 12 --tol 1e-5 --all | head -1 | cut -c1-200
n=$(grep -c "	CPP	" out/regA.fs 2>/dev/null); echo "C++-only heap findings: ${n:-0}"; [ "${n:-0}" = 0 ]
