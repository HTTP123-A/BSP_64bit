Q="C:/BSP/Battlestation Pacifics/MOD/agents/sub/LENOVO_QUEUE.txt"
free() { tail -1 "$Q" | grep -q "^DONE" && ! ps -ef | grep -q "[g]ate\.sh"; }
waitfree() { until free; do sleep 20; done; sleep 30; until free; do sleep 20; done; }
cd "C:/BSP/Battlestation Pacifics/MOD/tools/model_fix"
waitfree; bash C:/BSP/g2d_wt/out/lenovo_sync/sync.sh > sync_1712.log 2>&1; tail -2 sync_1712.log
for R in A3 B; do waitfree; RUN=$R bash ship_tour.sh > tour_$R.sh.log 2>&1; echo "$R exit $?"; done
