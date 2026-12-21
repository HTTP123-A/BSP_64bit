# menu_mouse.py MACHINE RUN  - drives the running menu flight RUN with the mouse, step by step, and looks at the title plate after each step.
#   References: menu_ref\*.png, cut from B10.104b (21/12/2026, every button worked). Called by MENU_MOUSE.sh.
import sys,os,subprocess,time
from PIL import Image,ImageChops,ImageStat
import os; H=os.path.dirname(os.path.abspath(__file__)).replace(chr(92),'/'); MH=H if os.path.exists(H+'/machine.sh') else os.path.dirname(H); G=os.path.abspath(H+'/../../..').replace(chr(92),'/'); M,RUN=sys.argv[1:3]; RD=H+'/menu_ref'; OUT=G+'/out/w4060/%s_look'%RUN   # machine.sh (MH): beside this file (w4t copy) or one folder up (tools/win4060)
os.makedirs(RD,exist_ok=True); os.makedirs(OUT,exist_ok=True)
ROOT={'lg':'C:\\BSP_hidden','win4060':'D:\\test\\w4060'}[M]
BASH=r'C:\Program Files\Git\bin\bash.exe'
def sh(body): return subprocess.run([BASH,'-c','export W4060_MACHINE=%s; HERE=\"%s\"; . \"$HERE/machine.sh\"; mload; %s'%(M,MH,body)],capture_output=True,text=True,errors='replace').stdout
def ps(t): return sh("Wr \"%s\""%t.replace('\\','\\\\').replace('$','\\$').replace('"','\\"'))
def post(steps):      # the runner reads the file at the same time: try again until the line is in
    r=ps("foreach ($i in 1..20) { try { Add-Content '%s\\runs\\%s\\steps.txt' -Encoding ASCII -Value ('%s' -split ';') -EA Stop; 'posted'; break } catch { Start-Sleep -Milliseconds 150 } }"%(ROOT,RUN,steps))
    if 'posted' not in r: print('step not posted:',steps,r.strip()[:200],flush=True)
def look(name):
    f=ps("(gci '%s\\runs\\%s\\shots\\*.png' | sort LastWriteTime | select -Last 2 | select -First 1).Name"%(ROOT,RUN)).strip().splitlines()
    if not f: return None
    p=OUT+'/'+name+'.png'; sh('GET "$M_RF/runs/%s/shots/%s" "%s"'%(RUN,f[-1].strip(),p))
    return Image.open(p).convert('L').resize((620,465)) if os.path.exists(p) else None
def same(a,b): return ImageStat.Stat(ImageChops.difference(a,b)).mean[0]
def at(x,y): return 'move:-5000:-5000;w:0.2;move:%d:%d;w:0.6;'%(x,y)
C='click:150'
# line: name | expected (region_page, !x = must be gone, - = picture only) | steps; @x,y = pointer to x,y of the picture at 620x465, CLICK, BACK, SELECT | seconds
R={'T':(222,68,400,87),'P':(250,121,370,141),'D':(245,128,340,175),'Q':(240,188,380,230)}
def refs(k): return {f[:-4]:Image.open(RD+'/'+f) for f in os.listdir(RD) if f.startswith(k+'_')}
def judge(im,want):
    no=want[0]=='!'; w=want.lstrip('!'); c=im.crop(R[w[0]]); d={k:same(c,v) for k,v in refs(w[0]).items()}; b=min(d,key=d.get)
    hit=b==w and d[b]<12; return (not hit if no else hit),'%s %.1f'%(b,d[b])
def lead(m): x,y=int(m[1]),int(m[2]); return at(round((x-4)/1.3),y+4).rstrip(';')
import re
S=[l for l in open(os.environ.get('MENU_STEPS') or H+'/menu_steps.txt',encoding='utf-8').read().splitlines() if l.strip() and l[0]!='#']
bad=[]; notes=[]; n=0; t0=time.time(); lost=0; prev=''
for l in S:
    name,want,steps,sec=[x.strip() for x in l.split('|')]; raw=steps
    if name.startswith('fight') and float(os.environ.get('W4060_SPEED') or 1) != 1: sec = str(float(sec) / float(os.environ['W4060_SPEED']))   # battle time only: menus stay real time
    for k,v in (('BACK','@526,420;CLICK'),('SELECT','@90,420;CLICK'),('START','@90,420;CLICK'),('CLICK',C)): steps=steps.replace(k,v)
    post(re.sub(r'@(\d+),(\d+)',lead,steps)); time.sleep(float(sec)+1.5); n+=1; nm='%02d_%s'%(n,name); im=look(nm)
    if im is None: bad.append(name+': no picture'); lost+=1; print(nm,'NO PICTURE',flush=True)
    elif want=='-': print(nm,'(picture only)',flush=True)
    else:
        ok,t=judge(im,want)
        if not ok:
            if steps=='key:27': post(steps)      # the first Esc only closed the support manager
            time.sleep(4); im=look(nm); ok,t=judge(im,want)
        if not ok and raw=='START' and t.split()[0]==prev:   # START did not take (seen on the LG after the Duel double click, 2 of 3 full runs): press it once more, say so
            post(re.sub(r'@(\d+),(\d+)',lead,steps)); time.sleep(float(sec)+1.5); im=look(nm); ok,t=judge(im,want)
            notes.append('%s: START needed a second press'%nm)
        print('%-26s %-16s %s  seen %s'%(nm,want,'ok' if ok else 'FAIL',t),flush=True)
        if ok and want[0] not in '!-': prev=want
        if not ok: bad.append('%s: %s expected, seen %s'%(nm,want,t)); lost+=1
    if lost>5: bad.append('given up after %d steps'%n); break
post('done')
print('PAGES','FAIL' if bad else 'PASS','%d steps, %d s'%(n,time.time()-t0),('| '+'; '.join(bad) if bad else '')+(' | note: '+'; '.join(notes) if notes else '')); sys.exit(bool(bad))
