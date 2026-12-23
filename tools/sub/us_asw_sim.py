# us_asw_sim.py - toy run of COTP-USN us_asw phase 1 (scaled scene of scale_release_stage, B20.6 balance of [realism] sub_ai): does a spawned
# computer boat reach its 800 m torpedo range (SubAttack.MaxTorpedoRange), how long until the shot, how long the escorts hear / see it first.
#   python -B tools/sub/us_asw_sim.py      (no game; geometry, speeds and sensor ranges only: no torpedo hits, no escort attacks)
import math, random, sys
KN=0.514444
VC=10*KN                      # convoy StartSpeed 10 (Liberty troop ~11 kn)
SUB_TOP=8*KN                  # Type B1 submerged ~8 kn
d=(-10103,-17806); n=math.hypot(*d); H=(d[0]/n,d[1]/n)   # convoy heading
# formation offsets from TroopTrans1 (scaled scene, world x,z)
TR=[(0,0),(500,0),(-500,0),(-250,500),(250,500),(0,1000)]
ES=[(-800,-300),(800,-300),(-800,800),(800,800),(0,-500)]
ARC,OMNI=800.0,449.0          # 1944 US DD true sonar ranges vs a WWII boat (zz_realism_x_recon: 1229/691 x 0.65)
EYE=620.0
def run(mode, creep_range, share, scope_s, seed, T=900):
    rnd=random.Random(seed)
    lead=(0.0,0.0)
    side=rnd.choice((-1,1)); sub=[side*rnd.uniform(1500,2300), -rnd.uniform(1700,3000)]
    t=0; dt=1.0; heard=0; seen=0; fired=None; up_since=None
    while t<T:
        lead=(VC*H[0]*t, VC*H[1]*t)
        trs=[(lead[0]+a,lead[1]+b) for a,b in TR]; ess=[(lead[0]+a,lead[1]+b) for a,b in ES]
        tgt=min(trs,key=lambda p:math.hypot(p[0]-sub[0],p[1]-sub[1])); r=math.hypot(tgt[0]-sub[0],tgt[1]-sub[1])
        near=min(math.hypot(e[0]-sub[0],e[1]-sub[1]) for e in ess)
        thr=1.0
        if mode=='real' and near<creep_range: thr=share
        v=SUB_TOP*thr
        # seconds to shot (run in to 800 m at its speed)
        sts=max(0.0,(r-800)/max(v,0.5))
        up = True if mode=='game' else sts<=scope_s
        noise = 1.0 if mode=='game' else 0.7+0.5*thr
        # heard by an escort (omni all round; the arc ahead counted as omni*1.4 average) at <=17 kn: all escorts at 10 kn
        if any(math.hypot(e[0]-sub[0],e[1]-sub[1])<=OMNI*1.3*noise for e in ess): heard+=1
        if up and near<=EYE: seen+=1
        if r<=800: fired=t; break
        # pursuit toward the target with lead (aim where it will be)
        lt=r/max(v,0.5); aim=(tgt[0]+VC*H[0]*min(lt,120),tgt[1]+VC*H[1]*min(lt,120))
        dx,dz=aim[0]-sub[0],aim[1]-sub[1]; dd=math.hypot(dx,dz) or 1
        sub[0]+=v*dt*dx/dd; sub[1]+=v*dt*dz/dd; t+=dt
    return fired, heard, seen
if __name__ == '__main__':
  cases=[('game',0,1,0),('real',3000,1/3,60),('real',1200,1/3,60),('real',1500,1/3,60),('real',1200,0.4,60),('real',3000,0.5,60)]
  for c in cases:
    R=[run(c[0],c[1],c[2],c[3],s) for s in range(400)]
    f=[x for x in R if x[0] is not None]
    print('%-4s creep %5d share %.2f: fires %3d%%, time to shot %4.0f s, heard before shot %4.0f s, scope seen %3.0f s' % (c[0],c[1],c[2],100*len(f)/len(R),
        sum(x[0] for x in f)/max(len(f),1), sum(x[1] for x in R)/len(R), sum(x[2] for x in R)/len(R)))
