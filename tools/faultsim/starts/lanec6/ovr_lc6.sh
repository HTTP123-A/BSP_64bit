#!/bin/bash
# lc6_ovr.sh OUTDIR RELPATH...: compile changed C++ files (lc6/ovr/<RELPATH under clean/>) with the judge's flags against the B10.39 judge tree (read only) and write
# builds/OUTDIR/objs_lc6.txt = objs.txt with those objects replaced (relink.sh uses it). laneC6 17.12.
set -e; OD=~/bsp_ci/agents/faultsim/builds/$1; shift; F0=~/bsp_ci/agents/faultsim/builds/g_fe5aa69d2; A=$HOME/bsp_ci/agents/autocpp_ora; E=$HOME/bsp_ci/agents/laneE_scene; S=~/bsp_ci/agents/faultsim/lc6/ovr
mkdir -p $OD/ovr_o; cp $F0/objs.txt $OD/objs_lc6.txt
for R in "$@"; do src=$S/$R; d=$(dirname $R); o=$OD/ovr_o/$(echo $R | sed "s|/|_|g; s|\.cpp$|.o|"); obj=o/$(echo clean/$R | sed "s|^clean/||; s|/|_|g; s|\.cpp$|.o|")
  ( cd $F0; F="-std=c++20 -I$A/rt_gcc -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -fno-aggressive-loop-optimizations -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fpermissive -fno-pie -O1 -ftrivial-auto-var-init=pattern -include $E/std_first.h -include $A/rt_gcc/pre_gcc.h -include clean/pre_x64.h -Iclean/$d -Iclean -I. -Igs/src -Igs/src/modules/lua_cpp -Igs/src/modules/gui -Igs/src/modules/render_core -Igs/src/modules/ocean/include"
    nice -n 19 g++ $F -c $src -o $o ) && echo "ok $R" || { echo "BAD $R"; exit 1; }
  if grep -q "^$obj$" $OD/objs_lc6.txt; then sed -i "s|^$obj$|$o|" $OD/objs_lc6.txt; else n=$(grep -n "^o/own_generated_" $OD/objs_lc6.txt | head -1 | cut -d: -f1); sed -i "${n}i $o" $OD/objs_lc6.txt; echo "added $o"; fi; done
