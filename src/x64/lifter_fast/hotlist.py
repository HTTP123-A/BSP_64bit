# hotlist.py OUT NAME... : functions seen by the sampler (obj/prof/NAME.tsv, tests/prof/prof.cpp) in any guest thread, most seen first; self counts 5 times as much as being on the stack
import sys,re,bisect,collections
F=sorted({int(x,16) for x in re.findall(r'^Fn s_(\w{8}) =',open('game_fast2/gen/g_table.cpp').read(),re.M)}); fn=lambda v:F[bisect.bisect_right(F,v)-1]; c=collections.Counter()
for n in sys.argv[2:]:
    for l in open('obj/prof/%s.tsv'%n):
        a=l.rstrip('\n').split('\t')
        if a[0]!='S': continue
        w=float(a[3]) if len(a)>3 else 0
        if w<=0: continue
        s={fn(int(x,16)) for x in a[5:25]}; k=int(a[4],16)
        if k: c[fn(k)]+=5
        for x in s: c[x]+=1
L=[(v,n) for v,n in c.most_common() if n>=3]; open(sys.argv[1],'w').write('\n'.join('%08X %d'%x for x in L)); print(len(c),'seen',len(L),'kept')
