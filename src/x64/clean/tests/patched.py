# which functions we replace contain a wanted patch of the exe image? Such a C++ body must contain the change too (checked 14/12: 42C610 51E7E0 51EF00 5484F0 A40DF0 read the patched bytes, 730160 has its own limit check, 9B22C0 calls the cave). python tests/patched.py
import json,re,bisect,os
G=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
F=sorted({int(x,16) for x in re.findall(r'\{0x([0-9A-Fa-f]+)',open(G+'/obj/tab.cpp').read())}); reg=dict((int(l[:8],16),l.split('\t')[1].strip()) for l in open(G+'/clean/out_registered.txt'))
F=sorted(set(F)|set(reg)); P=[(int(p['va'],16),p['group'],p['what']) for p in json.load(open(G+'/obj/bsp_guest.json'))['places'] if p['on']]
for l in open(G+'/../../../migrate/patch_sites.tsv').read().splitlines()[1:]: p=l.split('\t'); P.append((int(p[0],16),'file',p[3]))
n=0
for a,g,w in sorted(P):
    i=bisect.bisect_right(F,a)-1; f=F[i]
    if a<0xCE3000 and f in reg: n+=1; print('%08X in %08X %-45s %s %s'%(a,f,reg[f],g,w[:90]))
print(len(F),'functions,',len(P),'patch places,',n,'inside replaced functions')
