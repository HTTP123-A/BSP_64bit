# renderer/build.py: the Direct3D 11 renderer of BSP_Source (read only there) as bsp_r4lib.lib and as bsp_r4.dll (the same library behind six C functions, loaded by d3d9/ring.cpp when renderer=2),
# and replay/replay.exe. One compiler at a time, idle priority. Why a DLL: the renderer and the hand-written modules of clean/ share sources (ocean) and global names, and boot.exe loads no Direct3D until a picture is wanted.
import os,sys,subprocess,glob,re
_h=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); _m=os.path.join(os.path.dirname(_h),'guest64'); sys.path.insert(0,os.path.join(_m if os.path.isdir(_m) else _h,'boot')); import run_lock   # a worktree uses the locks of the main tree
H=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(H); S=os.environ.get('BSP_SRC32',os.path.join(os.path.dirname(H),'..','vendor','src32').replace(chr(92),'/'))+'/src'; R='renderer/src'; O='obj/renderer'; os.makedirs(O+'/gen/ocean_v5',exist_ok=True)
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
def tool(n): return next(p+'/'+n for p in P if os.path.exists(p+'/'+n))
mt=lambda p:os.path.getmtime(p) if os.path.exists(p) else 0
def run(c):
    with run_lock.cl(): r=subprocess.run(c,env=env,capture_output=True,creationflags=0x40)
    t=(r.stdout+r.stderr).decode('mbcs','replace')
    if r.returncode: sys.exit(' '.join(c)[:300]+'\n'+t[-4000:])
    return t
_fb=subprocess.run([sys.executable,'renderer/linux/fmt_bounds_check.py'],capture_output=True,text=True)   # 21.12: fixed-buffer sprintf_s/strcpy_s with unbounded text = fail-fast 0xC0000409
if _fb.returncode: sys.exit('renderer: '+_fb.stdout[-2000:])
fxc=sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]; hl=R+'/host_dx11/ocean_v5/ocean_v5_game.hlsl'; wi=R+'/host_dx11/ocean_v5/wake_s2.hlsli'; wb=R+'/host_dx11/ocean_v5/wake_buf.hlsli'; rf=R+'/host_dx11/ocean_v5/rain_fx.hlsli'   # V4 rain / lightning on the sea
for e,t,v,o,d in (('PS_OceanV5','ps_5_0','g_psOceanV5','v5_ocean_ps.h',[]),('CS_SurfaceV5','cs_5_0','g_csSurfaceV5','v5_ocean_cs.h',[]),('CS_HashLattice','cs_5_0','g_csHashLattice','v5_hash_cs.h',[]),('PS_OceanV5','ps_5_0','g_psOceanV5Wake','v5_ocean_wake_ps.h',['/D','V5_WAKE=1']),('PS_OceanV5','ps_5_0','g_psOceanV5NoAT','v5_ocean_noat_ps.h',['/D','V5_ATEST=0']),('PS_OceanV5','ps_5_0','g_psOceanV5WakeNoAT','v5_ocean_wake_noat_ps.h',['/D','V5_WAKE=1','/D','V5_ATEST=0']))+tuple(('PS_OceanV5','ps_5_0','g_psOceanV5L%d%s'%(l,n),'v5_ocean_l%d%s_ps.h'%(l,f),['/D','V5_LOOK=%d'%l]+x) for l in (1,2) for n,f,x in (('','',[]),('Wake','_wake',['/D','V5_WAKE=1']),('NoAT','_noat',['/D','V5_ATEST=0']),('WakeNoAT','_wake_noat',['/D','V5_WAKE=1','/D','V5_ATEST=0']))):   # lookrender 23/12: ocean_v5_look 1 / 2 (bsp_r4host_look_sea.inl)   # ship wake S1; oceanopt 19/12: + both without the alpha-test discard (early Z); wakebuf 19/12: the sea PS reading the world-space wake buffer (no ship loop)
    if mt(O+'/gen/ocean_v5/'+o)<max(mt(hl),mt(wi),mt(wb),mt(rf)): run([fxc,'/nologo','/T',t,'/O3','/E',e,'/Vn',v]+d+['/Fh',O+'/gen/ocean_v5/'+o,hl])
wc=R+'/host_dx11/ocean_v5/wake_foam_cs.hlsl'   # ship wake S3: foam history CS; wake_s2.hlsli also goes into the host as text (the sea VS patch)
if mt(O+'/gen/ocean_v5/v5_wake_cs.h')<max(mt(wc),mt(wi)): run([fxc,'/nologo','/T','cs_5_0','/O3','/E','CS_WakeFoam','/Vn','g_csWakeFoam','/Fh',O+'/gen/ocean_v5/v5_wake_cs.h',wc])
wbc=R+'/host_dx11/ocean_v5/wake_buf_cs.hlsl'   # wakebuf 19/12: CS_WakeBuf (fills the world-space wake buffer per frame) + CS_WakeBufCheck (startup self-test, BSPCHECK wakebuf)
for e,v,o in (('CS_WakeBuf','g_csWakeBuf','v5_wakebuf_cs.h'),('CS_WakeBufCheck','g_csWakeBufCheck','v5_wakebuf_check_cs.h')):
    if mt(O+'/gen/ocean_v5/'+o)<max(mt(wbc),mt(wi),mt(wb)): run([fxc,'/nologo','/T','cs_5_0','/O3','/E',e,'/Vn',v,'/Fh',O+'/gen/ocean_v5/'+o,wbc])
bh=R+'/host_dx11/island/birds.hlsl'; os.makedirs(O+'/gen/island',exist_ok=True)   # island life J8: the birds' VS / PS (bsp_r4host_birds.inl)
for e,t,v,o in (('VS_Birds','vs_5_0','g_vsBirds','birds_vs.h'),('PS_Birds','ps_5_0','g_psBirds','birds_ps.h')):
    if mt(O+'/gen/island/'+o)<mt(bh): run([fxc,'/nologo','/T',t,'/O3','/E',e,'/Vn',v,'/Fh',O+'/gen/island/'+o,bh])
nh=R+'/host_dx11/night_light.hlsl'   # night lights 22/12: PS_NightLight -> night_light_ps.h next to it (kept in the tree: Linux builds have no fxc)
if mt(R+'/host_dx11/night_light_ps.h')<mt(nh): run([fxc,'/nologo','/T','ps_5_0','/O3','/E','PS_NightLight','/Vn','g_psNightLight','/Fh',R+'/host_dx11/night_light_ps.h',nh])
fm=R+'/host_dx11/far_marks.hlsl'   # max_altitude2 25/12: discs of far planes and flak bursts -> far_marks_vs.h / _ps.h next to it (kept in the tree: Linux builds have no fxc)
for e,t,v,o in (('VS_FarMarks','vs_5_0','g_vsFarMarks','far_marks_vs.h'),('PS_FarMarks','ps_5_0','g_psFarMarks','far_marks_ps.h')):
    if mt(R+'/host_dx11/'+o)<mt(fm): run([fxc,'/nologo','/T',t,'/O3','/E',e,'/Vn',v,'/Fh',R+'/host_dx11/'+o,fm])
wt=R+'/host_dx11/ocean_v5/wake_trail_cs.hlsl'   # ship wake v9b: trail map per ship (the path walk once per texel, not per pixel)
if mt(O+'/gen/ocean_v5/v5_wake_trail_cs.h')<max(mt(wt),mt(wi)): run([fxc,'/nologo','/T','cs_5_0','/O3','/E','CS_WakeTrail','/Vn','g_csWakeTrail','/Fh',O+'/gen/ocean_v5/v5_wake_trail_cs.h',wt])
sp=R+'/host_dx11/ocean_v5/sea_presets.tsv'   # J3 22/12: the sea colour of each scene, built in as text (bsp_r4host.cpp v5::seaParse)
if mt(O+'/gen/ocean_v5/sea_presets_src.h')<mt(sp):
    with open(O+'/gen/ocean_v5/sea_presets_src.h','w',newline='\n') as f: f.write('// generated by renderer/build.py from ocean_v5/sea_presets.tsv\nstatic const char g_seaPresetsSrc[] =\n'+''.join('    "'+l.rstrip('\r\n').replace('\\','\\\\').replace('"','\\"').replace('\t','\\t')+'\\n"\n' for l in open(sp,encoding='utf-8') if not l.startswith('#'))+'    ;\n')
os.makedirs(O+'/gen/temporal',exist_ok=True); th=R+'/host_dx11/temporal/temporal.hlsl'   # taa 22/12: motion vectors, reactive mask, TAA (also run by tests/temporal_test.py on WARP)
for e,t,v,d in (('VS_Full','vs_5_0','g_tmpVsFull',[]),('PS_CameraMV','ps_5_0','g_tmpPsCameraMv',[]),('VS_ObjVel','vs_5_0','g_tmpVsObjF',[]),('VS_ObjVel','vs_5_0','g_tmpVsObjI',['/D','OBJ_INT=1']),('VS_ObjVel','vs_5_0','g_tmpVsObjU',['/D','OBJ_INT=2']),('PS_ObjVel','ps_5_0','g_tmpPsObjVel',[]),('PS_SeaMask','ps_5_0','g_tmpPsSeaMask',[]),('PS_RigidVel','ps_5_0','g_tmpPsRigidVel',[]),('PS_Reactive','ps_5_0','g_tmpPsReactive',[]),('PS_TAA','ps_5_0','g_tmpPsTaa',[])):
    o=O+'/gen/temporal/'+v+'.h'
    if mt(o)<mt(th): run([fxc,'/nologo','/T',t,'/O3','/E',e,'/Vn',v]+d+['/Fh',o,th])
fs=R+'/fsr2/shaders'; fg=R+'/host_dx11/temporal/fsr2_gen.py'   # taa 22/12: FSR2 2.2.1 passes (MIT, renderer/src/fsr2) for the D3D11 backend temporal/fsr2_dx11.inl
if mt(O+'/gen/fsr2/fsr2_passes.h')<max([mt(fg)]+[mt(x) for x in glob.glob(fs+'/*')]): run([sys.executable,'-B',fg,fxc,fs,O+'/gen/fsr2'])
hd=R+'/host_dx11/hull_decal_ps.hlsl'; os.makedirs(O+'/gen/hulldecal',exist_ok=True)   # hull damage decals: the decal pass PS (bsp_r4host_hulldecal.inl)
for e,v,o in (('PS_HullDecal','g_psHullDecal','hull_decal_ps.h'),('PS_HullDecalParts','g_psHullDecalParts','hull_decal_parts_ps.h')):   # Parts: draws with turrets, barrels, plates that moved against the ship
    if mt(O+'/gen/hulldecal/'+o)<mt(hd): run([fxc,'/nologo','/T','ps_5_0','/O3','/E',e,'/Vn',v,'/Fh',O+'/gen/hulldecal/'+o,hd])
os.makedirs(O+'/gen/rt',exist_ok=True); rsh='renderer/rt_vk/rt_shade.hlsl'; rch='renderer/rt_vk/rt_dxr_cs.hlsl'   # rt_dxr 23/12: the Windows RT backend's ray-query CS (dxc cs_6_5, signed DXIL) + its D3D11 helpers (fxc cs_5_0)
dxc=next(iter(sorted((p for p in glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/dxc.exe') if os.path.exists(os.path.dirname(p)+'/dxil.dll')),reverse=True)),None)   # dxil.dll next to dxc signs (validates) the container
if not dxc: sys.exit('renderer: no dxc.exe with dxil.dll in the Windows SDK (rt_shade.hlsl)')
if mt(O+'/gen/rt/rt_shadow_dxil.h')<mt(rsh): run([dxc,'-nologo','-T','cs_6_5','-E','main','-DMODE=1','-O3','-Vn','g_rtShadowDxil','-Fh',O+'/gen/rt/rt_shadow_dxil.h',rsh])
_t=open(O+'/gen/rt/rt_shadow_dxil.h').read(); _b=bytes(int(x,16) for x in re.findall(r'0x([0-9a-fA-F]{2})\b',_t[_t.find('g_rtShadowDxil[] ='):]))   # DXBC container, non-zero hash = signed, DXIL part
if len(_b)<4096 or _b[:4]!=b'DXBC' or not any(_b[4:20]) or b'DXIL' not in _b: os.remove(O+'/gen/rt/rt_shadow_dxil.h'); sys.exit('renderer: rt_shadow_dxil.h is not a signed DXIL container (%d bytes)'%len(_b))
for e,v in (('CS_Depth','g_rtCsDepth'),('CS_Alpha','g_rtCsAlpha')):
    if mt(O+'/gen/rt/'+v+'.h')<mt(rch): run([fxc,'/nologo','/T','cs_5_0','/O3','/E',e,'/Vn',v,'/Fh',O+'/gen/rt/'+v+'.h',rch])
if mt(O+'/gen/ocean_v5/wake_s2_src.h')<mt(wi):
    with open(O+'/gen/ocean_v5/wake_s2_src.h','w',newline='\n') as f: f.write('// generated by renderer/build.py from ocean_v5/wake_s2.hlsli\nstatic const char g_wakeS2Src[] =\n'+''.join('    "'+l.rstrip('\r\n').replace('\\','\\\\').replace('"','\\"')+'\\n"\n' for l in open(wi,encoding='utf-8'))+'    ;\n')
import hashlib
def _sha(p): return hashlib.sha1(open(p,'rb').read()).hexdigest() if os.path.exists(p) else 'missing'
def compile_kept(o,cmd,src,dep):   # buildfarm 17/12: kept by CONTENT (command + source + the same dep list the mtime test used), not by mtime
    key=hashlib.sha1('\n'.join([' '.join(cmd),_sha(src)]+sorted(d+'='+_sha(d) for d in dep)).encode()).hexdigest()
    if os.path.exists(o) and os.path.exists(o+'.key') and open(o+'.key').read()==key: return True
    print('cl',src,flush=True); run(cmd); open(o+'.key','w').write(key); return False
def cc(src,flags,dep=()):
    o=O+'/'+os.path.basename(src)[:-4]+'.obj'
    compile_kept(o,[tool('cl.exe'),'/nologo','/c',src,'/Fo'+o]+flags,src,dep)
    return o
F=['/Z7','/Brepro','/O2','/EHsc','/W3','/utf-8','/MT']; oc=S+'/modules/ocean'; hs=glob.glob(R+'/host_dx11/**/*.*',recursive=True)+glob.glob(R+'/fsr2/**/*.*',recursive=True)+glob.glob(S+'/shared/*.h')+glob.glob('d3d9/*.h')+['runtime/async_log.h','runtime/frame_scope.h','runtime/frame_owner.h','runtime/hitch_line.h']
SES=['/FI'+os.path.abspath('renderer/r4session.h')]; hs=hs+['renderer/r4session.h']+glob.glob(O+'/gen/**/*.h',recursive=True)   # + the fxc/text headers r4core includes (-I O/gen)   # G6.3: the renderer's globals in .r4d/.r4b, its initialisers run by r4session.cpp (reset without a second load)
ocean=[cc('%s/src/ocean_%s.cpp'%(oc,n),F+SES+['/std:c++17','/fp:precise','/D_CRT_SECURE_NO_WARNINGS','/I'+oc+'/include']+(['/arch:AVX2'] if n=='avx2' else []),['renderer/r4session.h']) for n in('scalar','sse2','avx2','foam','host')]
DL=os.environ.get('BSP_DLSS_SDK','').replace(chr(92),'/'); DL=DL if DL and os.path.exists(DL+'/include/nvsdk_ngx.h') and os.path.exists(DL+'/lib/Windows_x86_64/x64/nvsdk_ngx_s.lib') else ''   # taa 22/12: DLSS only with the NVIDIA SDK on this machine (outside git; main PC E:/BSP_cold/thirdparty/dlss)
DLF=['/DBSP_DLSS=1','/I'+DL+'/include','/DBSP_DLSS_LIB="%s/lib/Windows_x86_64/x64/nvsdk_ngx_s.lib"'%DL] if DL else []
host=cc('renderer/r4core.cpp',F+SES+['/std:c++17','/bigobj','/DBSP_R4_LIB','/I'+R,'/I'+S,'/I'+oc+'/include','/I'+O+'/gen']+DLF,hs)
ses=cc('renderer/r4session.cpp',F+['/std:c++20'])
rtv=cc('renderer/rt_vk/rt_dxr.cpp',F+SES+['/std:c++17','/I'+O+'/gen/rt'],hs+glob.glob('renderer/rt_vk/*.h')+glob.glob(O+'/gen/rt/*.h'))   # rt_vk on Windows (rt_dxr 23/12): the DXR 1.1 backend (own D3D12 device beside D3D11, d3d12.dll by LoadLibrary) for bsp_r4host_rt.inl; Linux builds rt_vk.cpp
run([tool('lib.exe'),'/nologo','/OUT:renderer/bsp_r4lib.lib',host,ses,rtv]+ocean)
dll=cc('renderer/r4dll.cpp',F+['/std:c++20','/I'+R,'/I'+S],hs)
run([tool('link.exe'),'/nologo','/DLL','/DEBUG','/OPT:REF','/OPT:ICF','/PDB:'+O+'/bsp_r4.pdb','/PDBALTPATH:bsp_r4.pdb','/OUT:renderer/bsp_r4.dll','/IMPLIB:'+O+'/bsp_r4.lib',dll,'renderer/bsp_r4lib.lib'])
# G6.3 static renderer for boot.exe: the same objects without the three ocean kernels (boot.exe has them once already: clean module hot_sea, extras
# modules/ocean/src/ocean_{scalar,sse2,avx2}.cpp; one copy, so they must be the same text) + the API without dllexport
for n in ('src/ocean_scalar.cpp','src/ocean_sse2.cpp','src/ocean_avx2.cpp','src/ocean_internal.h','src/ocean_simd_impl.h'):
    g='clean/gen_src/modules/ocean/'+n
    if os.path.exists(g) and open(g,'rb').read()!=open(oc+'/'+n,'rb').read(): sys.exit('renderer: %s differs from %s/%s: the static renderer would use the clean copy (one copy per name)'%(g,oc,n))
api=O+'/r4api_static.obj'
compile_kept(api,[tool('cl.exe'),'/nologo','/c','renderer/r4dll.cpp','/Fo'+api,'/DR4_STATIC']+F+['/std:c++20','/I'+R,'/I'+S],'renderer/r4dll.cpp',hs)
run([tool('lib.exe'),'/nologo','/OUT:renderer/bsp_r4static.lib',host,ses,rtv,api]+[o for o in ocean if os.path.basename(o) in ('ocean_foam.obj','ocean_host.obj')])
# tests/r4test.exe = bsp_r4static.lib as boot.exe links it (+ the three kernels boot.exe takes from clean). Its map must show both r4session markers in .r4i
# around .r4i$m: otherwise no initialiser of the renderer runs and its first call crashes (B10.18 first build)
tt=cc('renderer/tests/r4test.cpp',F+['/std:c++20'])
run([tool('link.exe'),'/nologo','/DEBUG','/MAP:'+O+'/r4test.map','/OUT:renderer/tests/r4test.exe',tt,'renderer/bsp_r4static.lib']+ocean[:3]+['delayimp.lib']+['/DELAYLOAD:'+x for x in ('d3d11.dll','D3DCOMPILER_47.dll','Cabinet.dll','pdh.dll')])
_m=open(O+'/r4test.map',errors='replace').read(); _s=lambda n: (re.search(r'^ (\w{4}):\w+\s+'+re.escape(n)+r'\s',_m,re.M) or [None,None])[1]; _r=re.search(r'^ (\w{4}):\w+ \w+H \.r4i\$m ',_m,re.M)
if not _r or _s('r4_init_first')!=_r[1] or _s('r4_init_last')!=_r[1]: sys.exit('renderer: r4session markers not in the section of .r4i$m (first %s, last %s, .r4i$m %s): no renderer initialiser would run'%(_s('r4_init_first'),_s('r4_init_last'),_r and _r[1]))
rp=[cc(f,F+['/std:c++20'],hs) for f in('renderer/replay/replay.cpp','d3d9/ring.cpp','runtime/home.cpp','clean/jobs.cpp')]   # home.cpp: x32::home() of ring.cpp (G6.2); jobs.cpp: the helpers of ring.cpp perfStart ([perf] threads, B20.5)
run([tool('link.exe'),'/nologo','/OUT:renderer/replay/replay.exe',*rp]); print('renderer/bsp_r4lib.lib, bsp_r4.dll, bsp_r4static.lib, replay/replay.exe')
