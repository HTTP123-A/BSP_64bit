Q="C:/BSP/Battlestation Pacifics/MOD/agents/sub/LENOVO_QUEUE.txt"
for k in $(seq 1 180); do
  if tail -1 "$Q" | grep -q "^DONE" && [ $(ps -ef | grep -v grep | grep -c gate.sh) = 0 ]; then
    bash C:/BSP/g2d_wt/out/lenovo_sync/sync.sh 2>&1 | tail -2
    cd "C:/BSP/Battlestation Pacifics/MOD/tools/model_fix"; RUN=G bash ship_cam_tour.sh > camtour_G.sh.log 2>&1; tail -1 "$Q"; exit 0
  fi; sleep 20; done; echo "gave up waiting"
