#!/bin/bash
# sheet_parts.sh unit mmod_rel -> sheets/parts_<unit>.png: row1 items in colours (LOD0, game start state: wreck/debris hidden), row2 exploded (sections apart along z, Det lifted,
# intact bridge lifted, wreck beside to port, debris piece highest), row3 textured state after the bridge group is destroyed (wreck shown,
# intact bridge hidden, debris piece drawn lifted above its place), row4 textured close-up ep / roncs / fizika. Absolute paths only (Blender resolves relative ones against C:\).
eval "$(python -B "$(dirname "$0")/paths.py")"; U=$1; O=$P_OUT; M=$O/mmod/$U/$2; W=$O/mmod/_render/parts_$U; T=$P_T; BL=$P_BLENDER
rm -rf $W; mkdir -p $W
python -B $T/parts_obj.py $M $W/c.obj 0 colour > $W/legend.txt; python -B $T/parts_obj.py $M $W/e.obj 0 explode > /dev/null
python -B $T/parts_obj.py $M $W/w.obj 0 wreck $O/mmod/$U/models/textures > /dev/null; python -B $T/parts_obj.py $M $W/b.obj 0 bridge $O/mmod/$U/models/textures > /dev/null
for k in c e; do nice -n 19 "$BL" -b --factory-startup -t 4 -P $T/rend_parts.py -- $W/$k.obj $W/$k > /dev/null 2>&1; done
for k in w b; do nice -n 19 "$BL" -b --factory-startup -t 4 -P $T/rend_parts.py -- $W/$k.obj $W/$k texture > /dev/null 2>&1; done
mkdir -p $O/sheets; python -B $T/msheet.py $O/sheets/parts_$U.png "$U  damage/wreck parts   colours: $(tr '\n' ' ' < $W/legend.txt)" "$W/c|LOD0 items in colours" "$W/e|exploded: sections apart along z, Det lifted, intact bridge (ep) lifted, wreck (roncs) to port, debris piece (fizika) top" "$W/w|after the bridge is destroyed: wreck shown, intact bridge hidden (debris piece drawn lifted)" "$W/b|LOD0 close-up: intact bridge (ep) / wreck (roncs, to port) / debris piece (fizika, to starboard)"
