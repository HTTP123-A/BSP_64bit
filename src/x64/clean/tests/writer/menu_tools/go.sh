#!/bin/bash
# go.sh [modules...]: build + oracle for my modules, results fetched to res.tsv
cd /c/Users/ngqua/AppData/Local/Temp/claude/s/815193330760/scratchpad
bash ut.sh harness 'for m in $(./ora list | cut -f2 | sort -u | grep ^menu_); do timeout 900 python3 orabatch.py -j 8 --module $m --out $PWD/r_$m.tsv --n ${N:-300} | tail -1 | sed "s/^/$m /"; timeout 900 python3 orabatch.py -j 8 --module $m --calls --out $PWD/c_$m.tsv --n ${N:-300} | tail -1 | sed "s/^/$m calls /"; done; cat r_*.tsv > res.tsv; cat c_*.tsv > resc.tsv'
bash "/c/BSP/Battlestation Pacifics/MOD/tools/autotest/ub.sh" big menu_ui get res.tsv res.tsv
bash "/c/BSP/Battlestation Pacifics/MOD/tools/autotest/ub.sh" big menu_ui get resc.tsv resc.tsv
