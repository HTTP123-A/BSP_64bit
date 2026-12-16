r"""together.py TREE [--rows ROWS.tsv] [--out FOLDER] [--name NAME] [--jobs N]: runs functions of ours together on recorded battles, for a whole tree. Runs on the Ubuntu build box ("big", host in your local ssh config), nothing runs on this PC.
  TREE        folder with clean\ (for example agents\sub\autotrain_wt), only read
  --rows      rows.tsv of a train (address, switch, name, on): functions that are not in it or have on = 0 stay the exe's
  --out       default obj\shadow\together: together.tsv (address, switch, name, chains in which it was named, size of the group, where, what differs, reason if known), together_new.txt (addresses, one a line, named in a chain that begins with a call recorded in a battle, not in intended.tsv). 'made-up' in the column chains = named only in chains that begin with a call made up on real objects: a hint, no verdict
exit code 0 = nothing new, 1 = together_new.txt names functions, 2 = the tool itself failed (compile, link, connection)
intended.tsv (address, sort, reason): what differs on purpose or only because of the old recordings; sort = intended / recording / open. "open" lines are printed, but are not new."""
import sys,os,tarfile,subprocess,collections,time
sys.stdout.reconfigure(errors='replace')
H=os.path.dirname(os.path.abspath(__file__)); G=os.path.abspath(H+'/../..'); M=os.path.abspath(G+'/../../..'); a=sys.argv[1:]
if not a or a[0][:2]=='--': sys.exit(__doc__)
o=dict(rows='',out=G+'/obj/shadow/together',name='',jobs='4'); tree=os.path.abspath(a[0]); [o.__setitem__(a[i][2:],a[i+1]) for i in range(1,len(a),2)]
N=o['name'] or os.path.basename(os.path.dirname(os.path.abspath(o['rows']))) if o['rows'] or o['name'] else 'tree'; W=o['out']; os.makedirs(W,exist_ok=True); t0=time.time()
C=tree+'/clean'; tg=W+'/'+N+'.tgz'
with tarfile.open(tg,'w:gz',compresslevel=3) as t:
    for d,D,F in os.walk(C):
        if d==C: D[:]=[x for x in D if x not in('obj','tests','tables','changes')]
        for f in F:
            if f.endswith(('.h','.cpp','.inc','.hpp','.c')) or f=='modules.json': t.add(os.path.join(d,f),'clean/'+os.path.relpath(os.path.join(d,f),C).replace('\\','/'))
KN={}
for l in open(H+'/linux/intended.tsv',encoding='utf8'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2 and p[0][0]!='#': KN[p[0].upper()]=p[1:]
off={v for v,k in KN.items() if k[0] in('intended','recording')}; rows={}
if o['rows']:
    for l in open(o['rows'],encoding='utf8'):
        p=l.rstrip('\n').split('\t')
        if len(p)>3: rows[p[0].upper()]=p
open(W+'/'+N+'.off','w',newline='\n').write('\n'.join(sorted(off))+'\n')
open(W+'/'+N+'.on','w',newline='\n').write(''.join(v+'\n' for v,p in rows.items() if p[3].strip()!='0'))
bash=r'C:\Program Files\Git\bin\bash.exe'; run=lambda *x:subprocess.run([bash,M.replace('\\','/')+'/tools/autotest/ub.sh',*x],capture_output=True,text=True,encoding='utf8',errors='replace',stdin=subprocess.DEVNULL,creationflags=0x08000000)
f=[x.replace('\\','/') for x in(tg,W+'/'+N+'.off',W+'/'+N+'.on',H+'/linux/together.sh',H+'/linux/readers.tsv',H+'/linux/real.cpp')]; r=run('big','shadow','(nohup bash together.sh %s %s > together_%s.log 2>&1 < /dev/null &); echo started'%(N,o['jobs'],N),*f)
if 'started' not in r.stdout: print('TOOL',r.stdout[-500:],r.stderr[-500:]); sys.exit(2)
while 1:
    time.sleep(20); r=run('big','shadow','tail -n 12 together_%s.log'%N)
    if 'TOGETHER DONE' in r.stdout or 'TOOL' in r.stdout: break
    if time.time()-t0>5400: print('TOOL: no end after 90 minutes'); sys.exit(2)
print(r.stdout)
if 'TOOL' in r.stdout: sys.exit(2)
T=run('big','shadow','cat tg_%s.[1-8] | grep -E "^(FOUND|DIED)"; echo =TOPS; cat tg_%s.9 | grep ^FOUND; echo =SETS; cut -f1-9 %s.sets'%(N,N,N)).stdout; fnd,_,sets=T.partition('=SETS\n'); made=False; Q={}; S=[l.split('\t') for l in sets.splitlines() if l]
for l in fnd.splitlines():
    p=l.split('\t')
    if l=='=TOPS': made=True; continue
    if p[0]=='DIED': Q.setdefault('DIED '+p[1],[0,1,p[1],'the test program died: '+' '.join(p[3:])]); continue
    if len(p)<8: continue
    k=p[4]; k=k.split(' ')[0] if p[3]=='1' else k; q=Q.setdefault(k,[0,int(p[3]),p[1]+' '+p[2],p[7]]); q[0]+=1; q.append(not made)
new=[]
with open(W+'/together.tsv','w',encoding='utf8') as z:
    z.write('address\tswitch\tname\tchains\tgroup\twhere\tdifference\tknown\n')
    for k,q in sorted(Q.items(),key=lambda x:-x[1][0]):
        row=rows.get(k,['','','','']); kn=KN.get(k) or (('intended','the block of statistics is left out') if 'no_online' in q[3] else None); sure=any(q[4:]); z.write('\t'.join([k,row[1],row[2],str(q[0])+('' if sure else ' made-up'),str(q[1]),q[2],q[3],' '.join(kn) if kn else ''])+'\n')
        if sure and not kn and q[1]==1 and len(k)==8: new.append(k)
open(W+'/together_new.txt','w').write(''.join(v+'\n' for v in sorted(new))); n=lambda i:sum(int(s[i]) for s in S if len(s)>8)
print('%s: %d chains, %d sets equal, %d equal but for rounding, %d differ, %d calls not usable; %d functions named, %d of them new -> %s; %.0f min'%(N,len(S),n(4),n(5),n(6),n(7),len(Q),len(new),W+'/together_new.txt',(time.time()-t0)/60)); sys.exit(1 if new else 0)
