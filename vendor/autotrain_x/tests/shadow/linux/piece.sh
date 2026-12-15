#!/bin/bash
# piece.sh "PROGRAM MODE RECORDING SHOT TAG ADDRESS,ADDRESS.." : one piece of the farm; prints the lines of real, each with TAG in front
mkdir -p w/ fn_ora; cd w; for f in ../*; do [ "$f" != ../w ] && [ "$f" != ../fn_ora ] && ln -s "$f" .; done   # the program looks for ../fn_ora
read -r P K X S T L <<< "$1"; tr , '\n' <<< "$L" > l.txt; cp -L $P prog; chmod +x prog; P=prog
case $K in
 r) timeout 560 ./$P $X $S --list l.txt -j 4 --per 24 --ms 700 --out o ;;
 R) timeout 560 ./$P $X $S --list l.txt -j 4 --ms 2000 --out o ;;
 c) ./$P $X $S --capture l.txt --per 12 -j 4 --out cap.bin; timeout 400 ./$P $X $S --calls cap.bin --list l.txt -j 4 --ms 700 --out o ;;
 w) ./$P $X $S --capture want.lst --per 40 -j 4 --out cap.bin; [ -s cap.bin ] && timeout 900 ./$P $X $S --calls cap.bin --list want.lst -j 4 --per 40 --ms 500 --out o; [ -s o ] || echo none > o ;;   # calls inside the recorded ones, then changed
 v) ./$P $X $S --capture want.lst --list l.txt --invent 24 --per 12 -j 4 --out cap.bin; [ -s cap.bin ] && timeout 900 ./$P $X $S --calls cap.bin --list want.lst -j 4 --per 12 --ms 250 --out o; [ -s o ] || echo none > o ;;   # L = starting points: the exe's own callers on real objects
 g) timeout 900 ./$P $X $S --big 400 --seed $L --in-order --calls-in-one 60 --per 400 --list tops.lst --only on.lst --off off.lst -j 4 --out o ;;   # L = seed
 i) timeout 560 ./$P $X $S --invent 200 --list l.txt -j 4 --ms 400 --out o ;;
 I) timeout 560 ./$P $X $S --invent 400 --list l.txt -j 4 --ms 2000 --out o ;;
 m) timeout 300 ./$P made --list l.txt -j 4 --out o ;;
 M) timeout 300 ./$P made --list l.txt --plants plants.tsv -j 4 --out o ;;
 T) timeout 560 ./$P $X $S --together --invent 24 --off off.txt --rounds 4 --list l.txt -j 4 --out o ;;
 t) timeout 560 ./$P $X $S --together --off off.txt --list l.txt -j 4 --per 8 --out o ;;
 p) timeout 560 ./$P $X $S --list l.txt --plants plants.tsv -j 4 --ms 700 --out o ;;
esac 1>&2; e=$?
cat o o.[0-9]* 2>/dev/null | sed "s/^/$T\t/"; [ $e = 124 ] && echo "$T	TIMEOUT	$1"; [ -s o ] || { echo nothing >&2; exit 3; }; exit 0
