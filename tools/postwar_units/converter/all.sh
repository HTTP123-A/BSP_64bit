#!/bin/bash
# all.sh [nobuild] [nosheet]: build + fix_models + checks + sheets for every unit (no game run)
cd "$(dirname "$0")" || exit 2; eval "$(python -B paths.py)"
[ "$1" = nobuild ] || { bash build.sh && python -B ../fix_models.py --private || exit 1; }
for k in "units mmod" "units fixed" special plants; do bash check_final.sh $k || exit 1; done
[ "$2" = nosheet ] && exit 0
for a in $(python -B paths.py units plane); do bash sheet_unit.sh ${a%%:*} ${a#*:} 20 0.12; bash sheet_retracted.sh ${a%%:*} ${a#*:}; done
for a in $(python -B paths.py units ship); do m=0.6; [ ${a%%:*} = t34_85 ] && m=0.12; [ ${a%%:*} = g5_mtb ] && m=0.25; bash sheet_unit.sh ${a%%:*} ${a#*:} 0 $m; done
echo ALLDONE
