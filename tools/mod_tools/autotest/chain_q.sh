# chain_next.sh OLDPLAN NEWPLAN : starts NEWPLAN when OLDPLAN has ended, waits until NEWPLAN has ended
cd "/c/BSP/Battlestation Pacifics/MOD/tools/autotest"
timeout 14000 bash -c "until grep -qE 'ALL STEPS|END, NOT CLEAN|STOPPED' $1.out.txt 2>/dev/null; do sleep 5; done"; grep -hE "CLEAN|BLACK|STOPPED" $1.out.txt | cut -c1-100
powershell -NoProfile -ExecutionPolicy Bypass -File lanes/r_$2.ps1; timeout 7000 bash -c "until grep -qE 'ALL STEPS|END, NOT CLEAN|STOPPED|Error' $2.out.txt $2.err.txt 2>/dev/null; do sleep 5; done"; date; grep -hE "CLEAN|BLACK|STOPPED" $2.out.txt | cut -c1-100; cat $2.err.txt
