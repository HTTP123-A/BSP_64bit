#!/bin/bash
# lx_stage.sh ID [--plant] - the stage of one round-3 mission for its flights (B20.12 NEWMIS3): the newmis layer on the B20.11 data stage with only
# this round-3 mission (NEWMIS_ONLY3=ID; rounds 1-2 stay) into D:/BSP_work/newmis3/st_<ID>. Log: st_<ID>.log; exit code of layer.py.
ID=${1:?id}; shift; HERE=$(cd "$(dirname "$0")" && pwd); W=${NM3_WORK:-D:/BSP_work/newmis3}; SRC=${NM3_SRC:-D:/BSP_work/b2011/data_B2011}
export BSP_GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game_clean_b207} G=${G:-C:/BSP/g2d_wt} NEWMIS_ONLY3=$ID
python -I "C:/BSP/Battlestation Pacifics/MOD/tools/guarded_run.py" -- python -B "$(dirname "$HERE")/layer.py" --src "$SRC" --out "$W/st_$ID" "$@" > "$W/st_$ID.log" 2>&1; RC=$?
grep -E '^FAIL|PASS|plants:' "$W/st_$ID.log" | head -30; echo "lx_stage $ID exit $RC (log $W/st_$ID.log)"; exit $RC
