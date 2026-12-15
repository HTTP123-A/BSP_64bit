"""d.py [-a|-c] VA...|@NamePrefix|lo-hi : compact view; -a asm always, -c C always"""
import sys,re,pickle,io,contextlib,json
F='C:/BSP/Battlestation Pacifics/MOD/agents/sub/fn_tools'; S='C:/Users/ngqua/AppData/Local/Temp/claude/s/815193330760/scratchpad/'
args=sys.argv[1:]; sys.dont_write_bytecode=True
sys.path[:0]=[F,F+'/ctx_src',F+'/lifter']; sys.argv=['ctx.py']
_o=sys.stdout
with contextlib.redirect_stdout(io.TextIOWrapper(io.BytesIO())) as _:
    import ctx
sys.stdout=_o; sys.stdout.reconfigure(encoding='utf-8',errors='replace')
U={m[0]:m for m in pickle.load(open(S+'menu.pkl','rb')) if not m[4]}
try: DONE=set(json.load(open(S+'done.json')))
except Exception: DONE=set()
mode=None; vs=[]; shown=set()
for a in args:
    if a in('-a','-c'): mode=a
    elif a[0]=='@': vs+=[v for v in sorted(U) if U[v][1].startswith(a[1:]) and v not in DONE]
    elif '-' in a: lo,hi=[int(x,16) for x in a.split('-')]; vs+=[v for v in sorted(U) if lo<=v<=hi and v not in DONE]
    else: vs.append(int(a,16))
CC=dict(je='==',jne='!=',jl='<',jle='<=',jg='>',jge='>=',jb='<u',jbe='<=u',ja='>u',jae='>=u')
def asm(d,addr=True):
    ctx.sys.argv=['x','--asm']; L=ctx.asm(d); out=[]; cur=''; cmpv=None; it=[]
    for l in L:
        m=re.match(r'([ >])([0-9A-F]+)\s+(\S+)\s*(.*?)(?:\s+; (.*))?$',l)
        if m: it.append(list(m.groups()))
    i=0
    def flush():
        nonlocal cmpv,cur
        if cmpv: cur+=cmpv[2]+'; '; cmpv=None
    for t,a,o,s,c in it:
        s=s.replace(', ',',').replace(' + ','+').replace(' - ','-').replace('b[','b:[').replace('word ptr ','w:')
        if t=='>':
            flush()
            if cur.strip(): out.append(cur)
            cur=a[-4:]+': '
        if c:
            if o in('call','jmp'):
                z=re.search(r'0x([0-9a-f]{6,7})\b',s); nm=c.split(' ')[0]
                if nm.startswith('sub_') or (nm==z[1]): s=z[1].upper()
                elif '!' in c: s=c
                else:
                    v=int(z[1],16); s='%s%s'%(nm,'' if v in shown else '@%X'%v); shown.add(v)
            elif 'ss' in o or o[0]=='f': s=re.sub(r'(q?)\[0x[0-9a-f]{6,7}\]',lambda q:c.split(' ')[0],s,count=1)
            elif "'" in c and len(c)>5: s=re.sub(r'0x[0-9a-f]{6,7}',lambda q:c,s,count=1)
        s=re.sub(r'0x([0-9a-f]+)',lambda q:q[1].upper(),s)
        if o[0]=='j': s=re.sub(r'^00?([0-9A-F]{6})$|^([0-9A-F]{6})$',lambda q:(q[1] or q[2])[-4:],s)
        p=s.split(',')
        if o in('cmp','test','comiss','ucomiss'): flush(); cmpv=(o,p,o+' '+s); continue
        if o in CC and cmpv:
            o2,p2,_=cmpv; cmpv=None
            cond=(p2[0] if o in('je','jne') and p2[0]==p2[1] else p2[0]+'&'+p2[1]) if o2=='test' else p2[0]
            if o2=='test': cond={'je':'!('+cond+')' if '&' in cond else '!'+cond,'jne':cond}.get(o,p2[0]+CC[o]+'0')
            else: cond=p2[0]+CC[o]+p2[1]
            cur+='jump %s if %s; '%(s,cond); continue
        if not o.startswith('j') and o not in('mov','push','lea','pop','movss'): flush()
        elif cmpv and o in('mov','push','lea','pop','movss'): pass
        else: flush()
        if o in('mov','movss','movaps'): x='='.join(p)
        elif o=='lea': x=p[0]+'=&'+','.join(p[1:])
        elif o=='xor' and p[0]==p[1] or o in('xorps',) and p[0]==p[1]: x=p[0]+'=0'
        elif o in('add','addss'): x=p[0]+'+='+p[1]
        elif o in('sub','subss'): x=p[0]+'-='+p[1]
        elif o=='mulss': x=p[0]+'*='+p[1]
        elif o in('nop','int3'): continue
        else: x=o+(' '+s if s else '')
        cur+=x+'; '
        if len(cur)>240: out.append(cur); cur=' '
    flush(); out.append(cur); T='\n'.join(out)
    T=re.sub(r'push -1; push C[0-9A-F]{5}; eax=fs:\[0\]; push eax; (?:fs:\[0\]=esp; )?','SEH ',T)
    T=re.sub(r'(?:(push \w\w\w; )?eax=\[E18530\]; eax\^?=?xor eax,esp; )','COOKIE ',T)
    T=re.sub(r'xor eax,esp; (?:\[esp\+\w+\]=eax; )?','',T); T=T.replace('eax=[E18530]; ','')
    T=re.sub(r'LIBCRT_unmatched_00bf6713(@BF6713)?','BADIT',T)
    return T.split('\n')
BC=re.compile(r'if \(\([^;{}]*?\{\s*LIBCRT_unmatched_00bf6713\(\); \}',re.S)
def ccode(d):
    ctx.sys.argv=['x']; b,w=ctx.clean(d['c'],d); t='\n'.join(x for x in b if not re.match(r'\s*(ExceptionList|uStack_4 =|local_4 = |LIBCRT_unmatched_00bf6713)',x))
    t=re.sub(r'\n\s*if \([^\n]*\{\n\s*LIBCRT_unmatched_00bf6713\(\); \}','',t)
    t=re.sub(r'\(\*\*\(code \*\*\)\(\*\(?(?:int \*\))?([\w>&-]+)\)? \+ (0x[0-9a-f]+|\d+)\)\)\(',lambda m:'%s.v%X('%(m[1],int(m[2],0)),t)
    t=re.sub(r'\(\*\*\(code \*\*\)\(\*(.{1,60}?) \+ (0x[0-9a-f]+|\d+)\)\)\(',lambda m:'(%s).v%X('%(m[1],int(m[2],0)),t)
    return t
def show(v):
    d=ctx.get(v); cs=[q[0] for q in d['callers']]; ctx.rows(cs+[v]); sl=d.get('slots') or []
    print('== %X %s n%d ret%s in:%s res:%s c:%s%s'%(v,ctx.nm(v),d['n'],d['pops'],d.get('inp'),d.get('res'),','.join('%X'%c if not ctx.NM[c][0] else '%X %s'%(c,ctx.nm(c)[:34]) for c in cs[:2])+('+%d'%(len(cs)-2) if len(cs)>2 else ''),'  vt:'+','.join('%X+%X'%tuple(x) for x in sl[:2])+('+%d'%(len(sl)-2) if len(sl)>2 else '') if sl else ''))
    if mode=='-a' or (mode!='-c' and (d['n']<26 or not d.get('c'))): print('\n'.join(asm(d)))
    else:
        print(ccode(d)); E=sorted({c[1] for c in d['calls']}|set(d['tails'])); E=[e for e in E if e not in shown and e not in(0xBF6713,)]
        shown.update(E); o=[]
        for e in E:
            try: q=ctx.get(e); o.append('%s@%X r%s%s%s'%(ctx.nm(e),e,q['pops'],'' if q.get('inp') in('ecx','','-',None) else ' in:'+q['inp'],'' if q.get('res') in('-','?',None) else ' '+str(q['res'])))
            except Exception: o.append('%X?'%e)
        if o: print('  >> '+'; '.join(o))
if __name__=='__main__' and vs:
    for v in vs: show(v)
