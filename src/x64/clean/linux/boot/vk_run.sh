#!/bin/bash
# (big: NATIVE_GPU=llvmpipe, never big's own GPU)
# vk_run.sh - plan L1: the Vulkan driver and the guest's memory. Builds vk_probe / vk_probe_a40 on big (rt_run.sh's build folder), runs
#   big (lavapipe): map, after;  A40 (NVIDIA, ~/bsp_farm/linux_p_boot, nice 19, NATIVE_GPU=A40): map, after, before, and the plant blind (before --expect-fail).
# Lines to read: "VK MAP (...)" with the regions the driver took below 4 GB, "VK PASS" (after), "VK PLANT CAUGHT|MISSED".
#   bash src/x64/clean/linux/boot/vk_run.sh   (from the worktree root)
H="$(cd "$(dirname "$0")" && pwd)"; X64="$(cd "$H/../../.." && pwd)"
MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; NAME="${LB_NAME:-linux_p_boot}"
. "$H/play_guard.sh" || exit 75   # 23.12: nothing starts on big while the owner plays on its desktop (play_guard.sh)
read BIG A40 < "${G:-C:/BSP/g2d_wt}/out/a40_ssh.txt" || { echo "INFRA: no a40_ssh.txt"; exit 2; }
S="$(mktemp -d)"; mkdir -p "$S/x64/clean/linux/native_player"
cp -r "$X64/runtime" "$S/x64/"; cp -r "$X64/clean/linux/boot" "$X64/clean/linux/native" "$S/x64/clean/linux/"; cp "$X64/clean/linux/native_player/glibc_compat.cpp" "$S/x64/clean/linux/native_player/"
bash "$MOD/tools/autotest/ub.sh" big "$NAME" "cd x64 && make -j8 -f clean/linux/boot/boot.mk vk_probe vk_probe_a40 > vk_make.log 2>&1 || { echo 'VK BUILD FAILED'; grep -E 'error' vk_make.log | head -20 | cut -c1-250; exit 1; }
objdump -T vk_probe_a40 | grep -E 'GLIBC_2\.(3[6-9]|[4-9][0-9])' && { echo 'VK INFRA: vk_probe_a40 needs a newer glibc than 2.35'; exit 2; }
echo '== big (lavapipe)'; NATIVE_GPU=llvmpipe LP_NUM_THREADS=4 nice -n 10 ./vk_probe map | grep -v '^log:'; NATIVE_GPU=llvmpipe LP_NUM_THREADS=4 nice -n 10 ./vk_probe after | grep -vE '^log: guest memory: reserved'
X='ssh -o BatchMode=yes -o ConnectTimeout=20'
\$X $A40 'mkdir -p ~/bsp_farm/$NAME' < /dev/null && scp -q -o BatchMode=yes vk_probe_a40 $A40:bsp_farm/$NAME/vk_probe < /dev/null || { echo 'VK INFRA: a40 not reachable'; exit 2; }
\$X $A40 'cd ~/bsp_farm/$NAME && echo == A40 && NATIVE_GPU=A40 nice -n 19 ./vk_probe map | grep -v ^log:; NATIVE_GPU=A40 nice -n 19 ./vk_probe after | grep -vE \"^log: guest memory: reserved\"; NATIVE_GPU=A40 nice -n 19 ./vk_probe before | grep -E \"FAIL|PASS\"; BOOT_RT_PLANT=blind NATIVE_GPU=A40 nice -n 19 ./vk_probe before --expect-fail | grep -E \"FAIL|PLANT\"' < /dev/null" "$S/x64" > "$S/out.txt" 2>&1
r=$?; cat "$S/out.txt"; rm -rf "$S"; exit $r
