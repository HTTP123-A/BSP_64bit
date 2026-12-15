# gen_patches.py [--check]: PATCHES.tsv = every change of behaviour of the 32-bit game against the original exe, with the place where the 64-bit program gets it from.
#   file   = bytes of bsp_hybrid.exe (file_groups.tsv gives the names)            -> translated
#   image  = what bsp_ultra.dll / the xlive stub write into the running game      -> image/sites.tsv + image/stubs.cpp, put into obj/bsp_guest.exe by image.py BEFORE translation
#   clean:module / shim / none / open = changes.tsv (by hand)
# It also writes patches/image_sites.inc and image_id.h for check.cpp (the start check in boot.exe).
# Nothing can be forgotten silently; this program stops when: a changed byte of the exe has no name | dll/main.cpp calls an installer that installers.tsv does not know |
# an installer marked off is switched on in the shipped ini | a row of clean/changes/*.tsv (list of the clean lane) has no answer here | obj/bsp_guest.exe is out of date.
import re,glob,os,sys,json,struct,subprocess
H=os.path.dirname(os.path.abspath(__file__)); S='C:/BSP/BSP_Source/'; S32=__import__('os').environ.get('BSP_SRC32','C:/BSP/Battlestation Pacifics/MOD/agents/sub/src32').replace('\\','/').rstrip('/')+'/'; err=[]; rows=[]
rd=lambda p:[l.rstrip('\n').split('\t') for l in open(p,encoding='utf-8') if l.strip() and not l.startswith('#')]
# 1. the exe file
a=open(S+'out/ref/bsp.exe','rb').read(); b=open(S+'out/ref/bsp_hybrid.exe','rb').read(); sites=[]
for l in open(os.path.dirname(H)+'/../../../migrate/patch_sites.tsv').read().splitlines()[1:]: p=l.split('\t'); sites.append((int(p[0],16),int(p[1],16),p[3][9:]))
cov=set()
for x,y,_ in sites: cov|=set(range(x,y+1))
miss=[q+0x400000 for q in range(0x1000,0xBA7000) if a[q]!=b[q] and q+0x400000 not in cov]           # .text .. .rsrc lie at file offset = address - 400000h
if miss: err.append('bytes of bsp_hybrid.exe changed without a row in MOD/migrate/patch_sites.tsv: '+' '.join('%08X'%x for x in miss[:10]))
name={}
for g,v,w in rd(H+'/file_groups.tsv'):
    for x in v.split(): name[int(x,16)]=(g,w)
for x,y,o in sites:
    if x not in name: err.append('exe file: %08X (%s) has no name in file_groups.tsv'%(x,o)); continue
    rows.append(('file','exe file','%08X'%x,name[x][0],'bsp_hybrid.exe',name[x][1]+' ['+(o or 'code of the patches')+']'))
# 2. the image
if subprocess.run([sys.executable,H+'/image.py','--check'],capture_output=True).returncode: err.append('obj/bsp_guest.exe is missing or older than its sources: run patches/image.py')
J=json.load(open(H+'/../obj/bsp_guest.json'))
for p in J['places']: rows.append(('image' if p['on'] else 'none','code bytes',p['va'],p['group'],'patches/image',p['what']+('' if p['on'] else ' (off in the shipped settings)')))
# 3. by hand
ch=rd(H+'/changes.tsv'); ids={c[0] for c in ch}
for i,va,st,lv,what,note in ch: rows.append((st+('!' if st=='open' and lv=='must' else ''),'change',va,i,'patches/changes.tsv',what+'. '+note))
# 4. nothing forgotten: the DLL's installers
t=re.sub(r'//[^\n]*','',open(S32+'src/dll/main.cpp',encoding='utf-8',errors='replace').read()); t=t[t.index('InstallCrashLog();')-60:]
used=dict.fromkeys(re.sub('^ultra::','',m[1]) for m in re.finditer(r'((?:\w+::)+(?:Install\w*|Attach\w*|Load))\(\)',t)); inst={r[0]:r[1:] for r in rd(H+'/installers.tsv')}
for n in used:
    if n not in inst: err.append('dll/main.cpp calls %s: not in installers.tsv'%n)
for n,(c,note) in inst.items():
    if c=='change':
        k,v=note.split(':',1)
        if k=='image' and not all(any(p['group']==g for p in J['places']) for g in re.split('[, ]',v.split(' (')[0])): err.append('%s: no such group in image/sites.tsv: %s'%(n,v))
        if k=='row' and v not in ids: err.append('%s: no row %s in changes.tsv'%(n,v))
INI={};sec=''
for l in open(S32+'config/game/bsp_ultra.ini',encoding='utf-8',errors='replace'):
    l=l.split(';')[0].strip()
    if l.startswith('['): sec=l[1:l.index(']')]
    elif '=' in l: k,x=l.split('=',1); INI[sec,k.strip()]=x.strip()
for n,keys in {'shiplaw::Install':[('world_motion','ships')],'dyngjk::Install':[('dyn_physics','gjk')],'aiclean::Install':[('ai_clean',k) for k in('avoid','pilot','formation','clocks','target')],'geom2inst::Install':[('math_geom','geom2')],'guicpp::Install':[('gui_cpp','enabled')],
 'effectcpp::Install':[('effect_cpp','enabled')],'animcpp::Install':[('anim_cpp','enabled')],'luacpp::Install':[('lua_cpp','enabled')],'viewcull::Install':[('view_cull','enabled')],'wingsweep::Install':[('wingsweep','enabled')],'speed::Install':[('speed','enabled')],'shipstuck::Install':[('shipstuck','enabled')],
 'subpd::Install':[('subpd','enabled')],'arrestor::Install':[('arrestor','enable'),('arrestor','enabled')],'b3::Install':[('b3','enabled')],'vfs64::Install':[('vfs64','enabled')],'camera64::Install':[('camera64','mode')]}.items():
    for k in keys:
        if INI.get(k,'0') not in('0',''): err.append('%s is marked off in installers.tsv but [%s] %s=%s'%(n,k[0],k[1],INI[k]))
# 5. nothing forgotten: the list of the clean lane
by={int(r[2],16) for r in rows}; who={r[3].lower() for r in rows}|{'engine_fx','scale'}
ALT={'lua_sandbox':'sandbox','exitfix':'exitfix','listener_fix':'listener','docs_path':'docs','lua_unwind':'unwind','fade_watch':'fade','effect_guard':'flame','mouseclip':'mouse','msl':'ultra','d3dx_handles':'d3dxhandles','x87':'x87main','drawlist':'drawlist','guns':'recoil','entry':None,'wpn':'wpncycle6','jetland':'jetland'}
for f in sorted(glob.glob(H+'/../clean/changes/*.tsv')):
    for r in rd(f):
        if len(r)<4 or r[2]=='speed': continue
        k=ALT.get(r[1],r[1]); 
        if k is None or int(r[0],16) in by or k in who: continue
        err.append('clean/changes/%s: %s %s has no answer here: %s'%(os.path.basename(f),r[0],r[1],r[3][:90]))
rows.sort(key=lambda r:({'open!':0,'open':1,'clean':2,'image':3,'shim':4,'file':5,'none':6}[r[0].split(':')[0]],r[3],r[2]))
out='state\tkind\tva\twho\tsource\tnote\n'+''.join('\t'.join(r)+'\n' for r in rows)
inc='// written by gen_patches.py: what the loaded exe must hold at the places patches/image.py changed\n// image %s\n'%J['output_md5']+''.join('{0x%s, %d, {%s}},\n'%(p['va'],len(p['new'])//2,', '.join('0x'+p['new'][i:i+2] for i in range(0,len(p['new']),2))) for p in J['places'] if p['on'])
idh='// written by gen_patches.py\n#pragma once\n#define IMAGE_MD5 "%s"\n#define IMAGE_COMMAND_LINE 0x%su   // 1024 bytes: text the game takes as its command line\n'%(J['output_md5'],J['command_line'])
ent='# written by gen_patches.py: new functions of the image that the exe reaches only through a pointer (script functions). For the lifter, format of eh/entries.tsv\n'+''.join('%08X\t%s\n'%(struct.unpack('<I',bytes.fromhex(p['new']))[0],p['what']) for p in J['places'] if p['on'] and len(p['new'])==8 and '%08X'%struct.unpack('<I',bytes.fromhex(p['new']))[0] in J['functions'].values())
P=H+'/../PATCHES.tsv'
if '--check' in sys.argv:
    for p,x in((P,out),(H+'/image_sites.inc',inc),(H+'/image_id.h',idh),(H+'/entries.tsv',ent)):
        if not os.path.exists(p) or open(p,encoding='utf-8').read()!=x: err.append(os.path.basename(p)+' is out of date: run patches/gen_patches.py')
else: open(P,'w',encoding='utf-8',newline='\n').write(out); open(H+'/image_sites.inc','w',encoding='utf-8',newline='\n').write(inc); open(H+'/image_id.h','w',encoding='utf-8',newline='\n').write(idh); open(H+'/entries.tsv','w',encoding='utf-8',newline='\n').write(ent)
import collections
print('patches:',dict(collections.Counter(r[0] for r in rows)),'installers',len(used)); [print('PROBLEM',e) for e in err]; sys.exit(bool(err))
