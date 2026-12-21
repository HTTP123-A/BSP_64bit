"""burst.py SHOTS_DIR OUT_PREFIX [--from S] [--to S] [--n 12] [--delete]
Turns a run of flight pictures (frame_<n>[_clock<tenths>].png, as the d3d9 ring writes them) into what a person looks at:
  OUT_PREFIX_sheet.jpg  contact sheet of N pictures spread over the window (mission clock S..S when the names carry it), 960 px wide each, with the clock
  OUT_PREFIX.gif        every picture of the window at 480 px, 4 per second
  OUT_PREFIX_motion.tsv per picture: clock, mean change against the previous picture (whole frame and centre third), so a moment of action can be found
--delete removes the raw PNG of SHOTS_DIR afterwards (owner 21/12: keep the sheet, the gif and the verdict, not the raw frames)."""
import sys,os,re,glob,numpy as np
from PIL import Image,ImageDraw
a=sys.argv[1:]; d,out=a[0],a[1]
def opt(k,v): return type(v)(a[a.index(k)+1]) if k in a else v
lo,hi,n,dele=opt('--from',-1e9),opt('--to',1e9),opt('--n',12),'--delete' in a
F=[]
for f in glob.glob(os.path.join(d,'frame_*.png')):
    m=re.search(r'frame_(\d+)(?:_clock(\d+))?\.png$',f)
    if m: F.append((int(m[1]),int(m[2])/10 if m[2] else None,f))
F.sort(); W=[x for x in F if x[1] is None or lo<=x[1]<=hi]
if not W: print('BURST no pictures in',d); sys.exit(1)
rows=[]; prev=None; small=[]
for fr,c,f in W:
    im=Image.open(f).convert('RGB'); g=np.asarray(im.convert('L').resize((240,150)),dtype=np.float32)
    if prev is not None: dd=np.abs(g-prev); rows.append((fr,c,dd.mean(),dd[50:100,80:160].mean()))
    else: rows.append((fr,c,0.,0.))
    prev=g; small.append((fr,c,im.resize((480,int(480*im.height/im.width)))))
open(out+'_motion.tsv','w').write('frame\tclock\tchange\tchange_centre\n'+''.join('%d\t%s\t%.2f\t%.2f\n'%(r[0],'' if r[1] is None else '%.1f'%r[1],r[2],r[3]) for r in rows))
pick=[W[int(round(i*(len(W)-1)/max(1,n-1)))] for i in range(min(n,len(W)))]
th=[]
for fr,c,f in pick:
    im=Image.open(f).convert('RGB'); im=im.resize((960,int(960*im.height/im.width))); ImageDraw.Draw(im).text((8,8),'frame %d%s'%(fr,'' if c is None else '  t %.1f s'%c),fill=(255,255,0)); th.append(im)
cols=3; h=th[0].height; S=Image.new('RGB',(960*cols,h*((len(th)+cols-1)//cols)))
for i,im in enumerate(th): S.paste(im,((i%cols)*960,(i//cols)*h))
S.save(out+'_sheet.jpg',quality=85)
small[0][2].save(out+'.gif',save_all=True,append_images=[s[2] for s in small[1:]],duration=250,loop=0)
top=sorted(rows,key=lambda r:-r[3])[:3]
print('BURST %d pictures (%s..%s s), sheet %s, gif %s, most change in the centre at %s'%(len(W),W[0][1],W[-1][1],out+'_sheet.jpg',out+'.gif',', '.join('t %s'%r[1] for r in top)))
if dele:
    for x in F: os.remove(x[2])
    print('BURST raw pictures deleted:',len(F))
