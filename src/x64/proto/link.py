# link the program with the translated files that are compiled so far (all 297 = the whole exe)
import glob,os,re,subprocess,sys
H=os.path.dirname(os.path.abspath(__file__))+'/..'; os.chdir(H); obj=sys.argv[1]; out=sys.argv[2]
import time; have=[o for o in sorted(glob.glob(obj+'/g_[0-9]*.obj')) if os.path.getsize(o)>2000 and time.time()-os.path.getmtime(o)>8]; V=set(); U=set()
for o in have:
    s=open('gen/'+os.path.basename(o)[:-4]+'.cpp').read(); V|=set(re.findall(r'^void (f_\w{8})\(Cpu& c\)',s,re.M)); U|=set(re.findall(r'\b(f_\w{8})\(?',s.split('(Cpu& c)')[0]))|set(re.findall(r'^void (f_\w{8})\(Cpu&\);',s,re.M))
miss=sorted(U-V); T=sorted(V-{'f_00C034F4','f_00C03570','f_00A6A1D0'})
open(obj+'/tab.cpp','w').write('#include "x32lift.h"\nnamespace x32 {\n'+''.join('void %s(Cpu&);\n'%f for f in T)+'void trap(Cpu&,u32);\n'+''.join('void %s(Cpu& c) { trap(c, 0x%su); }\n'%(f,f[2:]) for f in miss)+'extern const Entry exe_table[] = {\n'+''.join('{0x%su, %s},\n'%(f[2:],f) for f in T)+'};\nextern const u32 exe_table_n = %d;\n}\n'%len(T))
subprocess.run([sys.executable,'-B','proto/cc.py','64',obj,'-Od','-Iproto','-w','-std:c++20','--',obj+'/tab.cpp'],env=dict(os.environ,PRI='0x4000'))
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l)
ln=next(p+'\\link.exe' for p in env[next(x for x in env if x.upper()=='PATH')].split(';') if os.path.exists(p+'\\link.exe'))
r=subprocess.run([ln,'/nologo','/OUT:'+out,'/STACK:67108864','/HIGHENTROPYVA','/DYNAMICBASE',obj+'/tab.obj']+have+[obj+'/%s.obj'%n for n in('main','host','repo_ll','repo_ui')],env=env,capture_output=True); print((r.stdout.decode('mbcs')[-1500:]),'functions',len(T),'translated files',len(have),'missing callees',len(miss),os.path.getsize(out) if os.path.exists(out) else '')
