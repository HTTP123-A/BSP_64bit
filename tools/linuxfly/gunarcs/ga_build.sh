#!/bin/bash
# ga_build.sh OUT FILES.tgz - on the A40: changed files (paths from src/x64) into the job's own copy of a lane (cp -a ng2msl_l ng2msl_guns_l), build, package kept as OUT
# old program = the lane + the trace line only (gun_fire.h traceShot, test_linux.cpp, attack_trace.h, addresses.h); new = the same + own/weapons/sectors.h
export HOME=/dev/shm/t2home DXVK=/dev/shm/t2home/bsp_native/dxvk-pkg CPATH=/dev/shm/t2home/bsp_native/inc_extra GV=/dev/shm/t2home/bsp_native/tools/bin/glslangValidator
export LB_NAME=ng2msl_guns_l M7_DXVK_LIBS=$HOME/bsp_native/dxvk-pkg/lib/x86_64-linux-gnu PATH=$HOME/bsp_ci/ccwrap:$PATH; D=$HOME/bsp_ci/agents; L=$D/ng2msl_guns_l; T=$(mktemp -d); tar xzf $2 -C $T
cd $L || exit 1; renice -n 19 $$ > /dev/null
(cd $T && find . -type f) | while read -r f; do case $f in ./clean/own/*) mkdir -p rows/$(dirname $f); cmp -s $T/$f rows/$f || { cp $T/$f rows/$f; touch rows/$f; echo "rows $f"; };; esac
  case $f in ./clean/linux/*|./boot/attack_trace.h|./clean/own/shared/attack_trace.h|./clean/own/exe/addresses.h) mkdir -p x64/$(dirname $f); cmp -s $T/$f x64/$f || { cp $T/$f x64/$f; touch x64/$f; echo "x64 $f"; };; esac; done
rm -rf pkg
(cd rows && make -j24 -f rows.mk rows.a > rows_make.log 2>&1) || { echo "MK FAIL rows"; grep -m8 -E "error" rows/rows_make.log; exit 1; }
sed -i "s/^rows_a .*/rows_a $(sha256sum rows/rows.a | cut -c1-16)/" lane_stamp.txt; cd x64; bash clean/linux/boot/m7_build.sh > ../m7.log 2>&1; r=$?; tail -4 ../m7.log; grep -m5 "error" m2_make.log; [ $r = 0 ] && [ -x ../pkg/bsp.sh ] || { echo "MK FAIL m7 $r"; exit 1; }
rm -rf $D/ng2msl_guns/$1; cp -a ../pkg $D/ng2msl_guns/$1; echo "MK OK $1 $(sha256sum $D/ng2msl_guns/$1/bin/bsp_native | cut -c1-16)"
