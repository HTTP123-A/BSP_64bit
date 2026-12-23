#!/bin/bash
# bash unit.sh <unit> [mkcfg args...]   full pipeline for one vehicle (idle priority)
set -e; U=$1; shift; R=D:/BSP_work/models_1222/stock_upgrade; T=$R/tools; BL="/c/Program Files/Blender Foundation/Blender 5.3/blender.exe"
cd $T; [ -f $R/$U/cfg.json ] && [ -z "$*" ] || python -B mkcfg.py $U "$@"
nice -n 19 "$BL" -b --factory-startup -t 4 -P $T/prep.py -- $R/$U/cfg.json 2>&1 | grep -E "^PREP|Error" || true
python -B build.py $U
python -B png2dds.py $R/_work/$U/${U}_diffuse.png $R/overlay/models/textures/SU_$U.dds
python -B bright_fix.py $U
python -B check.py $U | tail -2
python -B game_validate.py $R/overlay/models/vehicles/$U.mmod > $R/$U/validate.txt; tail -1 $R/$U/validate.txt
[ -f $R/_work/before_$U/r_top.png ] || { python -B mmod2obj.py C:/BSP/BSP_Source/out/game/models/vehicles/$U.mmod $R/_work/before_$U 0;
  L=$(python -c "import json;c=json.load(open('$R/$U/cfg.json'));print(c['stock']['hi'][2]-c['stock']['lo'][2])");
  nice -n 19 "$BL" -b --factory-startup -t 4 -P $T/render4.py -- $R/_work/before_$U/$U.obj $R/_work/before_$U/r $L > /dev/null 2>&1; }
rm -rf $R/_work/after_$U; python -B mmod2obj.py $R/overlay/models/vehicles/$U.mmod $R/_work/after_$U 0 $R/overlay/models/textures
L=$(python -c "import json;c=json.load(open('$R/$U/cfg.json'));print(c['stock']['hi'][2]-c['stock']['lo'][2])")
nice -n 19 "$BL" -b --factory-startup -t 4 -P $T/render4.py -- $R/_work/after_$U/$U.obj $R/_work/after_$U/r $L > /dev/null 2>&1
python -B sheet.py $R/$U/${U}_before_after.png "$U" $R/_work/before_$U/r $R/_work/after_$U/r; echo DONE $U
