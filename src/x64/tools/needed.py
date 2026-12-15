# exe functions the C++ itself asks for by address and that have no C++
import pickle,os,re,collections,bisect
names,cov,U,clo,live,samp,onst,called,hook,body,dataptr=pickle.load(open('../out/cov.pkl','rb'))
G,tak,insn,feat=pickle.load(open('../out/graph.pkl','rb'))
S=sorted(names); NS=set(S)
fn=lambda a:S[bisect.bisect_right(S,a)-1]
SRC=os.path.join(os.environ.get('BSP_SRC32',r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\src32'),'src')
tgt=collections.Counter(); where=collections.defaultdict(set)
for dp,dn,fs in os.walk(SRC):
    if 'host_dx11' in dp or 'entry_x64' in dp or 'logic64' in dp or 'test' in dp: continue
    for f in fs:
        if not f.endswith(('.h','.cpp','.inc')): continue
        s=open(os.path.join(dp,f),errors='replace').read()
        s=re.sub(r'/\*.*?\*/','',s,flags=re.S); s=re.sub(r'//[^\n]*','',s)
        # drop return-site slots and switch cases
        s=re.sub(r'retslot\([^;]*?\);|case 0x\w+:|X32_TICK\(\w+\)','',s)
        m=os.path.relpath(os.path.join(dp,f),SRC).split(os.sep); m=m[1] if m[0]=='modules' else m[0]+'/'+m[1]
        for h in re.findall(r'\b0x0*([4-9a-cA-C][0-9a-fA-F]{5})u?l*\b',s):
            a=int(h,16)
            if a in NS: tgt[a]+=1; where[a].add(m)
need={a for a in tgt if a not in cov}
def closure(roots,blocked,taken):
    seen=set(roots);st=list(roots)
    while st:
        a=st.pop()
        for x in G[a]|(tak[a] if taken else set()):
            if x<S[0]: continue
            f=fn(x)
            if f in seen or f in blocked: continue
            seen.add(f);st.append(f)
    return seen
c1=closure(need,cov,False); c2=closure(need,cov,True)
I=lambda s:sum(insn[a] for a in s)
print('needed directly by C++ source, no C++:',len(need),I(need)); print('closure calls:',len(c1),I(c1),' + address taken:',len(c2),I(c2))
dyn=({a for a in live if a in NS}|set(samp)|set(onst))-cov
print('dynamic evidence uncovered',len(dyn),I(dyn),'of which in c1',len(dyn&c1),'c2',len(dyn&c2))
strong={a for a in NS if a not in cov and (live.get(a,(0,0))[0] or samp[a] or onst[a])}
print('strong dynamic (EIP sample or true return address)',len(strong),I(strong),'in c2',len(strong&c2))
lib={a for a in need if a>=0xBF6000}; 
sizes=collections.Counter(); 
for a in need: sizes['<=5' if insn[a]<=5 else '<=20' if insn[a]<=20 else '<=100' if insn[a]<=100 else '>100']+=1
print('size of needed',sizes)
fam=collections.Counter(); fi=collections.Counter()
def family(a):
    n=names[a]
    if a>=0xBF6000 and a<0xC4A000: return 'CRT band BF6000+'
    for k,p in (('Lua core',r'(?i)^(BSP_)?(lua[a-zA-Z]{0,2}_|lua[CDFGHKMOPSTUVXZ]_|Lua51|LuaC|LuaD|LuaH|LuaV)'),('unwind',r'^(Unwind|Catch)@'),('zlib',r'(?i)zlib|inflate|deflate|adler|crc32'),('D3DX',r'(?i)d3dx'),('Bink',r'(?i)bink'),('STL',r'^(BSP_)?(STL_|std)'),('Lib',r'LIB|unmatched'),('import thunk',r'(?i)thunk')):
        if re.search(p,n): return k
    return 'game'
for a in c1: fam[family(a)]+=1; fi[family(a)]+=insn[a]
print('closure by family',[(k,v,fi[k]) for k,v in fam.most_common()])
print('need by family',collections.Counter(family(a) for a in need).most_common())
print('strong by family',collections.Counter(family(a) for a in strong).most_common())
mod=collections.Counter()
for a in need:
    for m in where[a]: mod[m]+=1
print(mod.most_common(40))
print('\n'.join('%08X %-70s n=%d refs=%d'%(a,names[a][:70],insn[a],tgt[a]) for a in sorted(need,key=lambda a:-tgt[a])[:60]))
print('--- by 64K'); h=collections.Counter(a>>16 for a in strong); print(' '.join('%02X:%d'%k for k in sorted(h.items())))
pickle.dump((need,c1,c2,strong),open('../out/need.pkl','wb'))
with open('../out/needed.tsv','w') as f:
    f.write('va\tname\tinsns\trefs_in_cpp\tneeded_by_cpp\tstrong_dynamic\tsampled_0912\tfamily\tmodules\n')
    for a in sorted(c1|dyn): f.write('%08X\t%s\t%d\t%d\t%d\t%d\t%d\t%s\t%s\n'%(a,names[a],insn[a],tgt[a],a in need,a in strong,a in live,family(a),','.join(sorted(where[a])[:6])))
