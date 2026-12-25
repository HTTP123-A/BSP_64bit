# temporal_test.py - builds and runs tests/temporal_test.exe (taa 22/12): temporal_core.h + the temporal.hlsl bytecode on a WARP device.
#   python -B src/x64/renderer/tests/temporal_test.py      exit 0 = PASS. No GPU, no game; the shaders come out of fxc exactly as renderer/build.py makes them.
import os,sys,subprocess,glob
X=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); REPO=os.path.dirname(os.path.dirname(X))   # src/x64, repository root
envf=next(p for p in (X+'/proto/env64.txt',REPO+'/out/prebuilt/env64.txt') if os.path.exists(p))
env=dict(l.rstrip('\n').split('=',1) for l in open(envf,errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
tool=lambda n: next(p+'/'+n for p in P if os.path.exists(p+'/'+n))
O=X+'/obj/temporal_test'; G=O+'/gen/temporal'; os.makedirs(G,exist_ok=True)
fxc=sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]; th=X+'/renderer/src/host_dx11/temporal/temporal.hlsl'
def run(c):
    r=subprocess.run(c,env=env,capture_output=True)
    if r.returncode: sys.exit(' '.join(c)[:300]+'\n'+(r.stdout+r.stderr).decode('mbcs','replace')[-4000:])
for e,t,v in (('VS_Full','vs_5_0','g_tmpVsFull'),('PS_CameraMV','ps_5_0','g_tmpPsCameraMv'),('PS_Reactive','ps_5_0','g_tmpPsReactive'),('PS_TAA','ps_5_0','g_tmpPsTaa'),('PS_SeaMask','ps_5_0','g_tmpPsSeaMask'),('PS_RigidVel','ps_5_0','g_tmpPsRigidVel')):   # same commands as renderer/build.py
    run([fxc,'/nologo','/T',t,'/O3','/E',e,'/Vn',v,'/Fh',G+'/'+v+'.h',th])
run([sys.executable,'-B',X+'/renderer/src/host_dx11/temporal/fsr2_gen.py',fxc,X+'/renderer/src/fsr2/shaders',O+'/gen/fsr2'])   # FSR2 passes, as renderer/build.py
exe=O+'/temporal_test.exe'
run([tool('cl.exe'),'/nologo','/O2','/EHsc','/W3','/utf-8','/MT','/std:c++17','/I'+O+'/gen',X+'/renderer/tests/temporal_test.cpp','/Fo'+O+'/','/Fe'+exe,'d3d11.lib'])
r=subprocess.run([exe]); sys.exit(r.returncode)
