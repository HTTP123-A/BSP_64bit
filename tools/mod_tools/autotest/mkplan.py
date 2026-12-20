# mkplan.py: one staged dir + ini + approval line + quick plan. Used by the coordinator: import mkplan; mkplan.make(...)
import shutil,hashlib,json,time,re,os
P=r'C:\BSP\Battlestation Pacifics\MOD\pipeline'+'\\'; OUT=r'C:\BSP\BSP_Source\out'
md=lambda f:hashlib.md5(open(f,'rb').read()).hexdigest().upper()
rd=lambda f:open(f,encoding='utf-8',errors='surrogateescape',newline='').read()
def wr(f,t): open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
def sett(t,sec,k,v):
    nl='\r\n' if '\r\n' in t else '\n'; L=re.split(r'\r?\n',t)
    if '['+sec+']' not in L: L+=['['+sec+']','']
    i=L.index('['+sec+']'); j=next((x for x in range(i+1,len(L)) if L[x].startswith('[')),len(L)); h=[x for x in range(i+1,j) if re.match(re.escape(k)+r'\s*=',L[x])]
    if h: L[h[0]]=f'{k}={v}'
    else: L.insert(i+1,f'{k}={v}')
    return nl.join(L)
def stage(dn,frm,want):
    "copy staged dir frm -> dn, then the files of want {name: md5-8} found under BSP_Source/out (not game)"
    D=P+dn+'\\'; os.makedirs(D,exist_ok=True)
    for f in os.listdir(P+frm):
        if os.path.isfile(P+frm+'\\'+f) and not re.match(r'a\d+_.*\.ini$',f): shutil.copy2(P+frm+'\\'+f,D+f)
    got=set()
    for d,_,fs in os.walk(OUT):
        if '\\game' in d: continue
        for f in fs:
            if f in want and f not in got and md(d+'\\'+f)[:8]==want[f]: shutil.copy2(d+'\\'+f,D+f); got.add(f)
            if f=='bsp_ultra.pdb' and d.endswith('x86') and f not in got: shutil.copy2(d+'\\'+f,D+f); got.add(f)
    assert got>=set(want),set(want)-got
def make(name,dn,base_ini,ini,ch,entry,template,tag,missions,sec,more=()):
    D=P+dn+'\\'; t=rd(P+base_ini)
    for a in ch: t=sett(t,*a)
    wr(D+ini,t); wr(D+'bsp_ultra.ini',t); e=rd(D+'bsp_entry.ini')
    for k,v in entry.items(): e=sett(e,'entry',k,v)
    wr(D+'bsp_entry.ini',e); d,i=md(D+'bsp_ultra.dll'),md(D+ini)
    open(P+'MAIN_DLL_OK.txt','ab').write(f"{d} + {i}  DIEU PHOI {time.strftime('%d/%m %H:%M')}: {name} {ini}. DAT cho THU moi may.\r\n".encode())
    g=json.load(open(template)); s=g['steps'][0]; s.update(tag=tag,missions=missions,ini=ini,inimd5=i[:8]); s['extra']={k:md(D+k)[:8] for k in list(s['extra'])+list(more)}
    g.update(dir=dn,dll=d[:8],ok=[d[:8],i[:8]],name=name.upper(),steps=[s],quick=sec); json.dump(g,open(name+'.json','w'),indent=1)
    wr(f'lanes/r_{name}.ps1',rd('lanes/r_a95q.ps1').replace('a95q',name)); print(name,d[:8],i[:8])
