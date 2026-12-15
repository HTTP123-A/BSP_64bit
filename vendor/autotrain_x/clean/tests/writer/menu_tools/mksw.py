# mksw.py: classes.json + slow.tsv -> clean/own/menu/switches.tsv
import json,collections,re
P='C:/Users/ngqua/AppData/Local/Temp/claude/s/815193330760/scratchpad/'; C=json.load(open(P+'classes.json')); slow={}
for l in open(P+'slow.tsv',encoding='utf8'):
    f=l.rstrip('\n').split('\t')
    if len(f)>5: slow[f[0][2:]]=f
for x in list(C['diff']):
    f=slow.get(x[0])
    if not f: continue
    m=re.search(r'\|branches (\d+)/(\d+)',f[5]); q=(int(m[1])/int(m[2]) if int(m[2]) else 1) if m else 0
    k={'equal':'good' if q>=.8 else 'weak','nocase':'untested','timeout':'slow'}.get(f[3],'diff'); C['diff'].remove(x); C.setdefault(k,[]).append([x[0],x[1],x[2],'%.0f%%'%(100*q)])
print({k:len(v) for k,v in C.items()}); mods=collections.Counter(x[1] for k in C for x in C[k]); on=collections.Counter(x[1] for k in('good','own test') for x in C[k])
L=['# menu, hand-written. on = equal to the exe with at least 80 % of the branch sides reached (judged again 15 Dec: whole numbers and pointers must be the same to the bit), or tested with worlds made in clean/tests/writer/menu_*_test.cpp (branch sides not counted there)']
for m in sorted(mods): L.append('%s\t%s\t%d of %d functions tested that way, the others are off below'%(m,'on' if on[m] else 'off',on[m],mods[m]))
why={'weak':'equal, but only %s of the branch sides reached','untested':'no made-up input returned','diff':'differs in some made-up cases, most of them impossible objects; not decided','slow':'not judged with the exact comparison: the test takes too long'}
for k in why:
    for v,m,n,p in sorted(C.get(k,[])): L.append('00%s\toff\t%s: %s'%(v,n,why[k]%p if '%s' in why[k] else why[k]))
open('C:/BSP/Battlestation Pacifics/MOD/agents/sub/menu64/clean/own/menu/switches.tsv','w',encoding='utf8',newline='\n').write('\n'.join(L)+'\n')
