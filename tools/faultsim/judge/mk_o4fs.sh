#!/bin/bash
# mk_o4fs.sh NN PATCH.py... (on big; poison1219 19.12): the judge objects o4fsNN from ONE recipe instead of hand steps.
#   ~/bsp_ci/agents/autocpp_judge/ora_fsNN = ora_fs28 (the last hand-patched source tree) + the given eps patches IN ORDER, compiled to o4fsNN (same g++ line as fd/lf/b26.sh),
#   and o4fsNN/SOURCE.txt = "base ora_fs28" + "<md5> <patch file name>" per patch. gate/judge_pin.py compares SOURCE.txt with the tree's patch files at gate U1, so a tree whose
#   build_judge.sh names o4fsNN but whose patches changed (or a big whose o4fsNN was never built) is caught, not silently judged with older rules.
# Why: the repo's build_judge.sh said o4fs30 from 18.12 on, big's deployed copy still said o4fs27; every gate since judged without the o4fs28..30 rules (gate1095 took the
#   difference for an rdtsc effect: 23 POISON-RDTSC rows).
# Use (local): scp the patches to big:~/bsp_ci/agents/autocpp_judge/eps_NN/ and run: ssh big 'bash ~/bsp_ci/agents/faultsim/builds/mk_o4fs.sh 31 eps_31/patch_x87depth.py eps_31/patch_blockpair.py eps_31/patch_allocopt.py eps_31/patch_poisonexe.py'
set -e
NN=$1; shift; JD=$HOME/bsp_ci/agents/autocpp_judge; A=$HOME/bsp_ci/agents/autocpp_ora; cd $JD
[ -d ora_fs28 ] || { echo "mk_o4fs: no $JD/ora_fs28"; exit 2; }
S=ora_fs$NN; O=o4fs$NN; T=$(mktemp -d $JD/.mk_o4fs_XXXX)
cp -r ora_fs28/. $T/; rm -f $T/*.err; echo "base ora_fs28" > $T/SOURCE.txt
for p in "$@"; do python3 $p $T | tail -1; echo "$(md5sum < $p | cut -c1-32) $(basename $p)" >> $T/SOURCE.txt; done
mkdir -p $T/o; F="-std=c++20 -I. -I$A/rt -I$A/rt_gcc -I$A -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -fno-aggressive-loop-optimizations -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fno-pie -O1"
bad=0; for f in batch cmp fakedev g_patch rt world; do ( cd $T && nice -n 10 g++ $F -c $f.cpp -o o/$f.o 2> $f.err ) & done; wait
for f in batch cmp fakedev g_patch rt world; do [ -s $T/o/$f.o ] || { echo "mk_o4fs: $f.cpp does not compile"; head -5 $T/$f.err; bad=1; }; done
[ $bad = 0 ] || { rm -rf $T; exit 1; }
rm -rf $S $O; mkdir $O; mv $T/o/*.o $O/; cp $T/SOURCE.txt $O/SOURCE.txt; rmdir $T/o; mv $T $S
echo "mk_o4fs: $O built ($(wc -l < $O/SOURCE.txt) source lines)"; cat $O/SOURCE.txt
