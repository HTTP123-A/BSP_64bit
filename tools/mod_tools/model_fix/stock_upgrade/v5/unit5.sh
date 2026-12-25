#!/bin/bash
# bash unit5.sh <unit> [r|p]   v5 pipeline: refine -> c_lod -> post -> build -> dds -> bright -> check2 -> validate (no renders)
# env (parallel experiments): SU_WORK (default _work5), SU_OVL (overlay_v5), SU_TAG (v5 -> <unit>/check_<tag>.txt etc.)
set -e; U=$1; FROM=${2:-r}; R=D:/BSP_work/vehtex; T=$(cygpath -m "$(cd "$(dirname "$0")" && pwd)"); BL="/c/Program Files/Blender Foundation/Blender 5.3/blender.exe"
WK=$R/${SU_WORK:-_work5}; OV=$R/${SU_OVL:-overlay_v5}; TG=${SU_TAG:-v5}; mkdir -p $WK/logs $OV/models/vehicles $OV/models/textures
cd $T
if [ $U = us_apc ]; then python -B apc.py; else
[ "$FROM" = p ] || python -B refine.py $U
[ "$FROM" = p ] || nice -n 19 "$BL" -b --factory-startup -t 2 -P $T/c_lod.py -- $U 2>&1 | grep -E "^CLOD|^SMOOTH|Traceback|Error:" | grep -v "Not freed" || true
python -B post.py $U; fi
python -B build.py $U
python -B png2dds.py $WK/$U/${U}_diffuse.png $OV/models/textures/SU_$U.dds
python -B bright_fix.py $U
python -B check2.py $U > $WK/logs/check_$U.txt 2>&1 || { tail -5 $WK/logs/check_$U.txt; echo FAILED $U: check2 crashed; exit 1; }
CK=$R/$U/check_$TG.txt; grep -E '^FAIL|NOT CAUGHT' $CK && { echo FAILED $U: check2; exit 1; }; grep -q '^RESULT PASS' $CK || { echo FAILED $U: no RESULT PASS; exit 1; }
python -B game_validate.py $OV/models/vehicles/$U.mmod > $R/$U/validate_$TG.txt; tail -1 $R/$U/validate_$TG.txt; echo DONE $U: RESULT PASS, every plant caught
