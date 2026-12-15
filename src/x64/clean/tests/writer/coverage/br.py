# br.py VA..: the translated function with branch numbers; marks sides not reached. N=lines before each missing branch
import sys,re,os
sys.path.insert(0,r'C:/Users/ngqua/AppData/Local/Temp/claude/s/815193330760/scratchpad/rnd'); import cov_core as K
hit={}
for l in open('cov.txt'):
    m=re.match(r'([0-9A-F]{8}) ([01]+)$',l.strip())
    if m: v=int(m[1],16); o=hit.get(v,'0'*len(m[2])); hit[v]=''.join('1' if '1' in x else '0' for x in zip(o,m[2]))
D=K.index(); N=int(os.environ.get('N','7'))
for a in sys.argv[1:]:
    v=int(a,16); f,o,z=D[v]; fh=open(K.GEN+'/'+f,'rb'); fh.seek(o); t=fh.read(z).decode('latin1').replace('\r','').split('\n'); h=hit[v]; n=0; last=-1
    print('=====',a)
    for i,l in enumerate(t):
        if re.search(r'\bif \((.*)\) goto',l):
            s=h[2*n]+h[2*n+1]
            if s!='11':
                for j in range(max(last+1,i-N),i): print('   ',t[j].strip()[:150])
                print('##%d %s  %s'%(n,{'00':'NEVER','01':'never false','10':'never true'}[s],l.strip()[:120])); last=i
            n+=1
