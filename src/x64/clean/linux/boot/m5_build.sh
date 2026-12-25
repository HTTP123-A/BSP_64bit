#!/bin/bash
# m5_build.sh - linux_m5 (plan M5/M6) on big in x64/: m1_build.sh's bsp_boot_rows (null renderer) + the linked test driver (TEST_O: test_linux.cpp, test/autostart.cpp)
nice -n 10 make -j14 -f clean/linux/boot/boot.mk CORE=../core/core.a ROWS=../rows "D9_O=$(ls ../d9/*.o | tr '\n' ' ')" "TEST_O=o/boot_test_linux.o o/test_autostart.o o/test_formation_test.o o/boot_input_script_linux.o" bsp_boot_rows > m5_make.log 2>&1 || { echo "M5 BUILD FAILED"; grep -E "error|undefined" m5_make.log | head -20; head -30 rows_undefined.txt 2>/dev/null; exit 1; }
echo "M5 BUILD OK"
