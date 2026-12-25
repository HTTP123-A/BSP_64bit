#!/bin/bash
# bash look5.sh unit : <overlay> LOD0 -> obj -> 4 workbench renders -> <work>/r_<tag>_<u>/r_*.png (env SU_WORK/SU_OVL/SU_TAG as unit5.sh)
U=$1; R=D:/BSP_work/vehtex; T=$(cygpath -m "$(cd "$(dirname "$0")" && pwd)"); BL="/c/Program Files/Blender Foundation/Blender 5.3/blender.exe"
WK=$R/${SU_WORK:-_work5}; OV=$R/${SU_OVL:-overlay_v5}; TG=${SU_TAG:-v5}
L=$(python -c "import json;c=json.load(open('$R/$U/cfg.json'));print(c['stock']['hi'][2]-c['stock']['lo'][2])")
rm -rf $WK/r_${TG}_$U; python -B $T/mmod2obj.py $OV/models/vehicles/$U.mmod $WK/r_${TG}_$U 0 $OV/models/textures > /dev/null
nice -n 19 "$BL" -b --factory-startup -t 2 -P $T/render4.py -- $WK/r_${TG}_$U/$U.obj $WK/r_${TG}_$U/r $L > /dev/null 2>&1; echo LOOK $U $WK/r_${TG}_$U
