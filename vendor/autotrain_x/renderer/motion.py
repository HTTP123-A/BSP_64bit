# motion.py REC_A REC_B ...: 120 consecutive frames obj/rec/<REC>_m_<n>.png: per 16x16 block what alternates from frame to frame (period 2) and what jumps once; worst spots as pictures obj/rec/motion_<REC>_*.png
import sys,os,numpy as np
from PIL import Image
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))+'/obj/rec/'+os.environ.get('SUB',''); N=list(range(20,140)); SEEN={}
for rec in sys.argv[1:]:
    X=[]
    for n in N: a=np.asarray(Image.open(R+'%s_m_%d.png'%(rec,n)).convert('L'),np.float32)[:1072]; X.append(a.reshape(67,16,120,16).mean((1,3)))
    X=np.stack(X); D=X-np.median(X,(1,2),keepdims=True)                                   # the film flicker of the whole picture is taken out
    cut=[t for t in range(1,len(N)) if np.abs(X[t]-X[t-1]).mean()>12]
    H=D[1:-1]-(D[:-2]+D[2:])/2; s=np.array([1-2*(t&1) for t in range(len(H))],np.float32)[:,None,None]; ok=np.array([not any(t<=c<=t+2 for c in cut) for t in range(len(H))]); H=np.clip(H,-30,30)
    win=24; alt=np.zeros(X.shape[1:]); at=np.zeros(alt.shape,int)                           # alternation over any 24 frames: what stays after the signs are taken out; noise and motion cancel
    for t in range(0,len(H)-win+1,6):
        if not ok[t:t+win].all(): continue
        w=H[t:t+win]*s[t:t+win]; a=np.abs(np.median(w,0)); at=np.where(a>alt,t,at); alt=np.maximum(alt,a)
    k=4; jump=np.zeros(alt.shape); jt=np.zeros(alt.shape,int)                              # jump: 4 frames before and after agree among themselves, but not with each other
    for t in range(k,len(N)-k+1):
        if any(t-k<c<t+k for c in cut): continue
        b,a=D[t-k:t],D[t:t+k]; step=np.abs(a.mean(0)-b.mean(0)); calm=np.maximum(np.ptp(a,0),np.ptp(b,0)); j=np.where(step>1.5*calm,step,0); jt=np.where(j>jump,t,jt); jump=np.maximum(jump,j)
    SEEN[rec]=(alt,at,jump,jt)
    print('%-9s cuts %s | alternating blocks >0.5: %d >1: %d >2: %d >4: %d of %d, worst %.2f of 255 | jumps >3: %d >6: %d >12: %d, worst %.1f'%(rec,[N[c] for c in cut],*[(alt>v).sum() for v in(.5,1,2,4)],alt.size,alt.max(),*[(jump>v).sum() for v in(3,6,12)],jump.max()),flush=True)
    for kind,m,w,o in(('alt',alt,at,1+win//2),('jump',jump,jt,0)):
        S=Image.new('RGB',(1200,960)); q=m.copy()
        for r in range(3):
            y,x=np.unravel_index(q.argmax(),q.shape); t=min(len(N)-2,max(1,int(w[y,x])+o)); print('   %s: %.2f at %d,%d frame %d'%(kind,q[y,x],x*16+8,y*16+8,N[t]))
            cx,cy=min(max(x*16+8,80),1840),min(max(y*16+8,64),1016)
            for c in range(3): S.paste(Image.open(R+'%s_m_%d.png'%(rec,N[t-1+c])).convert('RGB').crop((cx-80,cy-64,cx+80,cy+64)).resize((400,320)),(400*c,320*r))
            q[max(0,y-4):y+5,max(0,x-4):x+5]=0
        S.save(R+'motion_%s_%s.png'%(rec,kind))
# pairs XXon XXoff: what is worse with it on than anywhere within 3 blocks (48 pixels) with it off = only the switch can have made it
def near(m,k=3):
    p=np.pad(m,k); return np.max([p[k+y:k+y+m.shape[0],k+x:k+x+m.shape[1]] for y in range(-k,k+1) for x in range(-k,k+1)],0)
for a in sys.argv[1:]:
    b=a[:-2]+'off'
    if not a.endswith('on') or b not in sys.argv[1:]: continue
    for kind,i in(('alt',0),('jump',2)):
        for u,v in((a,b),(b,a)):
            e=SEEN[u][i]-near(SEEN[v][i]); print('%s only in %s: blocks >0.5: %d >1: %d >2: %d >4: %d, worst %.2f'%(kind,u,*[(e>z).sum() for z in(.5,1,2,4)],e.max()))
            q=e.copy(); S=Image.new('RGB',(1200,960))
            for r in range(3):
                y,x=np.unravel_index(q.argmax(),q.shape); t=min(len(N)-2,max(1,int(SEEN[u][i+1][y,x])+(13 if i==0 else 0))); print('    %.2f at %d,%d frame %d'%(q[y,x],x*16+8,y*16+8,N[t])); cx,cy=min(max(x*16+8,80),1840),min(max(y*16+8,64),1016)
                for c in range(3): S.paste(Image.open(R+'%s_m_%d.png'%(u,N[t-1+c])).convert('RGB').crop((cx-80,cy-64,cx+80,cy+64)).resize((400,320)),(400*c,320*r))
                q[max(0,y-4):y+5,max(0,x-4):x+5]=-99
            S.save(R+'only_%s_%s.png'%(u,kind))
