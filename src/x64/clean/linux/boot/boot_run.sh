#!/bin/bash
# boot_run.sh - plan L1 on big (~/bsp_ci/agents/${LB_NAME:-linux_p_boot}): stages runtime/, eh/, clean/lowstack.h, clean/linux/{boot,native},
# rebuilds the translation core (core/: game_core/gen with g++, made once by hand from a Windows build's out/core_*/game_core/gen) when its
# headers changed, links boot_probe and runs it. G64_GUEST: bsp_guest.exe on big (copied once from out/bin; it stays on the owner's machines).
#   bash src/x64/clean/linux/boot/boot_run.sh        (LB_GEN=.../game_core/gen to send a new translation; last made from w/b205 B20.5, 22.12)
H="$(cd "$(dirname "$0")" && pwd)"; X64="$(cd "$H/../../.." && pwd)"
MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; NAME="${LB_NAME:-linux_p_boot}"
. "$H/play_guard.sh" || exit 75   # 23.12: nothing starts on big while the owner plays on its desktop (play_guard.sh)
S="$(mktemp -d)"; mkdir -p "$S/stage_x64/clean/linux"
cp -r "$X64/runtime" "$X64/eh" "$S/stage_x64/"; mkdir -p "$S/stage_x64/boot" "$S/stage_x64/patches"; cp "$X64/boot/hooks.cpp" "$S/stage_x64/boot/"; cp "$X64/patches/check.cpp" "$X64/patches/image_id.h" "$X64/patches/image_sites.inc" "$S/stage_x64/patches/"; cp "$X64/PATCHES.tsv" "$S/stage_x64/"; cp "$X64/clean/lowstack.h" "$S/stage_x64/clean/"; cp -r "$X64/clean/linux/boot" "$X64/clean/linux/native" "$S/stage_x64/clean/linux/"
# the staged copy replaces x64/ but keeps its objects (x64/o) and test programs, so make rebuilds only what changed
# LB_GEN=<a Windows build's out/core_*/game_core/gen>: send that translation (9 MB packed) to core/gen first
if [ -n "$LB_GEN" ]; then read BIG A40 < "${G:-C:/BSP/g2d_wt}/out/a40_ssh.txt" || exit 2
  tar -C "$(dirname "$LB_GEN")" -cz gen | ssh -o BatchMode=yes $BIG "mkdir -p ~/bsp_ci/agents/$NAME/core && cd ~/bsp_ci/agents/$NAME/core && rm -rf gen o core.a && tar -xz" || exit 1; fi
bash "$MOD/tools/autotest/ub.sh" big "$NAME" "mkdir -p x64 core && cp -r stage_x64/. x64/ && rm -rf stage_x64 && cp x64/clean/linux/boot/core.mk core/core.mk
( cd core && nice -n 10 make -j14 -f core.mk core.a > make.log 2>&1 ) || { echo 'CORE BUILD FAILED'; grep '^FAIL' -A3 core/make.log | head; exit 1; }
cd x64 && nice -n 10 make -j14 -f clean/linux/boot/boot.mk CORE=../core/core.a boot_probe eh_test bsp_boot > boot_make.log 2>&1 || { echo 'BOOTP LINK FAILED:'; rm -f boot_probe_undefined.txt.old; grep -E ' error' boot_make.log | head -10 | cut -c1-250; [ -f boot_probe_undefined.txt ] && { echo \"undefined symbols: \$(wc -l < boot_probe_undefined.txt)\"; head -60 boot_probe_undefined.txt; }; exit 1; }
G64_GUEST=\$HOME/bsp_ci/agents/$NAME/bsp_guest.exe nice -n 10 timeout 120 ./boot_probe 2>&1 | grep -vE 'reserved [0-9A-F]+ \+' | tail -40
# plant: an image whose base is not 0x400000 must stop in load_image, not run
python3 -c \"import struct,sys; b=bytearray(open(sys.argv[1],'rb').read()); o=struct.unpack_from('<I',b,60)[0]+24+28; struct.pack_into('<I',b,o,0x500000); open('plant_guest.exe','wb').write(b)\" \$HOME/bsp_ci/agents/$NAME/bsp_guest.exe
G64_GUEST=plant_guest.exe nice -n 10 timeout 60 ./boot_probe > plant_probe.txt 2>&1; grep -q 'STOP: unexpected image' plant_probe.txt && ! grep -q 'BOOTP PASS' plant_probe.txt && echo 'BOOTP PLANT CAUGHT' || { echo 'BOOTP PLANT MISSED'; tail -3 plant_probe.txt; }; rm -f plant_guest.exe
export G64_GUEST=\$HOME/bsp_ci/agents/$NAME/bsp_guest.exe; nice -n 10 timeout 120 ./eh_test 2>&1 | grep -vE 'reserved [0-9A-F]+ \\+|^\\[' | tail -30
BOOT_EH_PLANT=nosig nice -n 10 timeout 60 ./eh_test > plant_eh.txt 2>&1; r=\$?; grep -q 'EH PASS' plant_eh.txt || [ \$r = 0 ] && echo \"EH PLANT MISSED (exit \$r)\" || echo \"EH PLANT CAUGHT (exit \$r, no EH PASS)\"
mkdir -p run && cd run && cp ../PATCHES.tsv . && G64_LIMIT=60 nice -n 10 timeout 120 ../bsp_boot > boot.txt 2>&1; echo \"bsp_boot exit \$?\"; grep -vE 'reserved [0-9A-F]+ \\+' boot.txt | cut -c1-220 | tail -25
grep -q 'STOP: import without shim: ' boot.txt && echo 'BOOT METER: '\$(grep -o 'import without shim: [^,]*' boot.txt | head -1) || echo 'BOOT METER: no import stop (see boot.txt)'
G64_STOP=\$(grep -o 'entry [0-9A-F]*' boot.txt | head -1 | cut -d' ' -f2) G64_LIMIT=30 nice -n 10 timeout 60 ../bsp_boot > plant_boot.txt 2>&1; grep -q 'stop= reached' plant_boot.txt && ! grep -q 'import without shim' plant_boot.txt && echo 'BOOT PLANT CAUGHT (stopped at the entry, no import reached)' || echo 'BOOT PLANT MISSED'
G64_IMPORT_ORDER=1 G64_IMPORT_SURVEY=1 G64_LIMIT=60 nice -n 10 timeout 120 ../bsp_boot > survey.txt 2>&1; echo \"survey exit \$?: \$(grep -c 'IMPORT ORDER' survey.txt) imports called, \$(grep -c '(no shim)' survey.txt) without a shim\"; grep -E 'STOP|unhandled|guest fault|QUIT: code|MARK' survey.txt | head -12 | cut -c1-200; cd .." "$S/stage_x64" > "$S/out.txt" 2>&1
r=$?; cat "$S/out.txt"; rm -rf "$S"; exit $r
