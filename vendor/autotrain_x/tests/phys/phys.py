# phys.py EXE SWITCHES MODE(break|sink) MISSION [physics=1] [wait=10] : hidden mission with a ship for the player; after wait s game time the ship breaks in two / is killed. Pictures every 60 frames -> obj/phys/MODE_MISSION_pN.png (sheet of 12)
import sys,os,subprocess,shutil,glob,re
G=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(G); sys.path.insert(0,'boot'); import run_lock
EXE,SW,MODE,M=sys.argv[1:5]; kv=dict(x.split('=',1) for x in sys.argv[5:]); ph=kv.get('physics','1'); n='phys_%s_%s_p%s%s'%(MODE,M,ph,kv.get('tag','')); R='obj/run/'+n; O='obj/phys'; os.makedirs(O,exist_ok=True)
os.environ['G64_ACT']='%s:%s'%(MODE,kv.get('wait','10'))
sw='obj/%s.ini'%n; L=[l for l in open(SW,encoding='latin1').read().split('\n') if not l.startswith('physics=')]; open(sw,'w',encoding='latin1').write('\n'.join(L+['physics='+ph])+'\n')
for f in glob.glob(R+'/*.png'): os.remove(f)
while run_lock.held('quiet'): __import__('time').sleep(3)
r=subprocess.run([sys.executable,'-B','auto.py',n,'build=0','exe='+EXE,'mission='+M,'play='+kv.get('play','60'),'speed=1','clean=0','picture=1','end=2','limit=900','shot_every=30','switches='+sw],capture_output=True,text=True,errors='replace',creationflags=0x08000000)
t=open(R+'/live.txt',errors='replace').read()+''.join(open(f,errors='replace').read() for f in glob.glob(R+'/engine.log')+glob.glob(R+'/**/*.log',recursive=True)); print(n,re.findall(r'MISSION act.*|MISSION no unit.*',t)[:6],*[l[:260] for l in re.findall(r'MISSION RESULT.*|STOP:.*|\]   clean:.*',t)[:4]],r.stdout.strip()[-40:],sep='\n  ')
from PIL import Image
F=sorted(glob.glob(R+'/frame_*.png'),key=lambda f:int(re.search(r'(\d+)\.png',f)[1])); print('  pictures',len(F)); F=F[-25:-1][::2]; W=Image.new('RGB',(2560,1080))
for i,f in enumerate(F): W.paste(Image.open(f).convert('RGB').resize((640,360)),(640*(i%4),360*(i//4)))
W.save('%s/%s.png'%(O,n))
