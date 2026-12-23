#!/bin/bash
# l4_pic.sh WINDIR [plant] (linux_p L4, from the main PC after l4.sh has built pic_dump on big): the d3dx picture check.
#   WINDIR = the Windows goldens: pic_dump.exe <game> WINDIR/win.tsv WINDIR/winraw (tests/d3d9/pic_dump.cpp built with cl /std:c++20 /EHsc, ole32.lib
#   windowscodecs.lib; a small test program, not the game). The game folder (GAME, default <repo>/out/game or C:/BSP/BSP_Source/out/game) goes to
#   big as a tar stream (hard links sent as files): nothing is stored there; pic_dump decodes on the fly. About 14 GB, 45 minutes. "plant": only the TGA files, with PIC_PLANT=tga.
H="$(cd "$(dirname "$0")" && pwd)"; W="$1"; GAME="${GAME:-/c/BSP/BSP_Source/out/game}"; T="${BIG_SSH:-$(awk 'NR==1{print $1}' "${SSH_LIST:-/c/BSP/g2d_wt/out/a40_ssh.txt}")}"; L=bsp_ci/agents/${L4_NAME:-linux_p_l4}
[ -s "$W/win.tsv" ] || { echo "L4 PIC INFRA: no $W/win.tsv"; exit 2; }
tar -C "$W" -cf - win.tsv winraw | ssh -o BatchMode=yes $T "mkdir -p ~/$L/pic && tar -xf - -C ~/$L/pic" || exit 2
if [ "$2" = plant ]; then
  (cd "$GAME" && find . -iname '*.tga' | tar --hard-dereference -cf - -T -) | ssh -o BatchMode=yes $T "cd ~/$L/pic && PIC_PLANT=tga nice -n 10 ../pic_dump - plant.tsv plantraw > /dev/null 2>&1; python3 ../x64/d3d9/linux/pic_check.py win.tsv winraw plant.tsv plantraw .tga --expect-fail | tail -3"
else
  tar --hard-dereference -C "$GAME" -cf - . | ssh -o BatchMode=yes $T "cd ~/$L/pic && nice -n 10 ../pic_dump - lin.tsv linraw > lin.txt 2> lin.err; cat lin.txt; python3 ../x64/d3d9/linux/pic_check.py win.tsv winraw lin.tsv linraw"
fi
