#!/bin/bash
# linux_pack.sh TREE LANE : on the A40: the package of a lane as m7_pack.sh build makes it, without the main PC (shader texts and cache = those already in agents/gm)
T=$1; export LB_NAME=$2 HOME=/dev/shm/ng2gm/home; export PATH=$HOME/bsp_ci/ccwrap:/dev/shm/ng2gm/bin:$PATH DXVK=$HOME/bsp_native/dxvk-pkg CPATH=$HOME/bsp_native/inc_extra GV=$HOME/bsp_native/tools/gv_prebuilt.sh M7_DXVK_LIBS=$HOME/bsp_native/dxvk-pkg/lib/x86_64-linux-gnu
L=$HOME/bsp_ci/agents/$LB_NAME; cd $L || exit 1
rm -rf linux_pkg; cp -r $T/tools/linux_pkg .; cp $T/src/x64/package/THIRD_PARTY_NOTICES.txt $T/tools/build/notices_check.py $T/src/x64/clean/linux/media/media.mk linux_pkg/; cp -r $T/src/x64/imports/films/bink64 linux_pkg/; rm -rf linux_pkg/bink64/obj
O=$(grep -o 'const OPT = "[^"]*"' $T/src/x64/d3d9/ring.cpp | cut -d'"' -f2); sed -i "s|^    OPT=\"[^\"]*\"|    OPT=\"$O\"|" linux_pkg/bsp.sh
for d in analysis_win shader_cache_tree; do [ -e $d ] || cp -a ../gm/$d .; done
printf 'tree %s\ngen %s\nguest %s\nboot_rows %s\nrenderer tree_%s\ncore_a %s\nrows_a %s\n' "$(cat $T/TREE.txt)" "$(cat core/gen_hash.txt)" "$(sha256sum bsp_guest.exe | cut -c1-16)" unread "$(sha256sum r4/r4core.o | cut -c1-16)" "$(sha256sum core/core.a | cut -c1-16)" "$(sha256sum rows/rows.a | cut -c1-16)" > lane_stamp.txt
cd x64 && bash clean/linux/boot/m7_build.sh
