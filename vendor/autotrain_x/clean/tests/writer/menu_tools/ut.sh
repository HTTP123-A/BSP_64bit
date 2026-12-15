#!/bin/bash
# ut.sh "TESTS" "CMD": build my lane on Ubuntu (shared + menu), also the oracle program ./ora with my rows
S="C:/BSP/Battlestation Pacifics/MOD/agents/sub"
LINK='L=$(ls -t o/*.o | head -1); if [ ! -e ora ] || [ "$L" -nt ora ]; then (cd ../fn_ora && g++ -no-pie -Wl,-Ttext-segment=0x70000000 -o ../menu_ui/ora $(sed "s,/,_,g;s,\.cpp$,.o,;s,^,../menu_ui/o/," ../menu_ui/linux_sources.txt | grep -v tests_writer) o/rt.o o/world.o o/cmp.o o/uc.o o/batch.o o/b_entry.o -Wl,--whole-archive o/core.a -Wl,--no-whole-archive -ldl 2>&1 | grep -E "undefined|multiple|error" | sort | uniq -c | sort -rn | head -20); fi; ln -sfn ../fn_ora/recipes.txt recipes.txt; export ORA=$PWD/ora BSP_REF_EXE=$(realpath ../fn_ora/bsp_hybrid.exe);'
bash "$S/fn_tools/lib/linux_test.sh" menu_ui "$S/menu64" "shared menu" "$1" "$LINK $2"
