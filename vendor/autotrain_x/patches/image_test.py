# image_test.py [bsp_guest.exe bsp_guest.json]: runs the patched places of the image in Unicorn (32-bit) and compares with the rules of the DLL's features, written down again here in Python.
import sys,os,struct,json,random
from unicorn import *; from unicorn.x86_const import *
H=os.path.dirname(os.path.abspath(__file__)); a=sys.argv[1:] or [H+'/../obj/bsp_guest.exe',H+'/../obj/bsp_guest.json']; b=open(a[0],'rb').read(); J=json.load(open(a[1])); F={k:int(v,16) for k,v in J['functions'].items()}
MUT=int(os.environ.get('MUT','-1'))   # flip one byte of the new code: the test must notice (image_test.py is run by mutate())
pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o0=pe+24+struct.unpack_from('<H',b,pe+20)[0]
u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(0x400000,0xE61000+0x1000)
for i in range(n):
    vs,va,rs,ra=struct.unpack_from('<IIII',b,o0+40*i+8); u.mem_write(0x400000+va,b[ra:ra+rs])
OBJ,STK,STOP=0x20000000,0x30000000,0x31000000; u.mem_map(OBJ,0x100000); u.mem_map(STK,0x10000); u.mem_map(STOP,0x1000)
G=[UC_X86_REG_EAX,UC_X86_REG_ECX,UC_X86_REG_EDX,UC_X86_REG_EBX,UC_X86_REG_ESP,UC_X86_REG_EBP,UC_X86_REG_ESI,UC_X86_REG_EDI]
w=lambda p,x:u.mem_write(p,struct.pack('<I',x&0xffffffff)); wf=lambda p,x:u.mem_write(p,struct.pack('<f',x)); r=lambda p:struct.unpack('<I',u.mem_read(p,4))[0]; rf=lambda p:struct.unpack('<f',u.mem_read(p,4))[0]; f32=lambda x:struct.unpack('<f',struct.pack('<f',x))[0]
now=[1000]; calls=[]; stub={}
def imp(slot,nargs,fn): v=STOP+0x100+len(stub)*16; stub[v]=(nargs,fn); w(slot,v)
def fake(va,nargs,fn): stub[va]=(nargs,fn)
seen=set()
def hook(uc,addr,size,_):
    if addr==0x7D99C0: seen.add(u.reg_read(UC_X86_REG_ECX))
    if addr in stub:
        k,fn=stub[addr]; sp=u.reg_read(UC_X86_REG_ESP); ret=r(sp); ar=[r(sp+4+4*i) for i in range(abs(k))]; x=fn(*ar); 
        if x is not None: u.reg_write(UC_X86_REG_EAX,x&0xffffffff)
        u.reg_write(UC_X86_REG_ESP,sp+4+(4*k if k>0 else 0)); u.reg_write(UC_X86_REG_EIP,ret)
u.hook_add(UC_HOOK_CODE,hook)
REG=dict(eax=0,ecx=1,edx=2,ebx=3,ebp=5,esi=6,edi=7)
def run(va,until=STOP,args=(),sp=STK+0x8000,count=200000,**reg):
    for i in range(8): u.reg_write(G[i],0x11110000+i)
    u.reg_write(UC_X86_REG_ESP,sp); w(sp,STOP)
    for i,x in enumerate(args): w(sp+4+4*i,x)
    for k,x in reg.items(): u.reg_write(G[REG[k]],x)
    u.reg_write(UC_X86_REG_EFLAGS,0x202); before=[u.reg_read(g) for g in G]
    u.emu_start(va,until,count=count); eip=u.reg_read(UC_X86_REG_EIP); assert eip==until,'stopped at %08X'%eip
    return before,[u.reg_read(g) for g in G]
bits=lambda x:struct.unpack('<I',struct.pack('<f',x))[0]
N=[0]
def ok(c,t): N[0]+=1; assert c,t
imp(0xCE22AC,0,lambda:now[0]); rnd=random.Random(5); V=J['settings']
if MUT>=0:
    lo=int(J['code'][0],16); c=sorted(F.values())[0]; code=[p for p in range(c,0x1252C40)]; p=code[MUT%len(code)]; x=u.mem_read(p,1)[0]; u.mem_write(p,bytes([x^(1<<(MUT%8))]))
def jetland():
    ctl,pl,cl=OBJ,OBJ+0x1000,OBJ+0x3000
    for k in range(400):
        jet=rnd.random()<.3; mx=rnd.choice([rnd.uniform(60,300),110.0,109.9]); st=rnd.uniform(10,60); t=rnd.uniform(20,200); w(ctl+0x2F0,pl if k%9 else 5); w(pl+0x538,cl); u.mem_write(cl+0x144,bytes([jet])); wf(cl+0x188,mx); wf(cl+0x184,st); wf(ctl+0x2B4,t)
        x0,x1=1.5,2.5; u.reg_write(UC_X86_REG_XMM0,bits(x0)); u.reg_write(UC_X86_REG_XMM1,bits(x1)); be,af=run(0x12519E0,eax=ctl); exp=f32(t)
        if k%9 and (jet or f32(mx)>=f32(V['JL_MIN_MAXSPD'])): exp=min(exp,min(f32(f32(st)*V['JL_FACTOR']),V['JL_CAP_MAX']))
        ok(rf(ctl+0x2B4)==exp,('limit',jet,mx,st,t,rf(ctl+0x2B4),exp)); ok(af[:4]==be[:4] and af[5:]==be[5:] and af[4]==be[4]+4,'registers'); ok(u.reg_read(UC_X86_REG_XMM0)&0xffffffff==bits(x0) and u.reg_read(UC_X86_REG_XMM1)&0xffffffff==bits(x1),'xmm')
def binoc():
    val,lim,act,ris,fal=[OBJ+16*i for i in range(5)]; z=f32(1/f32(1/V['BINOC_ZOOM']))
    ok(u.mem_read(0x42C61D,2)==b'\xeb\x0a','offset')
    th,st=r(0x51EC0D),r(0x51EC26)
    im,ac=OBJ+0x2000,OBJ+0x4000; w(im+4,ac); w(0xE188A8,OBJ+0x3000); w(0xE198C4,OBJ+0x3800); w(OBJ+0x3884,0); dev=[0]; press=[0]; fake(0x4BEC00,0,lambda:im); fake(0xA92090,0,lambda:dev[0]); fake(0x4C43C0,1,lambda k_:press[0])
    for k in range(400):                                                      # the stepper with our cells = the stepper with zoom z in its constants
        a=(0,bits(rnd.uniform(.001,.2)),act,ris,fal,0); start=[rnd.choice([1.0,z,rnd.uniform(z,1)]),rnd.choice([1.0,z]),rnd.getrandbits(1),rnd.getrandbits(1),rnd.getrandbits(1)]
        res=[]; dev[0]=rnd.random()<.3; press[0]=rnd.random()<.6; ax=[rnd.choice([0.,0.,.5]),rnd.choice([0.,.7])]
        for way in range(2):
            wf(ac+0x15E4,ax[0]); wf(ac+0x2A24,ax[1])
            wf(val,start[0]); wf(lim,start[1]); [u.mem_write(p,bytes([x,0,0,0])) for p,x in zip((act,ris,fal),start[2:])]
            if way==0: run(F['BinocStep'],args=a,ecx=val,edx=lim)
            else:
                u.mem_write(th,struct.pack('<f',z)); u.mem_write(st,struct.pack('<d',1-z)); run(0x51EAA0,args=(bits(f32(1/V['BINOC_ZOOM'])),)+a[1:],ecx=val,edx=lim); u.mem_write(th,struct.pack('<f',.25)); u.mem_write(st,struct.pack('<d',.75))
            res.append(bytes(u.mem_read(OBJ,80)))
            ok(struct.unpack('<f',u.mem_read(th,4))[0]==.25 and struct.unpack('<d',u.mem_read(st,8))[0]==.75,'cells back')
        ok(res[0]==res[1],'stepper')
    ok(abs(rf(r(0x51E800))-z)<1e-9 and r(0x548602)==r(0x51E800),'value')
def draw():
    L=OBJ+0x100; w(0x108FE88,L); cap=V['DRAW_CAP']
    for s in [int(p['va'],16) for p in J['places'] if p['group']=='drawlist' and p['new'][:2]=='e8']:
        for v in (0,5,cap-1,cap,cap+3):
            w(L+8,v); u.reg_write(UC_X86_REG_ESP,STK+0x7000); w(STK+0x7000,L+8); u.emu_start(s,s+6); ok(u.reg_read(UC_X86_REG_EAX)==(v+1 if v<cap else cap+1) and r(L+8)==(v+1 if v<cap else v) and u.reg_read(UC_X86_REG_ESP)==STK+0x7004,('append',hex(s),v))
    for v in (0,77,cap-1,cap,cap+3):
        w(L+8,v); w(OBJ+0x900,cap+50); _,af=run(F['DrawCount'],args=(L+8,)); ok((af[0],r(L+8))==((v+1,v+1) if v<cap else (cap+1,v)),('count',v)); _,af=run(F['DrawCount'],args=(OBJ+0x900,)); ok(af[0]==cap+51 and r(OBJ+0x900)==cap+51,'other counter')
    ok(r(0xBED20F)==cap+1,'room')
def listener():
    got=[]; fake(0x980D30,2,lambda a,b_:got.append((a,b_)) or 7); v=0x8C6AE7
    for m in (0,OBJ):
        got.clear(); sp=STK+0x7000; w(sp,1); w(sp+4,2)
        for i in range(8): u.reg_write(G[i],0)
        u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,m); u.emu_start(v,v+5); ok(u.reg_read(UC_X86_REG_ESP)==sp+8 and got==([(1,2)] if m else []),'manager')
    for c,e,node,to in ((0,0,5,0x980DD6),(OBJ,9,9,0x980DD6),(OBJ,9,OBJ+64,0x980DB2)):
        w(OBJ+4,e); sp=STK+0x7000; w(sp+0x14,node); u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_EBP,c); u.emu_start(0x980D9B,to,count=40); ok(u.reg_read(UC_X86_REG_EIP)==to and u.reg_read(UC_X86_REG_EDI)==node and u.reg_read(UC_X86_REG_ESP)==sp,'listener')
def fade():
    S,nm,t1,t2=OBJ,OBJ+0x400,OBJ+0x500,OBJ+0x600
    for k in range(300):
        s=rnd.choice([b'luaMoveToPh2',b'abc',b'']); q=rnd.choice([s,s.upper(),s.lower(),s[:-1]+b'x' if s else s]); u.mem_write(t1,s+b'\0'); u.mem_write(t2,q+b'\0'); w(S+0xCC,len(s) if rnd.random()<.9 else 0); w(S+0xD0,t1); d=rnd.choice([0.,1.]); e=rnd.choice([0.,1.]); left,sec=rnd.choice([0.,1.,3.]),rnd.choice([1.,3.]); wf(S+0xC4,d); wf(S+0xC8,left); w(nm,len(q)); w(nm+4,t2)
        keep=len(q)>0 and r(S+0xCC)==len(q) and d==e and left<=sec and s.lower()==q.lower(); sp=STK+0x6000
        for i in range(8): u.reg_write(G[i],0x777+i)
        u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,S); w(sp,STOP); w(sp+4,bits(e)); w(sp+8,bits(sec)); w(sp+12,nm); end=STOP if keep else 0x5B9BAA; u.emu_start(0x5B9BA0,end,count=500)
        ok(u.reg_read(UC_X86_REG_EIP)==end,('fade',keep)); ok(u.reg_read(UC_X86_REG_ESP)==sp+(16 if keep else 0) and (keep or u.reg_read(UC_X86_REG_ECX)==S),'fade stack')
        if not keep: ok(u.reg_read(UC_X86_REG_XMM0)&0xffffffff==bits(e),'xmm0'); ok(abs(u.reg_read(UC_X86_REG_ST0)[0] if isinstance(u.reg_read(UC_X86_REG_ST0),tuple) else 1)>0,'st0'); u.reg_write(UC_X86_REG_FPTAG,0xffff)
def tree(ids):                                                                # std::map of the effect manager
    m,h=OBJ+0x8000,OBJ+0x8100; w(0xF87664,m); w(m+8,h); u.mem_write(h,bytes(32)); u.mem_write(h+0x15,b'\1'); at=[OBJ+0x8200]
    def mk(l):
        if not l: return h
        i=len(l)//2; p=at[0]; at[0]+=32; L_=mk(l[:i]); R_=mk(l[i+1:]); w(p,L_); w(p+8,R_); w(p+0xC,l[i]); u.mem_write(p+0x15,b'\0'); return p
    w(h+4,mk(sorted(ids)))
def effects():
    for k in range(150):
        ids=rnd.sample(range(700,740),rnd.randrange(0,30)); tree(ids)
        for q in (724,700,739): _,af=run(F['EffectLoaded'],ecx=q); ok(af[0]==(q in ids),('loaded',q))
        hit=[]; fake(0x871BA0,1,lambda flag:hit.append((u.reg_read(UC_X86_REG_ECX),u.reg_read(UC_X86_REG_EDX),flag)) or 0x55); w(OBJ,99); sp=STK+0x5000; w(sp,3); u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,OBJ); u.reg_write(UC_X86_REG_EDX,0x44); u.emu_start(0x122FC05,0x122FC0A)
        ok(hit==([(OBJ,0x44,3)] if 724 in ids else []) and u.reg_read(UC_X86_REG_ESP)==sp+4 and u.reg_read(UC_X86_REG_EAX)==(0x55 if 724 in ids else OBJ) and r(OBJ)==(99 if 724 in ids else 0),'afterburn')
def flames():
    for va,back,push in ((0x7D03A0,0x7D03A7,2),(0x7B9590,0x7B9599,1)):
        for mine in (0,1):
            for act in (0,2):
                hit=[]; fake(0x122FB6B,0,lambda:(hit.append(1),w(0x123010C,0),None)[2]); w(0x123010C,act); w(0x1230108,OBJ if mine else OBJ+4); w(0x1230100,5); u.mem_write(0x1230120,b'\7'); w(OBJ+0xDF4,0xABC); sp=STK+0x7000
                for i in range(8): u.reg_write(G[i],0x300+i)
                u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,OBJ); u.emu_start(va,back,count=500); R=[u.reg_read(g) for g in G]
                ok(len(hit)==int(bool(mine and act)) and (r(0x1230108)==0 and r(0x1230100)==0 and u.mem_read(0x1230120,1)==b'\0')==bool(mine and act),('flames',mine,act)); ok(R[4]==sp-4*push and R[0]==0x300 and R[2]==0x302 and R[7]==0x307,'regs')
                ok((R[1],r(sp-4),r(sp-8))==(OBJ,0xffffffff,0xC8CF2F) if push==2 else (R[1],R[6],r(sp-4))==(0xABC,OBJ,0x306),'start of the function')
    for act in (0,3): hit=[]; fake(0x122FB6B,0,lambda:(hit.append(1),w(0x123010C,0),None)[2]); w(0x123010C,act); u.reg_write(UC_X86_REG_ESP,STK+0x7000); u.emu_start(0x122F9C0,0x122F9CA); ok(len(hit)==bool(act) and r(0x123010C)==0,'take over')
def engine():
    ctl,pl,cl,comp=OBJ,OBJ+0x1000,OBJ+0x3000,OBJ+0x4000; w(ctl+0xB8,pl); w(pl+0x538,cl); sp_v=[0.]; tree([900,901,902,903])
    def speed(): v=sp_v[0]; w(STOP+0x80,bits(v)); u.mem_write(STOP+0xF00,b'\xd9\x05'+struct.pack('<I',STOP+0x80)+b'\xc3'); u.reg_write(UC_X86_REG_EIP,STOP+0xF00)
    u.mem_write(0x7D99C0,b'\xd9\x05'+struct.pack('<I',STOP+0x80)+b'\xc3')
    fx=r(0x122FA32); loaded=[]; fake(0x870CD0,1,lambda fl:(w(u.reg_read(UC_X86_REG_ECX),0x7000+u.reg_read(UC_X86_REG_EDX)),loaded.append(u.reg_read(UC_X86_REG_EDX)),u.reg_read(UC_X86_REG_ECX))[2])
    files=[True]; imp(0xCE2120,1,lambda p:0x20 if files[0] else 0xffffffff); names={b'EFX_JetFlame_S':900,b'EFX_JetFlame_M':901,b'EFX_JetFlame_L':902,b'EFX_JetFlame_XL':903}; fake(0x871750,1,lambda p:names.get(bytes(u.mem_read(r(p+4),20)).split(b'\0')[0],-1) if r(p) else -1)
    def pre():
        loaded.clear(); sp=STK+0x7000; w(sp,1); u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,OBJ+0x900); u.reg_write(UC_X86_REG_EDX,17); u.emu_start(0x7D30C2,0x7D30C7); ok(u.reg_read(UC_X86_REG_EAX)==OBJ+0x900 and r(OBJ+0x900)==0x7011 and u.reg_read(UC_X86_REG_ESP)==sp+4,'class effect'); return list(loaded)
    ok(pre()==[17],'all there'); tree([901]); files[0]=False; ok(pre()==[17],'no file'); files[0]=True; n2=names.pop(b'EFX_JetFlame_S'); ok(pre()==[17,902,903],'no definition'); names[b'EFX_JetFlame_S']=n2; tree([]); ok(pre()==[17,900,901,902,903],'preload'); tree([900,901,902,903])
    run_after=[]; fake(0x122F940,0,lambda:run_after.append(1))
    # model of JetFlameStep
    st=dict(thr=0.,last=0,band=0,cand=-1,since=0,flame=0,stopping=False,cnt=0); w(0x123010C,0); w(0x1230128,0); w(0x1230100,0)
    for k in range(3000):
        now[0]+=rnd.choice([16,16,33,100]); t=now[0]
        if k%150==0: base=rnd.choice([0.,.3,.5,.7,.95,1.,float('nan')])
        bo=(k//90)%5==4; jets=0 if (k//500)%3==2 else 2; w(cl+0x254,jets); wf(pl+0x9F0,base); u.mem_write(pl+0x9F8,bytes([bo])); w(STOP+0x80,bits(120.)); act=rnd.choice([0,2]) if st['flame'] else 0; w(0x123010C,act); cnt=rnd.randrange(5); w(0x1230128,cnt); slot=0 if rnd.random()<.1 else r(0x1230100); w(0x1230100,slot)
        run_after.clear(); be,af=run(0x60AF2B,until=0x60AF30,esi=ctl); ok(run_after==[1] and af[:4]==be[:4] and af[4:]==be[4:],'afterburn still runs'); exp_cnt,exp_slot=cnt,slot
        if jets==0: st['flame']=0
        else:
            if st['stopping']: exp_cnt=max(0,cnt-st['cnt']); st['stopping']=False; st['band']=0
            if st['flame'] and st['band']>0 and not slot: exp_slot=0x7000+899+st['band']
            thr=f32(base); thr=thr if 0<=thr<=1.5 else 0.; dt=f32(f32(t-st['last'])*f32(.001)) if st['last'] else 0.; st['last']=t; tau=1.5 if thr>st['thr'] else 2.; a_=1. if dt>=tau else f32(dt/tau); st['thr']=f32(st['thr']+f32(f32(thr-st['thr'])*a_)); x=st['thr']
            want=4 if bo else 0 if x<.25 else 1 if x<f32(.6) else 2 if x<f32(.9) else 3
            if want!=st['cand']: st['cand']=want; st['since']=t
            if not(want==st['band'] or (not bo and t-st['since']<300)):
                if st['flame'] and act: st['flame']=0; st['stopping']=True; st['cnt']=act
                else:
                    st['band']=want; st['flame']=int(want!=0)
                    if want: exp_slot=0x7000+899+want
        ok(u.mem_read(fx,1)[0]==st['flame'] and r(0x1230128)==exp_cnt and r(0x1230100)==exp_slot,('flame',k,st,exp_slot,r(0x1230100)))
    for k in range(300):                                                      # propeller
        sv=rnd.choice([rnd.uniform(-20,200),0.,float('nan')]); good=f32(sv) if sv==sv else None; w(STOP+0x80,bits(60.)); w(cl+0x254,0); bo=rnd.random()<.3; u.mem_write(pl+0x9F8,bytes([bo])); run(0x60AF2B,until=0x60AF30,esi=ctl); w(STOP+0x80,bits(sv)); run(0x60AF2B,until=0x60AF30,esi=ctl); v=good if good is not None else 60.; late=rnd.random()<.2; other=rnd.random()<.2; now[0]+=501 if late else 499
        t=rnd.uniform(0,1.3); w(comp+4,OBJ+0x7000 if other else pl); w(comp+0xC,3); sp=STK+0x7000; wf(sp+0x1C,t); t=f32(t)
        for i in range(8): u.reg_write(G[i],0x900+i)
        u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ESI,comp); u.emu_start(0x7EB6D2,0x7EB6D7,count=500); R=[u.reg_read(g) for g in G]; ok(R[7]==0 and R[:4]==[0x900,0x901,0x902,0x903] and R[4]==sp and R[6]==comp,'rotor regs')
        a_=min(f32(max(v,0.)/100.),f32(1.3)); m=max(t+.25*a_*(1-min(t,1.)),.6*a_)*(1.25 if bo else 1.); ok(abs(rf(sp+0x1C)-(t if late or other else m))<3e-7*3,('rotor',rf(sp+0x1C),m))
    ok(seen=={pl+0xAB0},'speed of the plane')
    app,cam,plat,vt=OBJ+0x9000,OBJ+0xC000,OBJ+0xD000,OBJ+0xD100; w(0xE188A8,app); w(app+0x1ED4,cam); w(plat,vt); w(vt+0x20,STOP+0xE00); hit=[]; fake(STOP+0xE00,0,lambda:hit.append(u.reg_read(UC_X86_REG_ECX)))
    for k in range(200):
        w(cl+0x254,0 if k%2 else 1); u.mem_write(pl+0x9F8,bytes([k%3!=0])); run(0x60AF2B,until=0x60AF30,esi=ctl); w0=now[0]; wait=rnd.choice([0,149,151]); now[0]+=wait; cur,mx,mn=rnd.choice([0,.01,.5]),rnd.choice([0,.015,1.]),rnd.choice([0,.03]); wf(cam+0x1C0,cur); wf(cam+0x1C4,mx); wf(cam+0x1C8,mn); hit.clear()
        u.reg_write(UC_X86_REG_ESP,STK+0x7000); u.reg_write(UC_X86_REG_ESI,plat); u.emu_start(0xBEC1F7,0xBEC200,count=500); want=max(f32(min(.02,mx) if mx>0 else .02),f32(mn)); on=k%2 and k%3!=0 and wait<150
        ok(hit==[plat] and rf(cam+0x1C0)==(max(f32(cur),want) if on else f32(cur)),('shake',k,rf(cam+0x1C0),want,on)); now[0]+=1000; run(F['FrameCall'],until=STOP,esi=plat)
def position():
    mem={}; 
    def vq(p,m,n_): ok(n_==28,'size'); s=mem.get(p>>12,(0x10000,1)); w(m+16,s[0]); w(m+20,s[1]); return 28
    imp(0xCE2070,3,vq); e=OBJ+0x20000
    for k,(st,vt,c8,good) in enumerate([((0x1000,4),0xD0BF80,1,1),((0x1000,4),0xD0BF80,0,1),((0x1000,4),0x1234,0,0),((0x1000,4),0x1234,1,1),((0x10000,1),0xD0BF80,1,0),((0x1000,0x104),0xD0BF80,1,0),((0x1000,1),0xD0BF80,1,0),((0x2000,4),0xD0BF80,1,0)]):
        mem.clear(); mem[e>>12]=st; w(e,vt); u.mem_write(e+0xC8,bytes([c8])); now[0]+=50; sp=STK+0x4000
        for i in range(8): u.reg_write(G[i],0x500+i)
        u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ESI,e); to=0x8A7C2B if good else 0x8A7C4B; u.emu_start(0x8A7C24,to,count=2000); fl=u.reg_read(UC_X86_REG_EFLAGS)
        ok(u.reg_read(UC_X86_REG_EIP)==to and u.reg_read(UC_X86_REG_ESP)==sp and u.reg_read(UC_X86_REG_ESI)==e and [u.reg_read(G[i]) for i in(3,5,7)]==[0x503,0x505,0x507],('unit',k)); ok(not good or bool(fl&0x40)==(c8==0),'zero flag'); ok(good or u.mem_read(sp+0x524,1)==b'\4','unwind state')
    log=[]
    for va,k,nm in ((0xA673D0,0,'top'),(0xA673E0,0,'settop'),(0xA679C0,0,'nil'),(0xA679D0,2,'num'),(0xA67A50,0,'str')): fake(va,k,(lambda nm:lambda *x:(ok(u.reg_read(UC_X86_REG_ECX)==OBJ,'Lua state'),log.append((nm,u.reg_read(UC_X86_REG_EDX) if nm in('settop','str') else x)))[1] or (tops[0] if nm=='top' else None))(nm))
    tops=[2]; w(0xE0BB84,r(0xE0BB84)); g_=r(0xE0BB84); bad=[0]
    def orig(): 
        if bad[0]: w(cell,1)
        return 1
    cell=int(J['data']['gp_bad'],16); fake(0x8A7B00,0,orig)
    for bad[0] in (0,1): log.clear(); _,af=run(g_,ecx=OBJ); ok(af[0]==1 and [x[0] for x in log]==(['top','settop','nil'] if bad[0] else ['top']) and (not bad[0] or log[1][1]==2),('GetPosition',log))
    P={p['what'].split()[0]:int.from_bytes(bytes.fromhex(p['new']),'little') for p in J['places'] if p['group']=='sandbox'}
    for t in (0,1): tops[0]=t; log.clear(); _,af=run(P['os.execute'],ecx=OBJ); ok(af[0]==1 and log[-1][0]=='num' and struct.unpack('<d',struct.pack('<II',*log[-1][1]))[0]==float(t>0),'execute')
    _,af=run(P['os.exit'],ecx=OBJ); ok(af[0]==0,'exit'); log.clear(); _,af=run(P['io.popen'],ecx=OBJ); ok(af[0]==2 and [x[0] for x in log]==['nil','str'],'popen'); log.clear(); _,af=run(P['package.loadlib'],ecx=OBJ); ok(af[0]==3 and [x[0] for x in log]==['nil','str','str'],'loadlib')
def recoil():
    V_=OBJ+0x100
    for idx in (0,1,3,7):
        for n_ in (None,0,1,4):
            beg=0 if n_ is None else OBJ+0x400; w(V_+4,beg); w(V_+8,beg+20*(n_ or 0)); good=n_ is not None and idx<n_; sp=STK+0x7000
            for i in range(8): u.reg_write(G[i],0x600+i)
            for rg,x in ((UC_X86_REG_ESP,sp),(UC_X86_REG_ECX,idx),(UC_X86_REG_EDI,V_)): u.reg_write(rg,x)
            to=0x7309AC if good else 0x7309DD; u.emu_start(0x7309A4,to,count=200); R=[u.reg_read(g) for g in G]; ok(u.reg_read(UC_X86_REG_EIP)==to and R[3:]==[0x603,sp,0x605,0x606,V_] and (not good or R[0]==beg+20*idx),('recoil',idx,n_))
for t in (recoil,jetland,binoc,draw,listener,fade,effects,flames,engine,position):
    k=N[0]; t(); 
    if MUT<0: print('%-9s %6d checks ok'%(t.__name__,N[0]-k))
print('image test ok')
