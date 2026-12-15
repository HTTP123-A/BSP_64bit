# watch.py RUN : reads boot_RUN.exe twice a second from outside (only reading) until it ends, then says per mission in how many samples of the play state the player had a living unit,
# a prompt was open ([E18E6C]+4), the mission had ended ([game+7188]); each change is printed with the game clock
import os,sys,time,struct
run=sys.argv[1]; os.environ['PEEK']='boot_%s.exe'%run; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import peek; r=peek.r; S={}; last=None; k=0
f=lambda a: struct.unpack('<f',struct.pack('<I',r(a)))[0]
def name(g):
    n,p=r(g+0x2198),r(g+0x219C); return b''.join(struct.pack('<I',r(p+i)) for i in range(0,8,4))[:n].decode('latin1') if 0<n<9 and p else '?'
out=0
while out<6:
    g=r(0xE188A8)
    if not g: out+=1; time.sleep(.5); continue
    out=0
    if r(g+0x5D4)==0xD:
        u=r(0xE188D8); kind=r(u+0xC4) if u else 0; alive=bool(u) and r(u+0x5C)&0xFF==1 and (r(u+0x5C)>>8)&0xFF==0
        s=r(0xE18E6C); pr=bool(s) and (r(s+4)&0xFF)!=0; end=r(g+0x7188)!=0; m=name(g); x=S.setdefault(m,[0,0,0,0,set()])
        x[0]+=1; x[1]+=alive; x[2]+=pr; x[3]+=end; x[4].add('%X'%kind)
        now=(m,alive,pr,end,kind if alive else 0)
        if now!=last: last=now; print('%s clock %.1f unit %s kind %X, prompt %s, ended %s'%(m,f(r(0x1090AB0)+4),'alive' if alive else 'none',kind,'OPEN' if pr else 'no','YES' if end else 'no'),flush=True)
    time.sleep(.5)
for m,x in S.items(): print('SUM %s: %d samples, player unit alive %.0f %%, prompt open %.0f %%, mission ended %.0f %%, kinds %s'%(m,x[0],100*x[1]/x[0],100*x[2]/x[0],100*x[3]/x[0],' '.join(sorted(x[4]))))
