"""args.py DIR: number of argument words of call/callRegisters(address, ...) against ret n of the exe; and of replaced functions that are called by name"""
import re,sys,io,contextlib,pathlib
src=pathlib.Path(sys.argv[1]); F='C:/BSP/Battlestation Pacifics/MOD/agents/sub/fn_tools'; sys.dont_write_bytecode=True
sys.path[:0]=[F,F+'/ctx_src',F+'/lifter']; sys.argv=['ctx.py']; o=sys.stdout
with contextlib.redirect_stdout(io.TextIOWrapper(io.BytesIO())): import ctx
sys.stdout=o
import re
def ret(v):
    try: d=ctx.get(v)
    except Exception: return None
    ctx.sys.argv=['x','--asm']; r=None; L=ctx.asm(d); tail=None
    for l in L:
        m=re.search(r'\bret\b\s*(0x[0-9a-f]+|\d+)?',l)
        if m: r=int(m[1],0) if m[1] else 0
        m=re.search(r'\bjmp\s+(0x[0-9a-f]+)',l)
        if m: tail=int(m[1],16)
    return r if r is not None else ('tail',tail)
K={}
for f in src.rglob('*.*'):
    for m in re.finditer(r'\b(k\w+) = (0x[0-9A-F]{6})\b',f.read_text(encoding='utf8')): K[m[1]]=int(m[2],16)
def split(s):
    d=0; out=['']
    for c in s:
        if c in '([{': d+=1
        if c in ')]}': d-=1
        if c==',' and d==0: out.append(''); continue
        out[-1]+=c
    return [x.strip() for x in out if x.strip()]
n=0
for f in sorted(src.rglob('*.*')):
    s=f.read_text(encoding='utf8')
    for m in re.finditer(r'\b(call|callRegisters|callFloat)(?:<[^()]*?>)?\(',s):
        i=m.end(); d=1
        while d: d+=(s[i] in '([{')-(s[i] in ')]}'); i+=1
        a=split(s[m.end():i-1])
        if not a: continue
        t=a[0].split('::')[-1]; v=int(t,16) if t.startswith('0x') else K.get(t)
        w=a[-1] if a[-1].startswith('{') and len(a)>1 else '{}'; c=len(split(w[1:-1]))
        if v is None: continue
        r=ret(v); n+=1
        if isinstance(r,tuple) and r[1]: r=ret(r[1])
        if r!=4*c: print('%s:%d %s %X words %d ret %s'%(f.name,s[:m.start()].count('\n')+1,t,v,c,r))
print(n,'calls')
