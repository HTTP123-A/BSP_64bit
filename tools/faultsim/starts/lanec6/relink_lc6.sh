#!/bin/bash
# lc6_relink.sh SETDIR OUTDIR: the B10.39 judge (g_fe5aa69d2) relinked with extra start states SETDIR/*.cpp (compiled like lane C's setjob_lc.py). laneC6 17.12.
set -e; SD=$(readlink -f $1); OD=$2; F0=~/bsp_ci/agents/faultsim/builds/g_fe5aa69d2; JD=~/bsp_ci/agents/autocpp_judge; A=~/bsp_ci/agents/autocpp_ora; B=$JD/fix/base
F="-std=c++20 -I$A/rt -I$A/rt_gcc -I$A -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -fno-aggressive-loop-optimizations -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fno-pie -O1 -DAUTOCPP_JUDGE"
cd $SD; for f in *.cpp; do o=${f%.cpp}.o; [ -f $o ] && [ $o -nt $f ] && continue; nice -n 19 g++ $F -I$B/ora4 -c $f -o $o 2> $f.err && echo ok $f || { echo BAD $f; grep error $f.err | head -3; rm -f $o; }; done
mkdir -p ~/bsp_ci/agents/faultsim/builds/$OD; cd ~/bsp_ci/agents/faultsim/builds/$OD
for x in o o_cov_trap objs.txt stubs.o defsym.txt; do [ -e $x ] || ln -s $F0/$x $x; done; ln -f $F0/results.txt results.txt 2>/dev/null || true
O=$JD/o4fs16; AO=$A/o; CORE_A=~/bsp_ci/agents/faultsim/core_g2e6daa8a7b7_1216/core_trap.a
nice -n 19 g++ -no-pie -static -Wl,-Ttext-segment=0x60000000 -o judge.new $(cat $( [ -f objs_lc6.txt ] && echo objs_lc6.txt || echo objs.txt)) ~/bsp_ci/agents/faultsim/fix_o/*.o stubs.o $(cat defsym.txt) $JD/fsset/*.o $(ls $SD/*.o) o_cov_trap/*.o $O/g_patch.o $O/cmp.o $O/rt.o $O/world.o $AO/uc.o $O/batch.o -Wl,--whole-archive $CORE_A -Wl,--no-whole-archive -Wl,--allow-multiple-definition -ldl -lpthread -Wl,--no-demangle > link.log 2>&1 && mv judge.new judge && echo "linked $(ls $SD/*.o | wc -l) extra start states" || { echo LINK FAILED; tail -5 link.log; }
