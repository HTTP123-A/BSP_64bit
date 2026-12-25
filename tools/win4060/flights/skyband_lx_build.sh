#!/bin/bash
# skyband_lx_build.sh (on big) - a TEST bsp_native of the L20.11 lane (l2011) with this branch's renderer file(s): the lane's x64 / l4 copied
# to ~/bsp_ci/agents/skyband/lx (core / rows linked read only), the given files over l4's staged copy, m2_build.sh with m7's package link
# (glibc 2.35 shim, static libstdc++, no rpath: the package's bsp.sh sets LD_LIBRARY_PATH). Never touches l2011. Usage: skyband_lx_build.sh FILE...
#   FILE = path under x64/ (e.g. renderer/src/host_dx11/bsp_r4host.cpp), already copied to ~/bsp_ci/agents/skyband/lx_src/FILE
set -e
B=$HOME/bsp_ci/agents; L=$B/skyband/lx; S=$B/skyband/lx_src
[ -d $L/x64 ] || { mkdir -p $L; cp -a $B/l2011/x64 $L/x64; cp -a $B/l2011/l4 $L/l4; ln -sfn $B/l2011/core $L/core; ln -sfn $B/l2011/rows $L/rows; mkdir -p $L/r4; }
for f in "$@"; do cp $S/$f $L/l4/x64/$f; [ -d $(dirname $L/x64/$f) ] && cp $S/$f $L/x64/$f; echo "lx: $f from this branch"; done
cd $L/x64
nice -n 10 gcc -std=c11 -O2 -fPIC -fvisibility=hidden -c clean/linux/boot/glibc235_shim.c -o o/glibc235_shim.o
rm -f bsp_boot_rows; M2_RPATH= M2_LINK_EXTRA="$PWD/o/glibc235_shim.o -static-libstdc++ -static-libgcc -Wl,--wrap=fmod -Wl,--wrap=fmodf" bash clean/linux/boot/m2_build.sh
ls -la bsp_boot_rows; grep -aoE 'BSP_R4_SRC_ID=[0-9a-f]{16}' bsp_boot_rows | head -1; grep -ac "fog skirt: on" bsp_boot_rows
