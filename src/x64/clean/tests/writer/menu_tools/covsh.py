# classes of my hand-written functions: good = equal and >= 80 % of the branch sides (best of both runs, or tested by my own worlds)
import re,json,collections
P='C:/Users/ngqua/AppData/Local/Temp/claude/s/815193330760/scratchpad/'; T='C:/BSP/Battlestation Pacifics/MOD/agents/sub/menu64/clean/tests/writer/'
def rd(f): return {l.split('\t')[0][2:]:l.rstrip('\n').split('\t') for l in open(P+f,encoding='utf8') if l.count('\t')>=5}
a,b=rd('cov.tsv'),rd('covc.tsv'); h=set()
for f in ('menu_test','menu_frame_test','menu_markers_test','menu_drawing_test','menu_text_test','menu_shapes_test'):
    t=open(T+f+'.cpp',encoding='utf8').read(); t=re.sub(r'replaced\[\] = \{.*?\};\n','',t,flags=re.S); h|=set(re.findall(r'0x([0-9A-F]{6})',t))
C=collections.defaultdict(list)
for v in sorted(a):
    best=0; ok=False
    for x in (a[v],b.get(v)):
        if not x or x[3]!='equal': continue
        ok=True; m=re.search(r'\|branches (\d+)/(\d+)',x[5]); best=max(best,(int(m[1])/int(m[2]) if int(m[2]) else 1) if m else 0)
    k='own test' if v in h else 'diff' if a[v][3] not in('equal','nocase') else 'good' if ok and best>=.8 else 'weak' if ok else 'untested'
    C[k].append((v,a[v][1],a[v][2],'%.0f%%'%(100*best)))
print({k:len(x) for k,x in C.items()})
json.dump({k:x for k,x in C.items()},open(P+'classes.json','w'))
for k in('weak','untested','diff'): print(k,' '.join(x[0]+':'+x[2]+(':'+x[3] if k=='weak' else '') for x in C[k]))
