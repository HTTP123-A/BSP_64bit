#!/bin/bash
# sheet_unit.sh unit mmod_rel  -> sheets/mmod_<unit>.png (row1 GLB source render, row2 MMOD LOD0, row3 MMOD LOD2 + controls 20 deg)
eval "$(python -B "$(dirname "$0")/paths.py")"; U=$1; O=$P_OUT; M=$O/mmod/$U/$2; R=$P_PACK; W=$O/mmod/_render/$U; T=$P_T; BL=$P_BLENDER
rm -rf $W; mkdir -p $W/l0 $W/l2
python -B $T/m2obj.py $M $W/l0 0 0 $O/mmod/$U/models/textures > /dev/null
MARK=${4:-0.12} python -B $T/m2obj.py $M $W/l2 2 ${3:-20} $O/mmod/$U/models/textures > /dev/null
for l in l0 l2; do nice -n 19 "$BL" -b --factory-startup -t 4 -P $T/rend.py -- $W/$l/m.obj $W/$l/r > /dev/null 2>&1; done
G=$R/game/$U/_work/after; [ -f ${G}_front.png ] || G=$W/none
mkdir -p $O/sheets; python -B $T/msheet.py $O/sheets/mmod_$U.png "$U  ->  $2   (in-viewer: game textures DXT1, game frame)" "$G|GLB source (game/$U, LOD0)" "$W/l0/r|MMOD LOD0 (phase 0-0.5)" "$W/l2/r|MMOD far LOD2, control surfaces turned ${3:-20} deg about their hinge axis; red cubes = weapon slots/fire point, yellow = ground/cockpit/funnel/flag points"
