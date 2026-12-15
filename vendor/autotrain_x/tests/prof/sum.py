# sum.py NAME... : seconds to the main menu, CPU until then, PC load
import sys,re
for n in sys.argv[1:]:
    L=open('obj/prof/%s.log'%n,errors='replace').read(); f=lambda s:(re.search(r'\[ *([\d.]+) t\d+\] [^\n]*'+s,L) or [0,'nan'])[1]
    end=float(f('584AE0 main menu: top page: done')); S=[l.split('\t') for l in open('obj/prof/%s.tsv'%n) if l[0]=='S']; tot=sum(float(p[3]) for p in S); T=[l.split() for l in open('obj/prof/%s.tsv'%n) if l[0]=='T'][0]
    g=sum(float(p[3]) for p in S if float(p[1])<end*1000) if end==end else float('nan')
    print('%-10s shaders %s..%s  first frame %s  menu %.1f s; CPU to the menu %.1f Gcycles; whole run %.1f Gcycles, user %s kernel %s s'%(n,f('5030'),f('CreateThread.00C03B44'),f('737A50 application frame: entered'),end,g/1000,tot/1000,T[2],T[4]))
