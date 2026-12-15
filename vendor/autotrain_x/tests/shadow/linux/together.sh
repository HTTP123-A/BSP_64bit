#!/bin/bash
# together.sh NAME [JOBS] (Ubuntu, folder shadow): tree from NAME.tgz -> objects (only what changed) -> real.NAME -> chains on five moments of three battles + the exe's higher functions; NAME.found / NAME.sets
[ -e fn_ora ] || ln -s ../fn_ora fn_ora; N=$1; J=${2:-4}; T=tree_$N; exec 2>&1
[ -d $T ] || { mkdir -p $T; l=$(ls -dt tree_*/o ../t4_check/o 2>/dev/null | grep -v "^$T/" | head -1); l=$(dirname $l); echo "start from $l"; cp -a $l/src $l/o $l/shim $l/ultra_stub.cpp $T/; rm -f $T/o/w_* ; cp ../t4_check/prep.py $T/; }
cp -p ../t4_check/prep.py $T/ ; rsync -a ../t4_check/shim/ $T/shim/; (cd $T && rm -rf clean && tar xzf ../$N.tgz && python3 prep.py && nice -n 19 make -k -j$J -f all.mk all > make.log 2>&1; grep "LEFT OUT" make.log | cut -c1-200; ! grep -E 'No rule|not remade' make.log) || { echo "TOOL compile"; exit 2; }
[ -s $T/o/stub.o ] || { echo "TOOL no stub.o"; exit 2; }
[ -s readers.tsv ] || { echo "TOOL no readers.tsv"; exit 2; }
nice make o/real.o | grep rror; S=-static T=$T bash link.sh real.$N | tail -5; [ -x real.$N ] && [ real.$N -nt $N.tgz ] || { echo "TOOL link"; exit 2; }
O=; [ -s $N.on ] && O="--only $N.on"; rm -f tg_$N.*; k=0; for x in ${R:-"ijn11b 2" "ijn11b 3" "ijn01b 2" "ijn01b 3" "ijn15b 3" "usn15b 3"}; do k=$((k+1)); nice -n 19 timeout 900 ./real.$N $x --together --per 8 --rounds 4 --off $N.off $O -j $J --out tg_$N.$k > tg_$N.log$k 2>&1; tail -1 tg_$N.log$k; done
[ -s useful_tops.txt ] && { nice -n 19 timeout 900 ./real.$N ijn01b 3 --together --invent 24 --rounds 4 --off $N.off $O --list useful_tops.txt -j $J --out tg_$N.9 > tg_$N.log9 2>&1; tail -1 tg_$N.log9; }
cat tg_$N.[0-9] | grep -E "^(FOUND|DIED)" > $N.found; cat tg_$N.[0-9] | grep "^SET" > $N.sets; wc -l $N.found $N.sets; echo TOGETHER DONE
