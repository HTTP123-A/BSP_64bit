# sheet.py RUN : 12 pictures of the last 24 of obj/run/RUN -> obj/phys/RUN.png
import sys,glob,re,os; from PIL import Image
os.chdir(os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..')); n=sys.argv[1]; F=sorted(glob.glob('obj/run/'+n+'/frame_*.png'),key=lambda f:int(re.search(r'(\d+)\.png',f)[1]))[-25:-1][::2]; W=Image.new('RGB',(2560,1080))
for i,f in enumerate(F): W.paste(Image.open(f).convert('RGB').resize((640,360)),(640*(i%4),360*(i//4)))
W.save('obj/phys/'+n+'.png'); print(F[0],F[-1])
