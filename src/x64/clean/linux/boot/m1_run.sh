#!/bin/bash
# m1_run.sh - plan M1 join (linux_m1): stages src/x64's Linux boot sources to big (~/bsp_ci/agents/${LB_NAME:-lxm1}/x64; core/, rows/ and
# bsp_guest.exe made once there from L1's lane) and runs one command in x64/ (nice 10). Every run stays hidden: no window, audio off.
#   bash src/x64/clean/linux/boot/m1_run.sh 'make -j14 -f clean/linux/boot/boot.mk CORE=../core/core.a bsp_boot'
H="$(cd "$(dirname "$0")" && pwd)"; X64="$(cd "$H/../../.." && pwd)"
MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; NAME="${LB_NAME:-lxm1}"
. "$H/play_guard.sh" || exit 75   # 23.12: nothing starts on big while the owner plays on its desktop (play_guard.sh)
S="$(mktemp -d)"; mkdir -p "$S/x64/clean/linux" "$S/x64/boot" "$S/x64/patches"
cp -r "$X64/runtime" "$X64/eh" "$X64/imports" "$S/x64/"; cp "$X64/boot/hooks.cpp" "$X64/boot/engine_log.cpp" "$S/x64/boot/" 2>/dev/null
cp "$X64/patches/check.cpp" "$X64/patches/image_id.h" "$X64/patches/image_sites.inc" "$S/x64/patches/"; cp "$X64/PATCHES.tsv" "$S/x64/"
mkdir -p "$S/x64/clean/own/shared"; cp "$X64/clean/lowstack.h" "$X64/clean/jobs.h" "$X64/clean/jobs.cpp" "$X64/clean/perf_threads.h" "$X64/clean/late_fault.h" "$S/x64/clean/"; cp "$X64/clean/own/shared/os_sync.h" "$X64/clean/own/shared/handles.h" "$X64/clean/own/shared/word_watch.h" "$S/x64/clean/own/shared/"
mkdir -p "$S/x64/clean/own/exe"; cp "$X64/boot/attack_trace.h" "$S/x64/boot/"; cp "$X64/clean/own/shared/attack_trace.h" "$S/x64/clean/own/shared/"; cp "$X64/clean/own/exe/addresses.h" "$S/x64/clean/own/exe/"   # test_linux.cpp: attack_trace=1
mkdir -p "$S/x64/renderer/src/shared"; cp "$X64/renderer/src/shared/ui_layer.h" "$S/x64/renderer/src/shared/"   # imports/picker.h (tests/lx_stage checks that nothing is missing here)
for d in boot native native_player media; do [ -d "$X64/clean/linux/$d" ] && cp -r "$X64/clean/linux/$d" "$S/x64/clean/linux/"; done
[ -n "$M1_EXTRA" ] && for p in $M1_EXTRA; do mkdir -p "$S/x64/$(dirname "$p")"; cp -r "$X64/$p" "$S/x64/$(dirname "$p")/"; done
bash "$MOD/tools/autotest/ub.sh" big "$NAME" "cd x64 && export PATH=\$HOME/bsp_ci/ccwrap:\$PATH SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=offscreen G64_GUEST=\$HOME/bsp_ci/agents/$NAME/bsp_guest.exe; unset DISPLAY WAYLAND_DISPLAY; $1" "$S/x64" > "$S/out.txt" 2>&1
r=$?; cat "$S/out.txt"; rm -rf "$S"; exit $r
