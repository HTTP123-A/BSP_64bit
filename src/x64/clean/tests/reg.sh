# all module objects + the install code in one program; prints what registers. bash tests/reg.sh
cd "$(dirname "$0")/.."; EXE="C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64\obj\bsp_guest.exe"
mkdir -p obj/mine; for i in 1 2 3 4 5 6; do cp -u obj/*.obj obj/mine/ 2>/dev/null && break; sleep 5; done   # a copy: several agents build at once
TAIL=60000 BASE=0x3F0000 python tests/build.py regtest entry.cpp replace.cpp ultra_x64.cpp ../runtime/x87.asm ../runtime/space.asm $(ls obj/mine/*.obj | grep -v ultra_x64) > out_link.txt || { grep -o 'unresolved external symbol .* referenced\|already defined.*' out_link.txt | sort -u | cut -c1-200; tail -1 out_link.txt | cut -c1-300; exit 1; }
mkdir -p obj/t/reg/clean; if [ -n "$INI" ]; then cp "$INI" obj/t/reg/clean/replace.ini; else echo all=1 > obj/t/reg/clean/replace.ini; fi; cd obj/t/reg   # without a line everything is off
G64_INI='C:\BSP\BSP_Source\config\game\bsp_ultra.ini' ../regtest.exe ../../../../patches/HOOKS.tsv "$EXE" > ../../../out_reg.txt; echo "exit $?"
