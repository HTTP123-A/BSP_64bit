"""branches.py OUT: counting copies (autocpp/coverage_.py) of the exe functions that own/planes replaces, for the test on Linux: how many sides of their branches did the cases reach?"""
import sys,os,re,glob
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,os.path.abspath(H+'/../../../../autocpp/autocpp')); import coverage_
V=sorted({int(a,16) for f in glob.glob(H+'/../../own/planes/*.cpp') for a in re.findall(r'\{0x([0-9A-F]{6}), "planes_',open(f,encoding='utf-8').read())})
def put(name,text):
    p=sys.argv[1]+'/'+name
    if not os.path.exists(p) or open(p,encoding='utf-8').read()!=text: open(p,'w',newline='\n',encoding='utf-8').write(text)
os.makedirs(sys.argv[1],exist_ok=True)
def impossible(text):
    """sides that only lead to the check of an iterator of the C++ library (BF6713: the list has no owner, the end was passed): the game never takes them"""
    out=[]
    for f in re.findall(r'^void cov_\w+\(Cpu& c\) \{.*?^\}',text,re.S|re.M):
        L=f.split('\n'); place={m[1]:i for i,l in enumerate(L) if (m:=re.match(r'(L_\w+):',l))}
        def checks(i):
            for l in L[i:]:
                if 's_00BF6713' in l: return True
                if 'goto' in l or 'RET(' in l or 'CALL' in l or re.match(r'L_',l): return False
            return False
        for i,l in enumerate(L):
            m=re.search(r'cov_\((\d+), .*goto (L_\w+);',l)
            if not m: continue
            if checks(i+1): out.append(2*int(m[1]))
            if checks(place[m[2]]+1): out.append(2*int(m[1])+1)
    return out
skip=[]
for n,t in coverage_.sources(V).items(): put(os.path.basename(n),t); skip+=impossible(t)
put('skip.cpp','namespace test { extern const int neverTaken[] = {%s-1}; }\n'%''.join('%d, '%k for k in sorted(skip)))
put('hook.cpp',open(H+'/branches_hook.cpp',encoding='utf-8').read())
print(len(V),'functions')
