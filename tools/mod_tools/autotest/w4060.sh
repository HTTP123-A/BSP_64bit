# w4060.sh PREV STAGED INI TAG NAME : after plan PREV (out file) has ended, fly STAGED on win4060; prints the result. NAME = run prefix (a104ww)
cd "/c/BSP/Battlestation Pacifics/MOD/tools/autotest"; timeout 2400 bash -c "until grep -qE 'ALL STEPS|END, NOT CLEAN|STOPPED' $1.out.txt 2>/dev/null; do sleep 4; done"
python -c "
import subprocess,sys; A=r'C:\BSP\Battlestation Pacifics\MOD\tools\autotest'
subprocess.Popen(['python','-u','fly_w4060.py','$2','--ini','$3','--tag','$4'],cwd=A,stdout=open(A+r'\\$5.out.txt','w'),stderr=open(A+r'\\$5.err.txt','w'),creationflags=0x08000008)"
sleep 20; R=$(grep -hoE "\-\-\- \S+" $5.out.txt | head -1 | cut -c5- | tr 'A-Z' 'a-z'); bash fin.sh $5 $R; L=../../analysis/campaign_matrix/$R/cases/bsp_ultra.log; grep -aE "BSPCHECK (world_motion|world_owner|world_reload|world_flight|spatial|world_shots|vfs_map|sensor_mirror)" $L | tail -n 9 | cut -c1-450
