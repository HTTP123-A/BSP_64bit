# one test of clean\tests with the runtime, the whole translation and every module object: linkall.py NAME   (image like boot.exe)
import sys,os,glob,subprocess
sys.path.insert(0,os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); import port
C=port.C; H=os.path.dirname(C); n=sys.argv[1]; T=C+'/obj/t'; os.makedirs(T,exist_ok=True); tool=lambda t:next(p+'\\'+t for p in port.P if os.path.exists(p+'\\'+t))
def cc(f,o):
    r=subprocess.run([port.CL,'/nologo','/c','/O2','/GS-','/EHs','/std:c++20','/I'+C,'/I'+H+'\\runtime','/w','/Fo'+o,f],env=port.env,capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs','replace')[-3000:]); sys.exit(1)
    return o
O=[cc(C+'\\'+f+'.cpp',T+'/w_'+f+'.obj') for f in('entry','replace','ultra_x64')]+[cc(C+'\\tests\\'+n+'.cpp',T+'/'+n+'.obj')]
O+=[f for f in glob.glob(H+'\\obj\\rt\\*.obj') if os.path.basename(f)[:-4] in 'rt mem space paths x87 hostfn hooks eh seh threads tls lowstack imp_kernel32 imp_kernel32_file imp_system'.split()]+glob.glob(H+'\\game_core\\obj\\*.obj')
O+=[C+'\\obj\\%s.obj'%m for m in port.MOD]+sorted({C+'\\obj\\x_'+os.path.basename(x)[:-4]+'.obj' for m in port.MOD.values() for x in m.get('extra',[])})
e=C+'\\obj\\t\\'+n+'.exe'; open(T+'/'+n+'.rsp','w').write('\n'.join('"%s"'%x for x in ['/OUT:'+e,'/BASE:0x3F0000','/FIXED','/DYNAMICBASE:NO','/INCREMENTAL:NO','/OPT:NOREF,NOICF','/STACK:16777216','/DEBUG','/PDB:'+T+'/'+n+'.pdb']+O+'user32.lib advapi32.lib ole32.lib winmm.lib shell32.lib dbghelp.lib gdi32.lib ws2_32.lib powrprof.lib shlwapi.lib'.split()))
r=subprocess.run([tool('link.exe'),'/nologo','@'+T+'/'+n+'.rsp'],env=port.env,capture_output=True); t=(r.stdout+r.stderr).decode('mbcs','replace'); print(t[-4000:] if r.returncode else 'linked '+e); sys.exit(r.returncode)
