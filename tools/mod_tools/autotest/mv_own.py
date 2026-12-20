# auto-test 13/12, coordinator OK: own pictures (automation\shots) and finished campaign_matrix runs of 13/12 to D:. copy with robocopy /XJ, compare count + size, only then remove the source, leave a note
import os,glob,subprocess,shutil,time,sys
R=r'C:\BSP\Battlestation Pacifics\MOD\analysis'; B=r'D:\BSP_archive\autotest_20261213'; KEEP=('sky_y','fly_y2','harbour_9','harbour_10','harbour_11','hill_y2','white_','a60_','bigb_g0','harbtrace'); NW=0x08000000
def S(d): L=[(os.path.relpath(os.path.join(r,f),d),os.path.getsize(os.path.join(r,f))) for r,_,fs in os.walk(d) for f in fs]; return sorted(L)
def stop():
    return os.path.exists(R+r'\..\pipeline\MEASURE_ON_MAIN.txt') or 'bsp_hybrid.exe' in subprocess.run(['tasklist','/FI','IMAGENAME eq bsp_hybrid.exe','/NH'],capture_output=True,text=True,creationflags=NW).stdout.lower()
D=[d for d in glob.glob(R+r'\campaign_matrix\*') if os.path.isdir(d) and not os.lstat(d).st_file_attributes&0x400 and not os.path.basename(d).lower().startswith(KEEP) and os.path.isdir(d+r'\cases') and os.path.getmtime(d)>time.mktime((2026,12,13,0,0,0,0,0,-1)) and time.time()-os.path.getmtime(d+r'\cases')>3600]
N=[]
for d in D:
    if stop(): sys.exit('STOP: game or measurement')
    t=B+r'\campaign_matrix'+'\\'+os.path.basename(d); subprocess.run(['robocopy',d,t,'/E','/XJ','/R:1','/W:1','/NP','/NFL','/NDL'],capture_output=True,creationflags=NW)
    if S(d)==S(t): shutil.rmtree(d); N.append(os.path.basename(d))
    else: print('differs, source kept',d)
open(R+r'\campaign_matrix\MOVED_TO_D_20261213_B.txt','a').write(B+r'\campaign_matrix: '+', '.join(N)+'\n'); print(len(N),'runs moved')
s=R+r'\automation\shots'; t=B+r'\shots'; old=[f for f in glob.glob(s+r'\*') if os.path.isfile(f) and time.time()-os.path.getmtime(f)>3600]; n=0; os.makedirs(t,exist_ok=True)
for f in old:
    if n%200==0 and stop(): sys.exit('STOP: game or measurement')
    g=t+'\\'+os.path.basename(f); shutil.copy2(f,g)
    if open(f,'rb').read()==open(g,'rb').read(): os.remove(f); n+=1
open(s+r'\MOVED_TO_D_20261213.txt','w').write(t); print(n,'pictures moved; C: %.1f GB free'%(shutil.disk_usage('C:\\').free/1e9))
