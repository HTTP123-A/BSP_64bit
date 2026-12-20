cd "/c/BSP/Battlestation Pacifics/MOD/tools/autotest"
( timeout 7100 bash -c 'until grep -qE "ALL STEPS|STOPPED" a89g.out.txt; do sleep 5; done'; echo "A89G ended"; powershell -NoProfile -ExecutionPolicy Bypass -File lanes/r_a90g.ps1 ) &
( timeout 7100 bash -c 'until grep -qE "ALL STEPS|STOPPED" a88s.out.txt; do sleep 5; done'; echo "A88S ended"; powershell -NoProfile -ExecutionPolicy Bypass -File lanes/r_a89s.ps1 ) &
wait; date; grep -hE "CLEAN|BLACK|STOPPED" a88s.out.txt a89g.out.txt | cut -c1-110
