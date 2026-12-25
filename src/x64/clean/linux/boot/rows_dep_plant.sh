#!/bin/bash
# rows_dep_plant.sh - on big in <lane>/rows (after a lane build): the header dependencies of rows.mk (-MMD -MP, L20.11) must catch a header-only change.
# Picks a header that exactly one row unit includes (from the o/*.d files), puts in a copy of it with one more emitted symbol (the hard link to the
# host's file is replaced, never written through), makes rows.a: that unit must be made again and the rows_a hash must change; then the original
# header comes back (new time): the unit is made again and rows_a must be the first hash again.
# Last line: "DEP PLANT CAUGHT <header> ..." or "DEP PLANT MISSED ...".
cd "${1:-$HOME/bsp_ci/agents/${LB_NAME:-l2011}/rows}" || exit 2
[ -f rows.a ] && ls o/*.d > /dev/null 2>&1 || { echo "DEP PLANT MISSED: no rows.a or no o/*.d (lane built without -MMD?)"; exit 1; }
H=$(grep -h -o '^[^ ]*\.h:$' o/*.d | sort | uniq -c | awk '$1 == 1 && $2 !~ /^\// {print $2}' | sed 's/:$//' | head -1)
[ -n "$H" ] && [ -f "$H" ] || { echo "DEP PLANT MISSED: no header used by one unit"; exit 1; }
U=$(grep -l "^$H:\$" o/*.d | head -1); OBJ=${U%.d}.o
h() { sha256sum rows.a | cut -c1-16; }
A=$(h); cp "$H" "$H.plant_orig"
t0=$(date +%s); sleep 1
{ cat "$H.plant_orig"; echo; echo 'static const char kRowsDepPlant[] __attribute__((used)) = "rows_dep_plant";'; } > "$H.plant_new"
mv -f "$H.plant_new" "$H"                                     # a new file in place of the hard link
nice -n 10 make -j14 -f rows.mk rows.a > dep_plant_make.log 2>&1
B=$(h); NEW=$(find o -name '*.o' -newermt "@$t0" | wc -l); MADE=$([ "$OBJ" -nt "$H.plant_orig" ] && [ $(stat -c %Y "$OBJ") -ge $t0 ] && echo yes || echo no)
cp "$H.plant_orig" "$H.plant_back"; mv -f "$H.plant_back" "$H"; rm -f "$H.plant_orig"   # the original text back, with a new time
nice -n 10 make -j14 -f rows.mk rows.a >> dep_plant_make.log 2>&1
C=$(h)
if [ "$MADE" = yes ] && [ "$A" != "$B" ] && [ "$C" = "$A" ]; then
  echo "DEP PLANT CAUGHT $H (used by $OBJ only): $NEW object(s) made again, rows_a $A -> $B with the plant, back to $C"
else
  echo "DEP PLANT MISSED $H ($OBJ made again: $MADE, $NEW objects new): rows_a $A -> $B, back $C"; exit 1
fi
