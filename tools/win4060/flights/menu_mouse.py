# menu_mouse.py MACHINE RUN  - drives the running menu flight RUN with the mouse, step by step, and looks at the title plate after each step.
#   References: menu_ref\*.png, cut from B10.104b (21/12/2026, every button worked). Called by MENU_MOUSE.sh.
import sys,os,subprocess,time
from PIL import Image,ImageChops,ImageStat
import io
def png_whole(b):   # 22/12 ("OSError: image file is truncated" on every menu flight): a shot fetched while the renderer still wrote it; whole = IEND chunk at the end and PIL reads every row
    if not b or not b.startswith(b'\x89PNG\r\n\x1a\n') or b'IEND' not in b[-16:]: return None
    try: im=Image.open(io.BytesIO(b)); im.load(); return im
    except Exception: return None
import re as _re
def middle(im,wide):   # 24.12: in the wide layout the 4:3 menu stands in the middle of the picture: cut to it, so steps and references hold. In the 4:3 layout it fills any picture (a 1024x768 desktop, picture 1920x1080: stretched)
    if not wide: return im
    w=round(im.height*4/3); x=(im.width-w)//2; return im.crop((x,0,x+w,im.height)) if x>0 else im
def at(x,y): return 'at:%.4f:%.4f;w:0.6;'%(x/620,y/465)   # a place of the picture at 620x465 in menu units (0..1 over 4:3); hidden_run.ps1 steers there by the game's own pointer
def b64_payload(line):   # 22/12 (n1r6b: every shot 'not whole'): PowerShell's progress records (CLIXML <Objs>...</Objs>, merged from stderr by Wr) land INSIDE the long base64 line; cut them out
    return _re.sub(r'<Objs\b.*?</Objs>|#< CLIXML|\s', '', line)
if '--selftest' in sys.argv:   # plants: a cut file, a file without its end chunk, garbage; the whole picture passes
    buf=io.BytesIO(); Image.new('RGB',(64,48),(10,20,30)).save(buf,'PNG'); good=buf.getvalue()
    cut=good[:len(good)//2]; noend=good[:-12]; junk=b'not a png'
    assert png_whole(good) is not None, 'a whole PNG was refused'
    for name,b in (('cut in half',cut),('no IEND',noend),('junk',junk),('empty',b'')): assert png_whole(b) is None, 'plant not caught: '+name
    import base64 as _b; e=_b.b64encode(good).decode(); k=len(e)//2
    mixed=e[:k]+'<Objs Version="1.1.0.1" xmlns="x"><Obj S="progress" RefId="0"><AV>Preparing modules for first use.</AV></Obj></Objs>'+e[k:]
    assert png_whole(_b.b64decode(b64_payload(mixed))) is not None, 'a shot with a progress record inside its base64 was refused'
    assert png_whole(_b.b64decode(_re.sub(r'[^A-Za-z0-9+/=]', '', mixed))) is None, 'plant not caught: progress text decoded into the picture'
    for w,h,wide in ((1024,768,0),(1920,1080,0),(1280,720,1),(1920,1080,1),(2560,1080,1)):   # a mark drawn at START's place of the menu is found at the same place of the judged picture
        im=Image.new('L',(w,h)); m=round(h*4/3) if wide else w; x0=(w-m)//2; sx=x0+round(0.15*m); sy=round(0.908*h); im.paste(255,(sx-m//50,sy-m//50,sx+m//50,sy+m//50))
        assert middle(im,wide).resize((620,465)).getpixel((93,422))==255, 'START not at its place in a %dx%d picture, wide %d'%(w,h,wide)
        if w*3!=h*4: assert middle(im,not wide).resize((620,465)).getpixel((93,422))!=255, 'plant not caught: a %dx%d picture judged as the other layout'%(w,h)
    assert at(93,422)=='at:0.1500:0.9075;w:0.6;', at(93,422)
    print('menu_mouse selftest: whole PNG read (also with a progress record inside the base64), 5 plants refused; START at its place in 5 pictures (4:3, stretched, wide), 4 judged as the wrong layout refused'); sys.exit(0)
WIDE=False
import os; H=os.path.dirname(os.path.abspath(__file__)).replace(chr(92),'/'); MH=H if os.path.exists(H+'/machine.sh') else os.path.dirname(H); G=os.path.abspath(H+'/../../..').replace(chr(92),'/'); M,RUN=sys.argv[1:3]; RD=H+'/menu_ref'; OUT=G+'/out/w4060/%s_look'%RUN   # machine.sh (MH): beside this file (w4t copy) or one folder up (tools/win4060)
os.makedirs(RD,exist_ok=True); os.makedirs(OUT,exist_ok=True)
ROOT={'lg':'C:\\BSP_hidden','win4060':'D:\\test\\w4060','lenovo':'C:\\BSP_old\\hidden','main':'C:\\BSP_test_main'}[M]   # lenovo: B20.11b dlcmap (machines/lenovo.env)
BASH=r'C:\Program Files\Git\bin\bash.exe'
def sh(body): return subprocess.run([BASH,'-c','export W4060_MACHINE=%s; HERE=\"%s\"; . \"$HERE/machine.sh\"; mload; %s'%(M,MH,body)],capture_output=True,text=True,errors='replace').stdout
def ps(t): return sh("Wr \"%s\""%t.replace('\\','\\\\').replace('$','\\$').replace('"','\\"'))
def post(steps):      # the runner reads the file at the same time: try again until the line is in
    r=ps("foreach ($i in 1..20) { try { Add-Content '%s\\runs\\%s\\steps.txt' -Encoding ASCII -Value ('%s' -split ';') -EA Stop; 'posted'; break } catch { Start-Sleep -Milliseconds 150 } }"%(ROOT,RUN,steps))
    if 'posted' not in r: print('step not posted:',steps,r.strip()[:200],flush=True)
def look(name):   # 22/12 (sshd flood): ONE ssh call per picture (the newest-but-one png comes back as base64), was a name call + a copy call
    import base64
    global WIDE
    for k in range(4):   # a picture still being written (or cut on the way) is fetched again, at most 4 times
        o=ps("$ProgressPreference='SilentlyContinue'; $f=(gci '%s\\runs\\%s\\shots\\*.png' | sort LastWriteTime | select -Last 2 | select -First 1); 'WIDE ' + [int]([bool](Select-String -Path '%s\\runs\\%s\\BSP64\\logs\\gui_widgets.txt' -Pattern '^screen \\d+ \\d+ 1' -EA 0)); if ($f) { 'PNG ' + [Convert]::ToBase64String([IO.File]::ReadAllBytes($f.FullName)) }"%(ROOT,RUN,ROOT,RUN))
        w=[x for x in o.splitlines() if x.startswith('WIDE ')]
        if w: WIDE=w[-1].strip()=='WIDE 1'   # the game's own flag (gui_probe.cpp)
        l=[x for x in o.splitlines() if x.startswith('PNG ')]
        if not l: return None
        try: b=base64.b64decode(b64_payload(l[-1][4:]))
        except Exception: b=b''
        im=png_whole(b)
        if im is not None:
            open(OUT+'/'+name+'.png','wb').write(b); return middle(im,WIDE).convert('L').resize((620,465))
        print(name,'picture not whole (%d bytes), again'%len(b),flush=True); time.sleep(1.0)
    return None
def same(a,b): return ImageStat.Stat(ImageChops.difference(a,b)).mean[0]
C='click:150'
# line: name | expected (region_page, !x = must be gone, - = picture only) | steps; @x,y = pointer to x,y of the picture at 620x465, CLICK, BACK, SELECT | seconds
R={'T':(222,68,400,87),'P':(250,121,370,141),'D':(245,128,340,175),'Q':(240,188,380,230)}
def refs(k): return {f[:-4]:Image.open(RD+'/'+f) for f in os.listdir(RD) if f.startswith(k+'_')}
def judge(im,want):
    no=want[0]=='!'; w=want.lstrip('!'); c=im.crop(R[w[0]]); d={k:same(c,v) for k,v in refs(w[0]).items()}; b=min(d,key=d.get)
    hit=b==w and d[b]<12; return (not hit if no else hit),'%s %.1f'%(b,d[b])
def lead(m): return at(int(m[1]),int(m[2])).rstrip(';')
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
