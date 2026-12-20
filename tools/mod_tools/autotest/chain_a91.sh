cd "/c/BSP/Battlestation Pacifics/MOD/tools/autotest"
( timeout 10000 bash -c 'until grep -qE "ALL STEPS|STOPPED" a90g.out.txt 2>/dev/null; do sleep 5; done'; echo "A90G ended"; powershell -NoProfile -ExecutionPolicy Bypass -File lanes/r_a91g.ps1 ) &
( timeout 10000 bash -c 'until grep -qE "ALL STEPS|STOPPED" a89s.out.txt 2>/dev/null; do sleep 5; done'; echo "A89S ended"; powershell -NoProfile -ExecutionPolicy Bypass -File lanes/r_a91s.ps1 ) &
wait; date; grep -hE "CLEAN|BLACK|STOPPED" a89s.out.txt a90g.out.txt | cut -c1-110
