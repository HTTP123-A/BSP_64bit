Q="C:/BSP/Battlestation Pacifics/MOD/agents/sub/LENOVO_QUEUE.txt"
free() { tail -1 "$Q" | grep -q "^DONE" && ! ps -ef | grep -q "[g]ate\.sh" && ! ps -ef | grep -q "[s]hip_tour"; }
waitfree() { until free; do sleep 20; done; sleep 30; until free; do sleep 20; done; }
cd "C:/BSP/Battlestation Pacifics/MOD/tools/model_fix"
waitfree; RUN=B2 bash ship_tour.sh > tour_B2.sh.log 2>&1; echo "B2 exit $?"
