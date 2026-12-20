"""Stage A85 (render64_e2): staged_a83 + new binaries, [frame_packet] section taken from the source ini; writes plans a84g.json (LG) and a84l.json (laptop)."""
import sys,json,hashlib,time,shutil,re,os
M=r'C:\BSP\Battlestation Pacifics\MOD'; sys.path.insert(0,M+r'\hybrid\tools'); import make_test_copy as MT
P=M+'\\pipeline\\'; D=P+'staged_a86\\'; B=r'C:\BSP\BSP_Source\out\bin'; T=time.strftime('%d/%m %H:%M')
shutil.copytree(P+'staged_a83',D,dirs_exist_ok=True,ignore=shutil.ignore_patterns('a8*_*.ini'))
for f in ('bsp_ultra.dll','bsp_ultra.pdb'): shutil.copy2(B+'\\x86\\'+f,D+f)
for f in ('BSP.exe','bsp_logic64.exe','bsp_r4host.exe'): shutil.copy2(B+'\\x64\\'+f,D+f)
md=lambda f:hashlib.md5(open(D+f,'rb').read()).hexdigest().upper()
R=lambda f:open(f,encoding='utf-8',errors='surrogateescape',newline='').read()
rx=r'(?ms)^\[frame_packet\].*?(?=^\[|\Z)'; new=re.search(rx,R(r'C:\BSP\BSP_Source\config\game\bsp_ultra.ini')).group(0).replace('\r\n','\n').replace('\n','\r\n'); s=R(D+'bsp_ultra.ini'); assert len(re.findall(rx,s))==1
open(D+'bsp_ultra.ini','w',encoding='utf-8',errors='surrogateescape',newline='').write(re.sub(rx,lambda m:new,s))
V={'a86_chk.ini':dict(shadow='2',walk='2'),'a86_ab.ini':dict(shadow='1',walk='1',drsh='1',scne='1',refl='1',ab_frames='300'),'a86_pass.ini':dict(shadow='2',walk='2',drsh='2',scne='2',refl='2'),'a86_new.ini':dict(shadow='1',walk='1'),'a86_all.ini':dict(shadow='1',walk='1',drsh='1',scne='1',refl='1')}
for f,kv in V.items():
    shutil.copy2(D+'bsp_ultra.ini',D+f)
    for k,v in kv.items(): MT.ini_set(D+f,'frame_packet',k,v)
a=md('bsp_ultra.dll'); open(P+'MAIN_DLL_OK.txt','ab').write(''.join(f"{a} + {md(f)}  DIEU PHOI {T}: A86 (bo so mat cat tat) {f}; bsp_r4host {md('bsp_r4host.exe')}. DAT cho THU moi may.\r\n" for f in [*V,'bsp_ultra.ini']).encode())
ex={k:md(k)[:8] for k in ('BSP.exe','bsp_entry.ini','dinput8.dll','au_inproc.dll','au_inproc64.dll','bsp_au64.exe','bsp_logic64.exe','bsp_r4host.exe')}
def plan(name,src,steps):
    e=json.load(open(src)); q0=e['steps'][0]; e.update(name=name,dir='staged_a86',dll=a[:8],ok=[a[:8],md(steps[0][1])[:8]],steps=[])
    for tag,ini,mis in steps: q=dict(q0); q.update(tag=tag,ini=ini,inimd5=md(ini)[:8],missions=mis,prio=770,go_on=True,extra=ex); e['steps'].append(q)
    json.dump(e,open(name.lower()+'.json','w'),indent=1)
plan('A86G','a83g.json',[('PASS','a86_pass.ini','IJN31+IJN01'),('AB','a86_ab.ini','IJN31+IJN01')]); plan('A86L','a83l.json',[('NEW','a86_all.ini','IJN01+IJN31+USN04')])
print(a[:8],{f:md(f)[:8] for f in [*V,'bsp_ultra.ini']},ex)
