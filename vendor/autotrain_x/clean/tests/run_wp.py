# links shiptest / another test with the runtime, the whole translation and the weapon/ship modules: run_wp.py NAME
import sys,os,glob,subprocess
sys.path.insert(0,os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); import port
C=port.C; H=os.path.dirname(C); n=sys.argv[1]; os.makedirs(C+'/obj/t',exist_ok=True); tool=lambda t:next(p+'\\'+t for p in port.P if os.path.exists(p+'\\'+t))
def cc(f,o): 
    r=subprocess.run([port.CL,'/nologo','/c','/O2','/GS-','/EHsc','/std:c++20','/I'+C,'/I'+H+'\\runtime','/w','/Fo'+o,f],env=port.env,capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs','replace')[-3000:]); sys.exit(1)
    return o
O=[cc(C+'\\'+f+'.cpp',C+'\\obj\\t\\w_'+f+'.obj') for f in('entry','replace','ultra_x64')]+[cc(C+'\\tests\\'+n+'.cpp',C+'\\obj\\t\\'+n+'.obj')]
O+=[f for f in glob.glob(H+'\\obj\\rt\\*.obj') if os.path.basename(f)[:-4] in 'rt mem space paths x87 hostfn hooks eh seh threads tls lowstack'.split()]+glob.glob(H+'\\game_core\\obj\\*.obj')
O+=[C+'\\obj\\%s.obj'%m for m in'weapon guns math_geom physics_port physics collide ballistic x_weapon_install x_lift_lab x_guns x_fast_guns x_mg_install x_weapon64 x_settings x_ship_hydro x_ship_heel x_ship_motion x_guns_fast_game32 x_guns_fast_kernels vehicle_device x_vdr_exec x_triplet'.split()]+[f for f in sys.argv[2:]]
e=C+'\\obj\\t\\'+n+'.exe'; open(C+'/obj/t/l.rsp','w').write('\n'.join('"%s"'%x for x in ['/OUT:'+e,'/BASE:0x3F0000','/FIXED','/DYNAMICBASE:NO','/INCREMENTAL:NO','/OPT:NOREF,NOICF','/STACK:16777216','/DEBUG']+O+'user32.lib advapi32.lib ole32.lib winmm.lib shell32.lib dbghelp.lib gdi32.lib ws2_32.lib powrprof.lib shlwapi.lib'.split()))
r=subprocess.run([tool('link.exe'),'/nologo','@'+C+'/obj/t/l.rsp'],env=port.env,capture_output=True); t=(r.stdout+r.stderr).decode('mbcs','replace'); print(t[-4000:] if r.returncode else 'linked '+e); sys.exit(r.returncode)
