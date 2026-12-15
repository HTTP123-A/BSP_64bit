# our C++ in the translated exe up to the main menu. Everything lives below clean\obj\t\boot; runs take the lead's run lock (one boot.exe at a time, never while the owner plays).
#   bootrun.py link                       boot_clean.exe = the lead's last link (obj\link.rsp) + every module of clean
#   bootrun.py link old                   the same with the lead's objects of the last good link (obj\t\boot\snap), so that a long series does not follow his changes
#   bootrun.py each [MODULE ...]          one run for each module alone (none named = all), result lines also in obj\t\boot\each.txt
#   bootrun.py split [MODULE ...]         all together, then halves of what fails (far fewer runs than each)
#   bootrun.py mission NAME [words as run]   the same in the mission IJN11: frames per second and world.txt against the run "moff" (run that one first)
#   bootrun.py run NAME [all] [MODULE ...] [-MODULE ...] [+ADDRESS ...]   one run, the named modules on; prints how it ended and the difference of engine.log to the run "off"
import sys,os,subprocess,re,difflib,time,shutil
H=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); C=H+'\\clean'; T=C+'\\obj\\t\\boot'; sys.path[:0]=[C,H+'\\boot']; import port,run_lock
os.makedirs(T+'/boot',exist_ok=True); open(T+'/boot/live.ini','w').write('films=2\nsound=2\n'); 
for f in('imports/films/films32.exe','imports/films/bink64/bink64.dll'): os.makedirs(os.path.dirname(T+'/'+f),exist_ok=True); (not os.path.exists(T+'/'+f) or os.path.getmtime(H+'/'+f)>os.path.getmtime(T+'/'+f)) and shutil.copy2(H+'/'+f,T+'/'+f)     # the program looks for them beside itself
EXE=os.environ.get('BOOT',T+'\\boot_clean.exe')
MODS='a3tasks a4s2 actuator aiplanner anim_cpp app_core audio_port b8 ballistic blend_speed camera64 camera_input coast_distance coast_hit collide coord dogfight_step dyn_physics effect_cpp follow_controls follow_station follow_tick game_world gui_cpp gunbot guns keep_apart last3 last46 lua_cpp luab math_geom mission_rules motion_bodies motion_gjk motion_planes motion_ships path_clock physics_port platform_core render_core repairs rocket_phase scene_data scene_lod sensor shipdrive shipphys slack_tangent strafe_phase strafe_range strafe_ready subai terrain_height turn_arc turn_clearance unit_entity vdclass vfs_asset weapon world_geo world_to_cell zone_boundary zone_contains zone_distance zone_side crt_math crt_memory crt_text no_statistics no_xlive_pipe'.split()
def load(d):
    L=[]
    for l in open(d+'/engine.log',encoding='latin1'):
        m=re.match(r'\S+ \S+ INFO (\[\w+\]) ?(.*)',l)
        if not m: continue
        t=re.sub(r'0x[0-9a-f]{6,8}\b|\b[0-9a-f]{7,8}\b','ADDR',m[2],flags=re.I); t=re.sub(r'[\d.]+ ?ms|\b\d+\.\d+\b','#',t).rstrip()
        if t and not re.match(r'(Playing|Opening|Closing) movie|WARNING: Resource not in container',t.strip()): L.append(m[1]+' '+t)   # the background film is a random choice
    return L
def base():     # the game folder is named by the caller, never taken over from boot\paths.txt: a run must not move to another folder because that file changed
    b=os.environ.get('GAME_BASE'); return b if b else sys.exit('GAME_BASE=folder of the game files (read only) is not set: no run')
def run(name,words,limit=int(os.environ.get('LIMIT',50))):
    d=T+'\\'+name; 0; shutil.rmtree(d,ignore_errors=True); os.makedirs(d+'/clean'); os.makedirs(d+'/game',exist_ok=True)
    exe=d+'\\boot_%s.exe'%name; os.link(EXE,exe)                           # own folder with everything beside the program (world.txt, single-instance name)
    for f in('boot/live.ini','imports/films/bink64/bink64.dll'): os.makedirs(os.path.dirname(d+'/'+f),exist_ok=True); shutil.copy2(T+'/'+f,d+'/'+f)
    if os.environ.get('D3D'):     # D3D="renderer=2 short_path=1": with our renderer (folder renderer beside BOOT), hidden window
        open(d+'/boot/d3d9.ini','w').write('[d3d9]\n'+os.environ['D3D'].replace(' ','\n')+'\n'); shutil.copytree(os.path.dirname(EXE)+'/renderer',d+'/renderer')
    elif not os.environ.get('PICTURE'): open(d+'/boot/d3d9.ini','w').write('[d3d9]\nrenderer=0\n')
    on=[w for w in words if w[0] not in '-+']; ini=[l for l in open(os.environ['INI'],encoding='latin1') if not l.startswith('all=') and l.split('=')[0] not in {x.lstrip('-+') for x in words}] if 'INI' in os.environ else [l for l in open(C+'/replace.ini') if not l.startswith(('all=','motion_'))]     # INI=boot/train2_replace.ini: the words change single lines
    ini.insert(1,'all=%d\n'%('all' in on)); ini+=['%s=1\n'%w for w in on if w!='all']+['%s=0\n'%w[1:] for w in words if w[0]=='-']+['%s=1\n'%w[1:] for w in words if w[0]=='+']
    open(d+'/clean/replace.ini','w').writelines(ini); open(d+'/paths.txt','w').write('exe=%s\nbase=%s\noverlay=%s\\game\nlimit=%d\nargs=skipLogos skipTitle\n%s'%(T+'\\snap\\bsp_guest.exe',base(),d,limit,''.join('%s=%s\n'%(k.lower(),os.environ[k]) for k in('MISSION','PLAY','END','DUMP','FIXED','SPEED') if k in os.environ)))     # MISSION=IJN11 PLAY=30 in the environment: into the mission
    with (run_lock.alone() if os.environ.get('ALONE') else run_lock.run()):     # ALONE=1: time measurement, nothing else runs or compiles
        if run_lock.playing(): sys.exit('the owner plays: no run')
        t=time.time()
        PR=os.environ.get('PROF')     # PROF=1: under the sampler of tests/prof, result obj/prof/w_NAME.tsv + .log, then tests/prof/mission.py w_NAME
        p=subprocess.Popen(([H+'\\obj\\prof\\prof.exe',d+'\\prof.tsv',str(limit),'2'] if PR else [])+[exe,d+'\\paths.txt'],cwd=d,stdout=open(d+'/all.txt','wb'),stderr=subprocess.STDOUT,env=dict(os.environ,**({'G64_HIGH':'1'} if PR else {}),G64_INI=r'C:\BSP\BSP_Source\config\game\bsp_ultra.ini'),creationflags=0x08004000)
        try: rc=p.wait(limit+40)                                                # never ended from outside: two programs ended by force stayed stuck in the kernel (14/12)
        except BaseException as e:
            import ctypes; k=ctypes.windll.kernel32; h=k.OpenEventW(2,False,'Local\\BSP_x64_stop_%d'%p.pid); h and k.SetEvent(h)       # runtime/quit.cpp: the program leaves by itself
            try: rc=p.wait(60)
            except subprocess.TimeoutExpired: print('   OVER THE LIMIT:',name,'pid',p.pid,'still runs, left alone',flush=True); rc='still running'
            if not isinstance(e,subprocess.TimeoutExpired): raise
    if PR: shutil.copy2(d+'/prof.tsv',H+'/obj/prof/w_%s.tsv'%name); shutil.copy2(d+'/guest64.log',H+'/obj/prof/w_%s.log'%name)
    A=open(d+('/guest64.log' if PR else '/all.txt'),encoding='mbcs',errors='replace').read().splitlines(); L=load(d); ref=os.environ.get('REF','moff') if 'MISSION' in os.environ else 'off'; R=load(T+'\\'+ref) if name!=ref and os.path.exists(T+'/'+ref+'/engine.log') else L
    D=[x for x in difflib.unified_diff(R,L,lineterm='',n=0) if x[0] in '+-' and x[:3] not in('+++','---')]; stop=[l for l in A if re.search(r'STOP|guest fault|unhandled',l)]; on=[re.search(r'C\+\+: (\d+)',l)[1] for l in A if 'clean C++:' in l]; menu=any('584AE0' in l and 'done' in l for l in A)
    print('%-16s on %s menu %s exit %s after %d s, engine log %d lines, different from off: %d%s'%(name,on[0] if on else '?','yes' if menu else 'NO',rc,time.time()-t,len(L),len(D),'  '+stop[0][:200] if stop else ''),flush=True); return rc,D,A
def world(a,b):     # first step where world.txt of two runs differs (FIXED=1 DUMP=20: one line per unit every 20 steps)
    try: x,y=[open(T+'/%s/world.txt'%n).read().split('STEP ')[1:] for n in(a,b)]
    except OSError: return 'no world.txt'
    for k,(p,q) in enumerate(zip(x,y)):
        if p!=q:
            P,Q=p.splitlines(),q.splitlines(); d=[(i,j) for i,j in zip(P,Q) if i!=j]
            return 'world equal up to step %s, then %d of %d units differ: %s | %s'%(x[k-1].split()[0] if k else '-',len(d),len(P),*(d[0] if d else (len(P),len(Q))))
    return 'world equal in all %d dumps (%d / %d)'%(min(len(x),len(y)),len(x),len(y))
def counts(a,b):     # units alive per kind and side in the last dump both runs have (worker order makes positions differ in the last bit between equal programs)
    import collections
    try: x,y=[open(T+'/%s/world.txt'%n).read().split('STEP ')[1:] for n in(a,b)]
    except OSError: return 'no world.txt'
    n=min(len(x),len(y)); f=lambda q:collections.Counter('%s/side%s%s'%(m[1],m[2],' dead' if m[3]!='0' else '') for m in re.finditer(r'^(\w\w) \d+ side (\d+) dead (\d+)',q,re.M))
    if not n: return 'no dump'
    p,q=f(x[n-1]),f(y[n-1]); d=['%s %d -> %d'%(k,p[k],q[k]) for k in sorted(p|q) if p[k]!=q[k]]; return 'dump %d: %d units, %s'%(n,sum(q.values()),'same number of every kind' if not d else 'kinds with other numbers: '+', '.join(d))
def mission(name,words,ref=os.environ.get('REF','moff')):     # IJN11 for PLAY seconds of game time, then back to the menu
    for k,v in dict(MISSION='IJN11',PLAY='60',DUMP='0',FIXED='0',SPEED='2').items(): os.environ.setdefault(k,v)     # short test: 60 s of game time at x2; DUMP=20 FIXED=1 SPEED=1 for the comparison of two runs
    rc,D,A=run(name,words,int(os.environ.get('LIMIT',240)))
    f=[float(m[1]) for l in A for m in [re.search(r'game time, \d+ frames, .*?([\d.]+) frames/s',l)] if m]; print('   frames/s %s = %s ms; %s; %s'%(f,['%.1f'%(1000/x) for x in f if x],world(ref,name)+'; '+counts(ref,name) if name!=ref else '','came back to the menu' if any('back at the menu' in l for l in A) else 'did NOT come back to the menu'),flush=True)
    res=[l.split('MISSION RESULT ')[1] for l in A if 'MISSION RESULT ' in l]; bad=[l[l.find(']')+2:][:200] for l in A if re.search(r'STOP|guest fault|unhandled',l) and 'weapon port' not in l]; hst=[l.split('host:')[1].strip()[:420] for l in A if '  host:' in l]
    print('   RESULT',res or 'none',flush=True); [print('   FAULT',b,flush=True) for b in bad[:3]]; [print('   HOST',h,flush=True) for h in hst[:1]]
    return rc,D,A
if __name__=='__main__':
    if sys.argv[1]=='link':
        O=[l.strip().strip('"') for l in open(H+'/obj/link.rsp')]; O=[('/OUT:'+EXE) if x.startswith('/OUT:') else '/PDB:'+T+'\\boot_clean.pdb' if x.startswith('/PDB:') else '/MAP:'+T+'\\boot_clean.map' if x.startswith('/MAP:') else x for x in O if 'WHOLEARCHIVE' not in x]
        S=T+'\\snap'; mine=[x for x in O if x.lower().endswith('.obj')]; nm=lambda x:S+'\\'+x.replace('/','_').replace('\\','_').replace(':','')
        if 'old' in sys.argv: O=[nm(x) if x.lower().endswith('.obj') else S+'\\game_core.lib' if 'game_core.lib' in x else x for x in open(S+'/list.txt').read().split('\n')]; O[:]=[{'/OUT':'/OUT:'+EXE,'/PDB':'/PDB:'+EXE[:-4]+'.pdb','/MAP':'/MAP:'+EXE[:-4]+'.map'}.get(x[:4],x) for x in O]
        else: LIST=list(O)
        import glob                              # clean\*.cpp as they are now, not as the lead compiled them
        for f in glob.glob(C+'/*.cpp'):
            b=os.path.basename(f)[:-4]; o=T+'\\own_'+b+'.obj'; K=[k for k,x in enumerate(O) if os.path.basename(x.replace('\\','/')) in(b+'.obj','obj_rt_'+b+'.obj')]
            if not K: continue
            with run_lock.cl(): r=subprocess.run([port.CL,'/nologo','/c',f,'/Fo'+o,'-O2','-GS-','-EHsc','-std:c++20','-W3','-Iruntime'],env=port.env,capture_output=True,cwd=H,creationflags=0x4000)
            if r.returncode: sys.exit(r.stdout.decode('mbcs')[-1500:])
            O[K[0]]=o
        import json; done=json.loads(subprocess.run(['git','show','HEAD:clean/modules.json'],cwd=H,capture_output=True,creationflags=0x08000000).stdout); tracked=subprocess.run(['git','ls-files','clean/own'],cwd=H,capture_output=True,text=True,creationflags=0x08000000).stdout.split(); done=[m for m,v in port.MOD.items() if m in done or 'clean/own/'+v.get('own','?') in tracked]     # modules still in work are not committed
        no=[m for m in port.MOD if m not in done or not os.path.exists(C+'\\obj\\%s.obj'%m)]; no and print('left out (not committed or no object):',*no)
        O+=[C+'\\obj\\%s.obj'%m for m in port.MOD if m not in no]+sorted({C+'\\obj\\x_'+os.path.basename(x)[:-4]+'.obj' for k,m in port.MOD.items() if k not in no for x in m.get('extra',[])})
        open(T+'/link.rsp','w').write('\n'.join('"%s"'%x for x in O)); link=next(p+'\\link.exe' for p in port.P if os.path.exists(p+'\\link.exe'))
        with run_lock.cl(): r=subprocess.run([link,'/nologo','@'+T+'\\link.rsp'],env=port.env,capture_output=True,cwd=H,creationflags=0x4000)
        print('\n'.join(l[:260] for l in (r.stdout+r.stderr).decode('mbcs','replace').splitlines() if 'LNK4281' not in l and 'LNK4254' not in l)[-3000:] or 'linked')
        if not r.returncode and 'old' not in sys.argv:
            shutil.rmtree(S,ignore_errors=True); os.makedirs(S); [shutil.copy2(H+'\\'+x if x[1]!=':' else x,nm(x)) for x in mine]; shutil.copy2(H+'/game_core/game_core.lib',S); shutil.copy2(H+'/obj/bsp_guest.exe',S); open(S+'/list.txt','w').write('\n'.join(LIST))
        sys.exit(r.returncode)
    if sys.argv[1]!='link' and b'WRITE INTO THE GAME FOLDER refused' not in open(EXE,'rb').read().replace(b'\0',b''): sys.exit('this program has no write guard: link it again')
    if sys.argv[1]=='split':                        # all named modules together; what fails is halved until single modules are left
        def go(M):
            rc,D,A=run('s%d_%s'%(len(M),M[0]),M); bad=rc!=99 or D or not any('584AE0' in l and 'done' in l for l in A)
            with open(T+'/split.txt','a') as f: f.write('%s\t%s\t%d\t%s\t%s\n'%('BAD' if bad else 'ok',rc,len(D),' '.join(M),' | '.join(x[:160] for x in D[:6])))
            if bad and len(M)>1: go(M[:len(M)//2]); go(M[len(M)//2:])
        go(sys.argv[2:] or MODS); sys.exit()
    if sys.argv[1]=='each':
        for m in sys.argv[2:] or MODS:
            rc,D,A=run('m_'+m,[m])
            with open(T+'/each.txt','a') as f: f.write('%s\t%s\t%d\t%s\n'%(m,rc,len(D),' | '.join(x[:160] for x in D[:6])))
        sys.exit()
    rc,D,A=(mission if sys.argv[1]=='mission' else run)(sys.argv[2],sys.argv[3:])
    for x in D[:24]: print('  ',x[:200])
