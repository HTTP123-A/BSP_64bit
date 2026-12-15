# rec_test.py NAME=options[,more] ... [rec=IJN01,USN15] [shots=40,90,140] [gpu=1] [rounds=1]: plays the recorded battles of obj/rec with each set of renderer options; a line per run; pictures against the first set. Hidden, through the run lock of the main tree.
import os,sys,subprocess,re
W=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); G=os.path.join(os.path.dirname(W),'guest64'); sys.path.insert(0,G+'/boot'); import run_lock
BASE='white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1'
K={'rec','shots','gpu','rounds','thread','overlay','prof'}; kv=dict(a.split('=',1) for a in sys.argv[1:] if a.split('=',1)[0] in K); S=[a.split('=',1) for a in sys.argv[1:] if a.split('=',1)[0] not in K]; R=W+'/obj/rec'; shots=kv.get('shots','40,90,140')
for rec in kv.get('rec','IJN01,USN15').split(','):
    for k in range(int(kv.get('rounds','1'))):
        for name,opt in S:
            own={x.split('=')[0] for x in opt.split(',')}; o=','.join([x for x in BASE.split(',') if x.split('=')[0] not in own]+([opt] if opt else [])); lib=R+'/bsp_r4lib.log'
            if os.path.exists(lib): os.remove(lib)
            c=[R+'/replay.exe','file=%s/%s.bsptrace'%(R,rec),'renderer=2','analysis='+W+'/obj/gpu/analysis','hidden=1','sync=0','frames=149','options='+o,'shots='+shots,'shots_to=%s/%s_%s'%(R,rec,name),'render_thread='+kv.get('thread','0'),'overlay='+kv.get('overlay','0')]+(['gpu=%s/%s_%s.csv'%(R,rec,name),'gpu_from=10'] if 'gpu' in kv else [])+(['prof=%s/%s_%s.prof'%(R,rec,name)] if 'prof' in kv else [])
            with run_lock.run(): r=subprocess.run(c,cwd=R,capture_output=True)
            t=open(R+'/replay_2.txt',errors='replace').read(); m=re.search(r'SUMMARY.*',t); print(rec,name,'rc',r.returncode,m[0][8:] if m else t[-300:],flush=True); os.replace(lib,'%s/%s_%s.log'%(R,rec,name))
    if shots and len(S)>1:
        from PIL import Image,ImageChops
        for n in shots.split(','):
            a=Image.open('%s/%s_%s_%s.png'%(R,rec,S[0][0],n)).convert('RGB')
            for name,_ in S[1:]:
                d=ImageChops.difference(a,Image.open('%s/%s_%s_%s.png'%(R,rec,name,n)).convert('RGB')); h=[sum(x) for x in zip(*[c.histogram() for c in d.split()])]; tot=sum(h); print('  picture',n,name,'mean %.4f max %d, channels off by more than 8: %.4f %%'%(sum(i*v for i,v in enumerate(h))/tot,max([i for i,v in enumerate(h) if v] or [0]),100*sum(h[9:])/tot))
