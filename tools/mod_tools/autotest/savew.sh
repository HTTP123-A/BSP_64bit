# SAVE5F first, then the forced win with the new writers (SAVEW1) and with the exe's own (SAVEW0); same profile copy. Ends with both comparisons
export PYTHONIOENCODING=utf-8; R=../../analysis/campaign_matrix; P='E:\BSP_cold\proftest\player'; n=0
until ls ../../pipeline/reports/SAVE5F_2*.md >/dev/null 2>&1 || [ $n -gt 720 ]; do sleep 5; n=$((n+1)); done; sleep 10
python -u save5q.py SAVEW1 game_big3 450 IJN01 "$P" w
python prep5.py game_big3 x a63 off; python -u save5q.py SAVEW0 game_big3 450 IJN01 "$P" w; python prep5.py game_big3 x a63
for r in savew1 savew0; do for q in quit1 quit2; do echo "== original against $r $q"; python profcmp.py "$P" "$(cygpath -w $R/$r/player.$q)" | grep -v "rest not" | cut -c1-200; done; done
