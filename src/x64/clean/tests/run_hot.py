# links hottest with the runtime, the translation (game_core.lib) and the hot_*.cpp objects, then runs it: run_hot.py ROUNDS SEED
import sys,os,glob,subprocess
sys.path.insert(0,os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); import port
C=port.C; H=os.path.dirname(C); n='hottest'; os.makedirs(C+'/obj/t',exist_ok=True); tool=lambda t:next(p+'\\'+t for p in port.P if os.path.exists(p+'\\'+t))
def cc(f,o): 
    r=subprocess.run([port.CL,'/nologo','/c','/O2','/GS-','/EHsc','/std:c++20','/I'+C,'/I'+H+'\\runtime','/w','/Fo'+o,f],env=port.env,capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs','replace')[-3000:]); sys.exit(1)
    return o
O=[cc(C+'\\'+f+'.cpp',C+'\\obj\\t\\w_'+f+'.obj') for f in('entry','replace','ultra_x64')]+[cc(C+'\\tests\\'+n+'.cpp',C+'\\obj\\t\\'+n+'.obj')]
O+=[f for f in glob.glob(H+'\\obj\\rt\\*.obj') if os.path.basename(f)[:-4] in 'rt mem space paths x87 hostfn hooks eh seh threads tls lowstack'.split()]+[H+'\\game_core\\game_core.lib']
O+=[C+'\\obj\\%s.obj'%m for m in[os.path.basename(f)[:-4] for f in glob.glob(C+'/own/hot_*.cpp')]+'hot_sea hot_ship_ai hot_scene hot_particle'.split()+'x_ocean_avx2 x_ocean_sse2 x_ocean_scalar x_settings x_sub_core'.split()]
e=C+'\\obj\\t\\'+n+'.exe'; open(C+'/obj/t/l.rsp','w').write('\n'.join('"%s"'%x for x in ['/OUT:'+e,'/BASE:0x3F0000','/FIXED','/DYNAMICBASE:NO','/INCREMENTAL:NO','/OPT:NOREF,NOICF','/STACK:16777216','/DEBUG']+O+'user32.lib advapi32.lib ole32.lib winmm.lib shell32.lib dbghelp.lib gdi32.lib ws2_32.lib powrprof.lib shlwapi.lib'.split()))
r=subprocess.run([tool('link.exe'),'/nologo','@'+C+'/obj/t/l.rsp'],env=port.env,capture_output=True); t=(r.stdout+r.stderr).decode('mbcs','replace')
if r.returncode: print(t[-4000:]); sys.exit(1)
D=C+'/obj/t/hot'; os.makedirs(D+'/clean',exist_ok=True); open(D+'/clean/replace.ini','w').write('all=0\n'); os.chdir(D)   # the translation side runs pure, whatever the game's switches say
sys.exit(subprocess.run([e,os.environ.get('EXE','C:/BSP/BSP_Source/out/ref/bsp_hybrid.exe')]+(sys.argv[1:] or ['200','1'])).returncode)
