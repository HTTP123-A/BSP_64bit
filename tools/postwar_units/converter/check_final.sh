#!/bin/bash
# check_final.sh units [mmod|fixed] | special | plants : the build root <PW_OUT> (converter output mmod/ and the installed copies fixed/ of fix_models.py)
#  units   check_unit.py for every unit (mmodtool, streams, game_validate incl. node spheres, far LOD)  -> <PW_OUT>checks_<mmod|fixed>.md
#  special fault kinds on the installed copies: gear_check (every plane), ship_parts_check (4 Vampire ships), far LOD budget, tone_check (all)
#  plants  one planted fault per kind; every one must be CAUGHT
# Last line "CHECKDONE <what> PASS|FAIL"; exit 1 on FAIL. Folders: paths.py.
cd "$(dirname "$0")" || exit 2; eval "$(python -B paths.py)"; export PW_OUT=$P_OUT OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
V=${P_GAME}models/ships/rn/Vampire.MMOD; GV=${P_REPO}tools/mod/validate/game_validate.py; FX=${P_OUT}fixed; bad=0
UN=$(python -B paths.py units); PL=$(python -B paths.py units plane); NU=$(echo $UN | wc -w); SH=""; for a in $UN; do case ${a%%:*} in petya|black_swan_v2|admirable_v2|pc461) SH="$SH $a";; esac; done
mg() { grep -q gear_proc cfg/$1.json && echo "--margin 0.03"; }   # procedural gear must be hidden, the pack's own gear keeps 0.10
fail() { echo "FAIL: $*"; bad=1; }
case $1 in
units) S=${2:-fixed}; export PW_SUB=$S; O=${P_OUT}checks_$S.md
  echo "| unit | mmodtool check | streams check | game_validate | RESULT | max streams/mesh | max verts/stream | LOD0 tris | texture | MMOD | far LOD (tris LOD0/LOD1/far, worst cov, open LOD0/far) |" > $O; echo "|---|---|---|---|---|---|---|---|---|---|---|" >> $O
  for a in $UN; do python -B check_unit.py ${a%%:*} ${a#*:} >> $O 2>&1; done; cat $O; n=$(grep -c '| PASS | PASS | PASS | PASS |' $O); echo "UNITS $S: $n of $NU PASS"; [ "$n" = "$NU" ] || bad=1;;
special) for a in $PL; do u=${a%%:*}; echo "== gear_check $u"; python -B gear_check.py $FX/$u/${a#*:} $(mg $u) || fail gear_check $u; done
  for a in $SH; do u=${a%%:*}; echo "== ship_parts_check $u"; python -B ship_parts_check.py $FX/$u/${a#*:} $V --glb $u || fail ship_parts_check $u; done
  echo "== far LOD budget"; python -B lod2_far.py --budget || fail far LOD budget
  echo "== tone_check"; python -B tone_check.py || fail tone_check;;
plants) P=${P_OUT}plants; mkdir -p $P/models/ships/rn
  for a in $PL; do u=${a%%:*}; o=$(python -B gear_check.py $FX/$u/${a#*:} $(mg $u) --plant all | grep "^ PLANT"); echo "$o" | sed "s/^/$u/"; [ -n "$o" ] && ! echo "$o" | grep -v CAUGHT | grep -q . || fail gear plants $u; done
  python -B ship_parts_plant.py $FX/petya/models/ships/ussr/petya.mmod $P > /dev/null
  for k in drop_piece bridge_in_hull; do python -B ship_parts_check.py $P/plant_$k.mmod $V --glb petya > $P/plant_$k.txt 2>&1 && fail "MISSED $k" || echo "CAUGHT $k: $(grep FAIL $P/plant_$k.txt | head -1 | cut -c1-150)"; done
  python -B lod2_far.py --budget --plant > $P/budget.txt && fail "MISSED far LOD budget" || echo "CAUGHT far LOD budget: $(grep OVER $P/budget.txt | head -1)"
  python -B tone_check.py --unit black_swan_v2 --dds ${P_BEFORE}black_swan_v2/models/textures/pw_black_swan_v2_c.dds --expect-fail > $P/tone.txt || fail tone plant; cut -c1-200 $P/tone.txt
  f=$FX/f9f5_panther/models/planes/us/f9f5_panther.mmod; for k in hole copy; do python -B lod_check.py $f --plant $k $P/f9f5_$k.mmod > /dev/null; python -B lod_check.py $P/f9f5_$k.mmod > $P/f9f5_$k.txt && fail "MISSED far LOD $k" || echo "CAUGHT far LOD $k: $(cut -c1-160 $P/f9f5_$k.txt | head -1)"; done
  # node spheres: the models as installed before 23.12 (template spheres on new hulls) must fail, the new ones pass
  old=$(for a in $UN; do echo ${P_BEFORE}${a%%:*}/${a#*:}; done); python -B $GV $old > $P/spheres_before.txt && fail "MISSED node spheres"; echo "node spheres, models before: $(tail -1 $P/spheres_before.txt)";;
*) echo "check_final.sh units [mmod|fixed] | special | plants"; exit 2;;
esac
echo "CHECKDONE $* $([ $bad = 0 ] && echo PASS || echo FAIL)"; exit $bad
