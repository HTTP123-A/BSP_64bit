import sys,glob,re; from PIL import Image
n=sys.argv[1]; a=int(sys.argv[2]); c=int(sys.argv[3]); W=Image.new('RGB',(2560,600*((c+4)//5)))
L=[min(255,int((i/255)**.45*300)) for i in range(256)]*3
for r,p in enumerate(('p0','p1')):
    F=sorted(glob.glob('obj/run/phys_'+n+'_'+p+'/frame_*.png'),key=lambda f:int(re.search(r'(\d+)\.png',f)[1])); print(len(F))
    for i,f in enumerate(F[a:a+c]): W.paste(Image.open(f).convert('RGB').resize((512,288)).point(L),(512*(i%5),300*(r+2*(i//5))))
W.save('obj/phys/strip_'+n+'.png')
