#!/bin/bash
# m1_build.sh - on big in x64/: bsp_boot_rows with the imports (IMP_O), the rows (../rows) and the d3d9 facade objects of L4 (../d9)
nice -n 10 make -j14 -f clean/linux/boot/boot.mk CORE=../core/core.a ROWS=../rows "D9_O=$(ls ../d9/*.o | tr '\n' ' ')" bsp_boot_rows > m1r_make.log 2>&1 || { echo "M1 BUILD FAILED"; grep -E "error:" m1r_make.log | head; head -30 rows_undefined.txt 2>/dev/null; exit 1; }
