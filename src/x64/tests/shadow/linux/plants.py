"""plants.py LIST N [SEED] > plants.tsv : (Ubuntu) machine code changes in our own compiled C++ of program `real`, to see whether the tests notice them.
LIST = output of `real list` cut to the functions wanted. A function = its adapter and what that calls directly inside our modules (two steps). Lines: address, place, old bytes, new bytes, kind, text."""
import sys,re,subprocess,random,collections
L=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]; N=int(sys.argv[2]); R=random.Random(int(sys.argv[3]) if len(sys.argv)>3 else 1)
sym={}; order=[]
for l in subprocess.run(['nm','-n','-S','--defined-only','real.sym'],capture_output=True,text=True).stdout.split('\n'):
    p=l.split()
    if len(p)==4 and p[2] in 'tTwW': sym[int(p[0],16)]=(int(p[1],16),p[3])
def dis(a):
    n,_=sym[a]; o=[]
    for l in subprocess.run(['objdump','-d','--no-show-raw-insn' if 0 else '-w','--start-address=%d'%a,'--stop-address=%d'%(a+n),'real.sym'],capture_output=True,text=True).stdout.split('\n'):
        m=re.match(r'\s*([0-9a-f]+):\t((?:[0-9a-f]{2} )+)\s*\t(.*)',l)
        if m: o.append((int(m[1],16),bytes.fromhex(m[2].replace(' ','')),m[3].split('#')[0].strip()))
    return o
BAD=re.compile(r'N3x322f_|N3x324cov_|N3x322b_|_ZNSt|_ZSt|N3ori|^_Z\w*(tick|hooked|dispatch|gstop|glog|slow_|ArgReader)|^_ZN3x32(4call|5gcall|7gmalloc|2ga|3cur)')
def code(a):
    seen=[a]; out=[]; q=[(a,0)]
    while q:
        x,d=q.pop(0); I=dis(x); c=set()                  # c = registers that hold the Cpu block: our adapter's own plumbing is not where people make mistakes, only its result is
        if x==a or 'CpuE' in sym[x][1]:
            c={'rdi'}
            for _,b,t in I[:40]:
                m=re.match(r'mov\s+%rdi,%(\w+)$',t)
                if m: c.add(m[1])
        out+=[(*y,c) for y in I]
        for _,b,t in I:
            m=re.match(r'(?:call|jmp)\s+([0-9a-f]+) <([^>+]+)>',t)
            if m and d<2 and len(seen)<6:
                y=int(m[1],16)
                if y in sym and y not in seen and not BAD.search(sym[y][1]) and sym[y][0]<6000: seen.append(y); q.append((y,d+1))
    return out
def ways(I):
    W=collections.defaultdict(list)
    for n,(a,b,t,C) in enumerate(I):
        if '$0xc0de' in t: continue
        def add(k,nb,s): W[k].append((a,b,nb,k,s))
        if 0x70<=b[0]<0x80: add('branch turned round',bytes([b[0]^1])+b[1:],t)
        elif b[0]==0x0f and 0x80<=b[1]<0x90: add('branch turned round',b[:1]+bytes([b[1]^1])+b[2:],t)
        m=re.search(r'(-?)0x([0-9a-f]+)\(%(\w+)',t); op=t.split()[0]
        if m and m[3] not in('rsp','rip') and m[3] not in C and op.startswith(('mov','add','sub','cmp','mul','and','or','test','div','ucomis','comis','cvt')):
            v=int(m[2],16)*(-1 if m[1] else 1)
            if 4<=v<0x78 and b.count(v)==1: i=b.index(v); add('wrong offset',b[:i]+bytes([v+4])+b[i+1:],t+' -> +4')
            elif v>=0x80 and b.count(v.to_bytes(4,'little'))==1: i=b.index(v.to_bytes(4,'little')); add('wrong offset',b[:i]+(v+4).to_bytes(4,'little')+b[i+4:],t+' -> +4')
        m=re.match(r'mov\w*\s+(%\w+|\$0x[0-9a-f]+),(-?0x[0-9a-f]+)?\(%(\w+)[^)]*\)$',t)
        if m and m[3] in C and not m[2]: add('result lost',b'\x90'*len(b),t)
        elif m and m[3] not in('rsp','rip') and m[3] not in C: add('write missing',b'\x90'*len(b),t)
        for pre in(b'\xf3\x0f',b'\xf2\x0f',b'\x0f'):
            for k in(0,1):
                q=b[k:]
                if b[:k] in(b'',b'\x41',b'\x44',b'\x45') or k==0:
                    if q.startswith(pre) and len(q)>len(pre) and q[len(pre)] in(0x58,0x5c) and op[:3] in('add','sub') and op[3:] in('ss','sd','ps'): i=k+len(pre); nb=b[:i]+bytes([0x58^0x5c^b[i]])+b[i+1:]; W['wrong sign'].append((a,b,nb,'wrong sign',t)) if not any(x[0]==a for x in W['wrong sign']) else None
        if re.match(r'(add|sub)[lq]?\s+%\w+,%\w+$',t) and '%rsp' not in t and '%rbp' not in t:
            i=1 if 0x40<=b[0]<0x50 else 0
            if b[i] in(1,0x29): add('wrong sign',b[:i]+bytes([b[i]^0x28])+b[i+1:],t)
        m=re.match(r'cmp[lbwq]?\s+\$0x([0-9a-f]+),',t)
        if m and int(m[1],16)<0x7f and b[-1]==int(m[1],16): add('wrong constant',b[:-1]+bytes([b[-1]+1]),t+' -> +1')
        m=re.match(r'call\s+[0-9a-f]+ <([^>+]+)>',t)
        if m and len(b)==5 and re.search(r'poolRelease|free|giveBack|[Rr]elease|putSmall|unlock|leave',m[1]): add('missing free','\x0f\x1f\x44\x00\x00'.encode('latin1'),t)
    return W
by=collections.defaultdict(list); R.shuffle(L); K=['branch turned round','wrong offset','write missing','result lost','wrong sign','wrong constant','missing free']; got=collections.Counter()
for p in L:
    if sum(got.values())>=N: break
    W=ways(code(int(p[3],16))) if int(p[3],16) in sym else {}
    for k in sorted(K,key=lambda k:got[k])[:2]:      # two faults a function, the kinds in turn
        if W.get(k): x=R.choice(W[k]); got[k]+=1; print('%s\t%x\t%s\t%s\t%s\t%s'%(p[0],x[0],x[1].hex(),x[2].hex(),x[3],x[4]))
print(dict(got),file=sys.stderr)
