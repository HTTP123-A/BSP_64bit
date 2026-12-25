# final.py CENSUS_TSV CALLS.txt... - RETIRE_GUEST.md tables: per origin and subsystem, runs weighted equally (needs hot.py's CENSUS_TSV.sub.json).
import csv,collections,sys,json,re
SP=sys.argv[1]; runs=sys.argv[2:]
rows={x["addr"]:x for x in csv.DictReader(open(SP,encoding='utf8'),delimiter='\t')}
sub=json.load(open(SP+".sub.json"))
def grp(x):
    st=x['status']
    if st=='lifted_runs': return 'lifted'
    if st=='guest_off': return 'hand'
    return x['owner_kind'] if st=='own_on' else st
per=[]; union=collections.Counter()
for r in runs:
    c=collections.Counter()
    for l in open(r):
        a,k=l.split(); c[a]+=int(k)
    per.append(c)
    T=max(1,sum(c.values()))
    for a,k in c.items(): union[a]+=k/T   # each run weighted equally
calls=union
G=collections.Counter(); W=collections.Counter(); N=collections.Counter(); S=collections.Counter(); SL=collections.Counter()
SS=collections.defaultdict(collections.Counter)
for a,x in rows.items():
    g=grp(x); S[g]+=1; SL[g]+=int(x['lifted_lines']); s=sub.get(a,'unassigned')
    SS[s][g+'_static']+=1; SS[s][g+'_lines']+=int(x['lifted_lines'])
    k=calls.get(a,0)
    if k>0:
        G[g]+=k; W[g]+=k*max(1,int(x['lifted_lines'])); N[g]+=1
        SS[s][g+'_run']+=1; SS[s][g+'_work']+=k*max(1,int(x['lifted_lines']))
TG=sum(G.values()); TW=sum(W.values())
print('group static_fns lifted_lines executed_fns calls% work%')
for g in sorted(S): print(g,S[g],SL[g],N[g],'%.1f'%(100*G[g]/TG),'%.1f'%(100*W[g]/TW))
print('\nsubsystem: lifted static/lines/run/work% | machine static/run | hand+registers+offsets run | total work% of subsystem')
out=[]
for s,v in SS.items():
    tot=sum(v[g+'_work'] for g in('lifted','machine','hand','registers','offsets','unplaced'))
    out.append((v['lifted_work'],s,v['lifted_static'],v['lifted_lines'],v['lifted_run'],100*v['lifted_work']/TW,v['machine_static'],v['machine_lines'],v['machine_run'],v['hand_run']+v['registers_run']+v['offsets_run'],100*tot/TW, 100*v['lifted_work']/tot if tot else 0))
for o in sorted(out,reverse=True): print('%-17s %6d %7d %5d %5.1f%% | %6d %8d %5d | %5d | %5.1f%% (lifted %4.1f%% of it)'%o[1:])
