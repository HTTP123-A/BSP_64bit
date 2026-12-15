# renderer/build.py: the Direct3D 11 renderer of BSP_Source (read only there) as bsp_r4lib.lib and as bsp_r4.dll (the same library behind six C functions, loaded by d3d9/ring.cpp when renderer=2),
# and replay/replay.exe. One compiler at a time, idle priority. Why a DLL: the renderer and the hand-written modules of clean/ share sources (ocean) and global names, and boot.exe loads no Direct3D until a picture is wanted.
import os,sys,subprocess,glob
_h=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); _m=os.path.join(os.path.dirname(_h),'guest64'); sys.path.insert(0,os.path.join(_m if os.path.isdir(_m) else _h,'boot')); import run_lock   # a worktree uses the locks of the main tree
H=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(H); S=os.environ.get('BSP_SRC32','C:/BSP/Battlestation Pacifics/MOD/agents/sub/src32')+'/src'; R='renderer/src'; O='obj/renderer'; os.makedirs(O+'/gen/ocean_v5',exist_ok=True)
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
def tool(n): return next(p+'/'+n for p in P if os.path.exists(p+'/'+n))
mt=lambda p:os.path.getmtime(p) if os.path.exists(p) else 0
def run(c):
    with run_lock.cl(): r=subprocess.run(c,env=env,capture_output=True,creationflags=0x40)
    t=(r.stdout+r.stderr).decode('mbcs','replace')
    if r.returncode: sys.exit(' '.join(c)[:300]+'\n'+t[-4000:])
    return t
fxc=sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]; hl=R+'/host_dx11/ocean_v5/ocean_v5_game.hlsl'
for e,t,v,o,d in (('PS_OceanV5','ps_5_0','g_psOceanV5','v5_ocean_ps.h',[]),('CS_SurfaceV5','cs_5_0','g_csSurfaceV5','v5_ocean_cs.h',[]),('PS_OceanV5','ps_5_0','g_psOceanV5Wake','v5_ocean_wake_ps.h',['/D','V5_WAKE=1'])):   # the last: ship wake S1
    if mt(O+'/gen/ocean_v5/'+o)<mt(hl): run([fxc,'/nologo','/T',t,'/O3','/E',e,'/Vn',v]+d+['/Fh',O+'/gen/ocean_v5/'+o,hl])
def cc(src,flags,dep=()):
    o=O+'/'+os.path.basename(src)[:-4]+'.obj'
    if mt(o)<max([mt(src)]+[mt(d) for d in dep]): print('cl',src,flush=True); run([tool('cl.exe'),'/nologo','/c',src,'/Fo'+o]+flags)
    return o
F=['/Z7','/Brepro','/O2','/EHsc','/W3','/utf-8','/MT']; oc=S+'/modules/ocean'; hs=glob.glob(R+'/host_dx11/**/*.*',recursive=True)+glob.glob(S+'/shared/*.h')+glob.glob('d3d9/*.h')
ocean=[cc('%s/src/ocean_%s.cpp'%(oc,n),F+['/std:c++17','/fp:precise','/D_CRT_SECURE_NO_WARNINGS','/I'+oc+'/include']+(['/arch:AVX2'] if n=='avx2' else [])) for n in('scalar','sse2','avx2','foam','host')]
host=cc('renderer/r4core.cpp',F+['/std:c++17','/DBSP_R4_LIB','/I'+R,'/I'+S,'/I'+oc+'/include','/I'+O+'/gen'],hs)
run([tool('lib.exe'),'/nologo','/OUT:renderer/bsp_r4lib.lib',host]+ocean)
dll=cc('renderer/r4dll.cpp',F+['/std:c++20','/I'+R,'/I'+S],hs)
run([tool('link.exe'),'/nologo','/DLL','/DEBUG','/OPT:REF','/OPT:ICF','/PDB:'+O+'/bsp_r4.pdb','/PDBALTPATH:bsp_r4.pdb','/OUT:renderer/bsp_r4.dll','/IMPLIB:'+O+'/bsp_r4.lib',dll,'renderer/bsp_r4lib.lib'])
rp=[cc(f,F+['/std:c++20'],hs) for f in('renderer/replay/replay.cpp','d3d9/ring.cpp')]
run([tool('link.exe'),'/nologo','/OUT:renderer/replay/replay.exe',*rp]); print('renderer/bsp_r4lib.lib, bsp_r4.dll, replay/replay.exe')
