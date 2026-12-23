#!/bin/bash
# l4_a40.sh "CMD" (linux_p L4) - from big's ~/bsp_ci/agents/linux_p_l4: copies the staged sources, gen/, analysis/, golden/, the Vulkan headers and (once)
# the trace to the A40 machine ~/bsp_farm/linux_p_l4, builds there (gcc 11, glibc 2.35, against ~/bsp_farm/linux_native/dxvk) and runs CMD (nice 19).
A40="${A40:-${A40_SSH:-$(cat ~/.bsp_a40_alias 2>/dev/null || echo a40)}}"; R="bsp_farm/linux_p_l4"; X="ssh -o BatchMode=yes $A40"
$X "mkdir -p ~/$R/vk" || exit 2
tar -czf - x64 shared gen golden | $X "cd ~/$R && tar -xzmf -" || exit 2   # m: sources get the time of arrival (make-like rebuild)
tar -czf - analysis | $X "cd ~/$R && tar -xzf -" || exit 2                  # not m: the renderer takes a .cso older than its .hlsl for stale and compiles it (a miss on Linux)
tar -C /mnt/bspfast/bsp_native/src/dxvk-3.2.1/include/vulkan/include -czf - . | $X "tar -xzf - -C ~/$R/vk" || exit 2
$X "[ -s ~/$R/trace.rec ]" || cat ~/bsp_ci/agents/linuxhost/traces/trace.rec | $X "cat > ~/$R/trace.rec" || exit 2
$X "cd ~/$R && renice -n 19 \$\$ > /dev/null; export DXVK=\$HOME/bsp_farm/linux_native/dxvk VK=\$HOME/$R/vk TRACE=\$HOME/$R/trace.rec J=8; R4=1 nice -n 19 bash x64/d3d9/linux/build_l4.sh > build.txt 2>&1 || { tail -30 build.txt; exit 1; }; tail -2 build.txt; $1"
