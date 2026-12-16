"""symb.py JUDGE FILE : replace every hex word 7xxxxxxx (judge text) in FILE by function+offset (nm of the judge, demangled)."""
import sys,re,subprocess,bisect
S=[];N=[]
for l in subprocess.run(['nm','-n','-C',sys.argv[1]],capture_output=True,text=True).stdout.splitlines():
    p=l.split(' ',2)
    if len(p)==3 and p[0] and p[1] in 'tTwW': S.append(int(p[0],16)); N.append(p[2])
def f(m):
    a=int(m[0],16); i=bisect.bisect_right(S,a)-1
    return '%s[%s+%x]'%(m[0],N[i][:90],a-S[i]) if i>=0 and 0x70000000<=a<0x7F000000 else m[0]
for l in open(sys.argv[2]): print(re.sub(r'\b7[0-9a-f]{7}\b',f,l.rstrip('\n')))
