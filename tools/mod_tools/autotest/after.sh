# after.sh PREV NAME : starts plan NAME when plan PREV has ended, waits and prints frame times
cd "/c/BSP/Battlestation Pacifics/MOD/tools/autotest"; timeout 2400 bash -c "until grep -qE 'ALL STEPS|END, NOT CLEAN|STOPPED' $1.out.txt 2>/dev/null; do sleep 4; done"
powershell -NoProfile -ExecutionPolicy Bypass -File lanes/r_$2.ps1; bash fin.sh $2 $3
