# build one test of clean\tests : build.py NAME [extra obj/cpp/asm ...]  (program image at 0x02000000 like boot.exe)
import sys,os,subprocess,glob
sys.path.insert(0,os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); import port
C=port.C; os.makedirs(C+'/obj/t',exist_ok=True); n=sys.argv[1]; O=[]
tool=lambda t:next(p+'\\'+t for p in port.P if os.path.exists(p+'\\'+t))
for f in [C+'\\tests\\'+n+'.cpp']+sys.argv[2:]:
    f=os.path.abspath(f)
    if f.endswith('.obj'): O.append(f); continue
    o=C+'\\obj\\t\\'+os.path.basename(f).rsplit('.',1)[0]+'.obj'
    c=[tool('ml64.exe'),'/nologo','/c','/Fo'+o,f] if f.endswith('.asm') else [port.CL,'/nologo','/c','/O2','/GS-','/EHsc','/std:c++20','/I'+C,'/I'+C+'\\..\\runtime','/w','/Fo'+o,f]
    r=subprocess.run(c,env=port.env,capture_output=True)
    if r.returncode: print((r.stdout+r.stderr).decode('mbcs','replace')[-3000:]); sys.exit(1)
    O.append(o)
e=C+'\\obj\\t\\'+n+'.exe'
r=subprocess.run([tool('link.exe'),'/nologo','/OUT:'+e,'/BASE:'+os.environ.get('BASE','0x02000000'),'/FIXED','/INCREMENTAL:NO','/DYNAMICBASE:NO','/OPT:NOREF,NOICF','/DEBUG']+O+['user32.lib','dbghelp.lib'],env=port.env,capture_output=True); t=(r.stdout+r.stderr).decode('mbcs','replace')
print(t[-int(os.environ.get('TAIL','3000')):] if r.returncode else 'linked '+e); sys.exit(r.returncode)
