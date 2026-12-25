#!/bin/bash
# rt_run.sh - builds and runs rt_test (plan L1: boot.exe's guest memory on Linux) on big: RT PASS, RT PASS (low), RT PLANT CAUGHT twice.
#   bash src/x64/clean/linux/boot/rt_run.sh        (from the worktree root; build folder on big: ~/bsp_ci/agents/${LB_NAME:-linux_p_boot})
# Exit 0 = the build and the runs went; read the lines (the coordinator greps RT PASS and RT PLANT CAUGHT).
H="$(cd "$(dirname "$0")" && pwd)"; X64="$(cd "$H/../../.." && pwd)"
MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; NAME="${LB_NAME:-linux_p_boot}"
. "$H/play_guard.sh" || exit 75   # 23.12: nothing starts on big while the owner plays on its desktop (play_guard.sh)
S="$(mktemp -d)"; mkdir -p "$S/x64/clean/linux"
cp -r "$X64/runtime" "$S/x64/"; cp -r "$X64/clean/linux/boot" "$X64/clean/linux/native" "$S/x64/clean/linux/"
bash "$MOD/tools/autotest/ub.sh" big "$NAME" "cd x64 && rm -f rt_test && make -j8 -f clean/linux/boot/boot.mk rt_test > rt_make.log 2>&1 || { echo 'RT BUILD FAILED'; grep -E 'error' rt_make.log | head -20 | cut -c1-250; exit 1; }
nice -n 10 ./rt_test | grep -vE '^log: guest memory: reserved'; nice -n 10 ./rt_test low | tail -2; BOOT_RT_PLANT=blind nice -n 10 ./rt_test --expect-fail | tail -1; BOOT_RT_PLANT=nohole nice -n 10 ./rt_test --expect-fail | tail -1" "$S/x64" > "$S/out.txt" 2>&1
r=$?; cat "$S/out.txt"; rm -rf "$S"
[ $r = 0 ] || exit 1
