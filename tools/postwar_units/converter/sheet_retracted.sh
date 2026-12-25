#!/bin/bash
# sheet_retracted.sh unit mmod_rel -> sheets/mmod_<unit>_retracted.png : gear down vs gear retracted (AnimationChannels end pose, retract_pose.py),
# views from below (rend_below.py: front, q34 from below, side, bottom). Row 3 = far LOD2 retracted + groundpoint cubes.
eval "$(python -B "$(dirname "$0")/paths.py")"; U=$1; O=$P_OUT; M=$O/mmod/$U/$2; W=$O/mmod/_render/${U}_retr; T=$P_T; BL=$P_BLENDER
rm -rf $W; mkdir -p $W/d0 $W/r0 $W/r2
python -B $T/retract_pose.py $M $W/retracted.mmod || exit 1
python -B $T/m2obj.py $M $W/d0 0 0 $O/mmod/$U/models/textures > /dev/null
python -B $T/m2obj.py $W/retracted.mmod $W/r0 0 0 $O/mmod/$U/models/textures > /dev/null
MARK=${3:-0.12} python -B $T/m2obj.py $W/retracted.mmod $W/r2 2 0 $O/mmod/$U/models/textures > /dev/null
for l in d0 r0 r2; do nice -n 19 "$BL" -b --factory-startup -t 4 -P $T/rend_below.py -- $W/$l/m.obj $W/$l/r > /dev/null 2>&1; done
mkdir -p $O/sheets; python -B $T/msheet.py $O/sheets/mmod_${U}_retracted.png "$U  ->  $2   gear DOWN (matrix pose) vs RETRACTED (end of the template AnimationChannels); views: front, 3/4 from below, side, from below" "$W/d0/r|MMOD LOD0, gear down" "$W/r0/r|MMOD LOD0, gear retracted (anim end pose)" "$W/r2/r|MMOD far LOD2, gear retracted; yellow cubes = groundpoints/cockpit"
