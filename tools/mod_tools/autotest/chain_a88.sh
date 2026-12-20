cd "/c/BSP/Battlestation Pacifics/MOD/tools/autotest"
( timeout 7100 bash -c 'until grep -qE "ALL STEPS|STOPPED|A87_ON .*(CLEAN|BLACK)" a87.out.txt; do sleep 5; done'; powershell -NoProfile -ExecutionPolicy Bypass -File lanes/r_a88s.ps1 ) &
( timeout 7100 bash -c 'until grep -qE "A86G_PASS .*(CLEAN|BLACK)" a86g.out.txt; do sleep 5; done'; powershell -NoProfile -ExecutionPolicy Bypass -File lanes/r_a88g.ps1 ) &
wait; date; grep -hE "CLEAN|BLACK" a87.out.txt a86g.out.txt | cut -c1-110
