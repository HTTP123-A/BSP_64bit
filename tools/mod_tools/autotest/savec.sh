# waits for A66B_T on the laptop, removes the forced hint of JM03 in the test copy only, then SAVEC2 (checkpoint: save, quit, start again, load) with BIG8
export PYTHONIOENCODING=utf-8; n=0
until grep -qE "A66B_T (NOT )?CLEAN" ../../pipeline/reports/AUTOTEST_A66B.md 2>/dev/null || [ $n -gt 900 ]; do sleep 4; n=$((n+1)); done
python - <<'P'
import os,re
b=r'C:\BSP\Battlestation Pacifics\MOD\hybrid\out\game_big3\scripts\missions\COTP-IJN\jm03.lua'; t=open(b,'rb').read(); n=t.count(b'ShowHintForced("BASICSHIP")')
open(b+'.new','wb').write(t.replace(b'ShowHintForced("BASICSHIP")',b'-- autotest: no forced hint')); os.replace(b+'.new',b); print('hint lines removed in the test copy:',n)   # os.replace: a hard-linked original stays as it is
P
md5sum ../../hybrid/out/game_big3/bsp_ultra.dll | cut -c1-8; md5sum ../../hybrid/out/game/scripts/missions/COTP-IJN/jm03.lua ../../hybrid/out/game_big3/scripts/missions/COTP-IJN/jm03.lua | cut -c1-8
python -u save5q.py SAVEC2 game_big3 460 JM03 'E:\BSP_cold\proftest\player'; echo "SAVEC2 DONE $(date +%T)" >> ../../pipeline/reports/AUTOTEST_SAVE5E.md
python profdiff.py 'E:\BSP_cold\proftest\player' "$(cygpath -w ../../analysis/campaign_matrix/savec2/player.quit2)" | tail -6 | cut -c1-200
