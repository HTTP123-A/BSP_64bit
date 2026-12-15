# gpu_game.py NAME MISSION [key=value of boot/d3d9.ini ...] [play=40] [speed=1]: hidden run of obj/gpu/boot.exe in the main tree's obj/run/gpu_NAME. record=battle.bsptrace record_clock=25 record_frames=300 -> recording for replay.exe
import os,sys,subprocess
H=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); G=os.path.join(os.path.dirname(H),'guest64'); os.chdir(G); sys.path.insert(0,'boot'); import run_lock
name,mission=sys.argv[1:3]; kv=dict(a.split('=',1) for a in sys.argv[3:]); play=kv.pop('play','40'); speed=kv.pop('speed','1')
if run_lock.playing(): sys.exit('the owner plays: no run')
with run_lock.run():
    x=run_lock.new_run('gpu_'+name,exe=os.path.relpath(H+'/obj/gpu/boot.exe',G),picture=True,clean=True,switches=os.path.relpath(H+'/obj/gpu/replace.ini',G),mission=mission,play=play,speed=speed,end='2',limit='400'); R=os.path.dirname(x)
    p=R+'/boot/d3d9.ini'; L=[l for l in open(p).read().splitlines() if l.split('=')[0] not in(*kv,'shots')]; open(p,'w').write('\n'.join(L+['%s=%s'%i for i in kv.items()])+'\n')
    with open(R+'/live.txt','wb') as f:
        p=subprocess.Popen([x],stdout=f,stderr=f,cwd=R,creationflags=0x08000000)
        try: rc=p.wait(460)
        except subprocess.TimeoutExpired: run_lock.ask_end(p.pid); rc='asked to end'; p.wait(60)
o=open(R+'/live.txt','rb').read().decode('mbcs','replace'); print('\n'.join(l[:260] for l in o.splitlines() if 'ring' in l or 'STOP' in l or 'MISSION' in l)); print('end',rc,R)
