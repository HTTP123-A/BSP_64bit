# sweep_sheet.py FOLDER OUT [NAME ...] : last picture of every run on one sheet
import sys,os,re
from PIL import Image,ImageDraw
R,O=sys.argv[1:3]; N=sys.argv[3:] or sorted(os.listdir(R)); P=[]
for n in N:
    F=sorted((f for f in os.listdir(R+'/'+n) if f.startswith('frame_') and f.endswith('.png')),key=lambda f:int(re.search(r'(\d+)\.png',f)[1])) if os.path.isdir(R+'/'+n) else []
    P+=[(n,f) for f in F[-2:]]
W=Image.new('RGB',(6*400,-(-len(P)//6)*240)); D=ImageDraw.Draw(W)
for i,(n,f) in enumerate(P): W.paste(Image.open(R+'/'+n+'/'+f).convert('RGB').resize((396,223)),(i%6*400,i//6*240)); D.text((i%6*400+4,i//6*240+225),n+' '+f[6:-4],fill=(255,255,0))
W.save(O)
