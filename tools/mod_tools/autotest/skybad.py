# python skybad.py FILE : % of the upper 30 % that is near-black flat / near-white speckle. Prints "black white"
import sys,warnings; warnings.filterwarnings("ignore")
from PIL import Image
im=Image.open(sys.argv[1]).convert('RGB'); w,h=im.size; im=im.crop((int(w*.0),0,w,int(h*.30))).resize((480,84),0); p=list(im.getdata()); n=len(p)
print(f"{100*sum(1 for r,g,b in p if r<20 and g<20 and b<20)/n:.1f} {100*sum(1 for r,g,b in p if min(r,g,b)>243)/n:.1f}")
