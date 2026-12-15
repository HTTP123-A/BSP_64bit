# rare.py - virtual calls whose count is unusual for their slot, measured with the certain call places of the exe (sites.py)
import pickle,collections,re,os,sys
os.chdir(os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..')); D=collections.defaultdict(collections.Counter)
for k in(0,1):
    for s,c in pickle.load(open('obj/argc_sites%d.pkl'%k,'rb')).items(): D[s].update(c)
sec=None; n=0
for l in open('obj/argm.txt',errors='replace'):
    if l.startswith('====='): sec=l.split()[1]; continue
    m=re.match(r'(\S+?):(\d+) (\w+) (\S*) slot (\w+) words (\d+) ',l)
    if not m: continue
    s=int(m.group(5),16); w=int(m.group(6)); c=D.get(s)
    if not c: continue
    t=sum(c.values()); p=c[4*w]/t
    if p<(0.12 if s>=0x40 else 0.03) and t>=3: n+=1; print(sec,re.sub(r' \[.*','',l)[:120].strip(),'| exe',dict(c.most_common(4)),'|',l.rsplit(' | ',1)[-1].strip()[:140])
print(n)
