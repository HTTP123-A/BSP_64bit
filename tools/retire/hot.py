# hot.py CENSUS_TSV OUT CALLS.txt... (OUT = the folder with gen/) - RETIRE_GUEST.md measurement 2: boot\calls.txt of count flights (count_calls.txt = '*' + every address of g_table.cpp)
# -> executed functions and calls x lifted lines per origin and subsystem; fills 'unassigned' subsystems from the lifted callers; writes CENSUS_TSV.sub.json.
import csv,collections,sys,re,glob,json
C,R=sys.argv[1],sys.argv[2]; runs=sys.argv[3:]
rows={x['addr']:x for x in csv.DictReader(open(C,encoding='utf8'),delimiter='\t')}
# call graph from out/gen for subsystem propagation
FN=re.compile(r'^void f_([0-9A-F]{8})\(Cpu& c\) \{'); S=re.compile(r'\bs_([0-9A-F]{8})\b')
callers=collections.defaultdict(set)
for p in glob.glob(R+'/gen/g_*.cpp'):
    if p.endswith(('g_table.cpp',)): continue
    cur=None
    for l in open(p,encoding='utf-8',errors='replace'):
        m=FN.match(l)
        if m: cur=m[1]; continue
        if cur and 's_' in l:
            for t in S.findall(l):
                if t!=cur: callers[t].add(cur)
sub={a:x['subsystem'] for a,x in rows.items()}
for it in range(6):
    ch=0
    for a,s in list(sub.items()):
        if s!='unassigned': continue
        v=collections.Counter(sub.get(c,'unassigned') for c in callers.get(a,()))
        v.pop('unassigned',None)
        if v: sub[a]=min(v,key=lambda k:(-v[k],k))+'*'; ch+=1   # a tie goes by name: callers is a set, its order changes from run to run
    for a in sub: sub[a]=sub[a].rstrip('*')
    if not ch: break
calls=collections.Counter()
for f in runs:
    for l in open(f):
        p=l.split()
        if len(p)==2: calls[p[0]]+=int(p[1])
def cat(a):
    x=rows.get(a)
    if not x: return 'unknown'
    st=x['status']
    if st=='lifted_runs': return 'lifted'
    if st in('own_on','guest_off'): return x['owner_kind']
    return st
agg=collections.Counter(); n=collections.Counter(); w=collections.Counter()
bysub=collections.defaultdict(collections.Counter)
for a,k in calls.items():
    if not k: continue
    c=cat(a); L=int(rows[a]['lifted_lines']) if a in rows else 0
    agg[c]+=k; n[c]+=1; w[c]+=k*max(L,1)
    bysub[sub.get(a,'unassigned')][c+'_fns']+=1; bysub[sub.get(a,'unassigned')][c+'_calls']+=k; bysub[sub.get(a,'unassigned')][c+'_work']+=k*max(L,1)
T=sum(agg.values()); TW=sum(w.values())
print('runs',runs)
for c in sorted(agg,key=lambda c:-agg[c]): print('%-18s executed fns %6d calls %13d (%5.1f%%) work(calls*lifted lines) %5.1f%%'%(c,n[c],agg[c],100*agg[c]/T,100*w[c]/TW))
print('\nper subsystem (executed lifted fns / calls share of all calls / lifted work share):')
out=[]
for s,v in bysub.items():
    out.append((v['lifted_work'],s,v['lifted_fns'],v['lifted_calls'],sum(n for k,n in v.items() if k.endswith('_fns') and k!='lifted_fns'),v['hand_calls']+v['registers_calls'],v['machine_calls']+v['offsets_calls']))
for wk,s,lf,lc,of,hc,mc in sorted(out,reverse=True): print('%-18s lifted fns run %5d calls %12d work %5.1f%% | own fns run %5d hand calls %12d machine+offset C++ calls %12d'%(s,lf,lc,100*wk/TW,of,hc,mc))
hot=sorted(((k*max(int(rows[a]['lifted_lines']),1),a,k) for a,k in calls.items() if k and cat(a)=='lifted'),reverse=True)[:40]
print('\nhottest lifted (calls*lines):')
for wk,a,k in hot: print(a,k,rows[a]['lifted_lines'],sub.get(a),rows[a]['name'][:70])
json.dump({a:sub[a] for a in sub},open(C+'.sub.json','w'))
