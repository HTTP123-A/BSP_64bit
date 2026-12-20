# waits until the Lenovo queue's last line is a DONE and no gate.sh runs, then flies RUN=$1 of ship_tour.sh
Q="C:/BSP/Battlestation Pacifics/MOD/agents/sub/LENOVO_QUEUE.txt"
free() { tail -1 "$Q" | grep -q "^DONE" && ! ps -ef | grep -q "[g]ate\.sh"; }
until free; do sleep 20; done; sleep 30; until free; do sleep 20; done
cd "C:/BSP/Battlestation Pacifics/MOD/tools/model_fix"; RUN=$1 bash ship_tour.sh > tour_$1.sh.log 2>&1; echo "exit $?" >> tour_$1.sh.log
