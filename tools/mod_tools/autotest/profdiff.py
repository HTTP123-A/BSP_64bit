# python profdiff.py A B [C] : compare unpacked profiles by full key path; with C: paths changed A->B and A->C side by side
import sys,re,io,contextlib
src=open(__file__.replace('profdiff','profcmp')).read(); ns={}
exec(src[:src.index('a=un(')],ns)
def flat(f):
    with contextlib.redirect_stdout(io.StringIO()): t=ns['un'](f)
    st=[]; d={}
    for l in t.splitlines():
        s=l.strip().rstrip(',')
        m=re.match(r'(?:\[(.+?)\]|(\w+))\s*=\s*(.*)$',s)
        if m and m[3]=='{': st.append(m[1] or m[2])
        elif s=='{': st.append('#')
        elif s=='}': st and st.pop()
        elif m: d['/'.join(st+[m[1] or m[2]])]=m[3]
    return d,t
a,ta=flat(sys.argv[1]); fs=[flat(f) for f in sys.argv[2:]]
print('values',len(a),[len(x[0]) for x in fs],'braces ok',[x[1].count('{')==x[1].count('}') for x in fs])
K=[k for k in dict.fromkeys(list(a)+[k for x,_ in fs for k in x]) if 'Bonus' not in k and any(x.get(k)!=a.get(k) for x,_ in fs)]
for k in K: print(k[-110:],'|',a.get(k),'|',' | '.join(str(x.get(k)) for x,_ in fs))
for n in ('Bonus',): print(n,[sorted(v for k,v in x.items() if n in k)==sorted(v for k,v in fs[0][0].items() if n in k) for x,_ in fs])
if len(fs)>1: print('same set of keys in both:',set(fs[0][0])==set(fs[1][0]), 'only 1:',sorted(set(fs[0][0])-set(fs[1][0]))[:8],'only 2:',sorted(set(fs[1][0])-set(fs[0][0]))[:8])
