#!/usr/bin/env python3
"""pretriage.py - READ-ONLY pre-triage of open fault-sim rows with the local A40 LLM (ask_local.sh).
usage: python pretriage.py calib [N]     calibration on N rows of known verdict (open_triage_1812.tsv, judge text only)
       python pretriage.py run           all open rows -> faultsim_data/triage/llm_pretriage_1219.tsv
Open rows = gate/open_baseline.tsv (newest, worktree gate1095_wt) minus known.tsv. Judge text from open_triage_1812.tsv.
C++ source: body of enter_<ADDR>/l_<addr> (lifted/generated functions) in the worktree src if <=150 lines.
The LLM only gives VERDICT (equal|diff|crash|abi) + one-line reason + conf; class is NOT asked (25% accurate)."""
import os,re,sys,json,random,subprocess,tempfile,collections,concurrent.futures as cf
MOD=r"C:/BSP/Battlestation Pacifics/MOD/"
WT="E:/BSP_wt/gate1095_wt/"
G=WT+"tools/faultsim/gate/"
TR=MOD+"agents/sub/faultsim_data/triage/open_triage_1812.tsv"
OUT=MOD+"agents/sub/faultsim_data/triage/llm_pretriage_1219.tsv"
ASK=MOD+"tools/llm/ask_local.sh"
CACHE=os.path.join(os.path.dirname(os.path.abspath(__file__)),"pretriage_cache.json")
VERD=("equal","diff","crash","abi")
def tsv(p):
    return [l.rstrip("\n").split("\t") for l in open(p,encoding="utf-8",errors="replace") if l.strip() and not l.startswith("#")]
def load_tr():
    return {r[0]:r for r in tsv(TR) if len(r)>=6}
# ---- source index
_idx=None
def src_index():
    global _idx
    if _idx is not None: return _idx
    pc=CACHE+".src"
    if os.path.exists(pc):
        _idx=json.load(open(pc)); return _idx
    rx=re.compile(r"^\s*(?:static\s+)?(?:template\s*<[^>]*>\s*)?[\w:<>\*&]+\s+(?:enter_|l_)([0-9A-Fa-f]{5,8})\s*(?:<[^>]*>)?\s*\(")
    idx={}
    for root,d,fs in os.walk(WT+"src"):
        if "_retired" in root: continue
        for f in fs:
            if f.endswith((".cpp",".h",".inc")):
                p=os.path.join(root,f)
                try: L=open(p,encoding="utf-8",errors="replace").read().split("\n")
                except OSError: continue
                for i,l in enumerate(L):
                    if "(" in l and ("enter_" in l or " l_" in l):
                        m=rx.match(l)
                        if m and not l.rstrip().endswith(";"):
                            idx.setdefault(int(m.group(1),16),[]).append((p,i))
    _idx={str(k):v for k,v in idx.items()}
    json.dump(_idx,open(pc,"w"))
    return _idx
def source(va):
    ent=src_index().get(str(int(va,16)))
    if not ent: return None,"no-src"
    p,i=ent[0]
    L=open(p,encoding="utf-8",errors="replace").read().split("\n")
    depth=0;started=False;j=i
    while j<len(L):
        depth+=L[j].count("{")-L[j].count("}")
        if "{" in L[j]: started=True
        if started and depth<=0: break
        j+=1
    body=L[i:j+1]
    if len(body)>150: return None,"src>150 lines (%d)"%len(body)
    return "\n".join(x[:200] for x in body),os.path.basename(p)
# ---- prompt
PRE="""A fault-simulation judge compares a function of the original game exe against our C++ rewrite (a line-by-line transliteration of the exe asm). The judge feeds both the same random start states and compares results/memory/calls. Verdicts:
- equal: the rewrite behaves like the exe (differences seen are exe-side faults only, or made-up exe-side behaviour; no C++ fault, no result/memory/call mismatch)
- diff: results differ (memory, pool, call or result mismatch: C++ stores/returns/calls something different from the exe)
- crash: the C++ faults/crashes where the exe returns normally
- abi: calling-convention / x87 stack / register mismatch
Note: 'exe faults ...' / 'exe runs too long' / 'exe throws' alone means the exe side failed on a made-up state, which is NOT a C++ bug (equal). 'C++ faults' where the exe returns is crash.
"""
def prompt(name,why,code,extra=""):
    p=PRE+f'Judge text: "{why[:700]}"\nFunction: {name}\n'
    if code: p+="C++ source of the function:\n```cpp\n"+code+"\n```\n"
    p+="Reply in exactly this format, nothing else:\nVERDICT: <equal|diff|crash|abi>\nREASON: <one short line>\nCONF: <high|med|low>"
    return p
def ask(pr):
    with tempfile.NamedTemporaryFile("w",suffix=".txt",delete=False,encoding="utf-8") as f:
        f.write(pr); fn=f.name
    try:
        for _ in range(3):
            r=subprocess.run(["bash",ASK,"-f",fn.replace("\\","/"),"120"],capture_output=True,text=True,timeout=300)
            if r.returncode==0 and r.stdout.strip(): return r.stdout.strip()
        return "ERR "+r.stderr[-200:]
    finally: os.unlink(fn)
def parse(a):
    v=re.search(r"VERDICT:\s*\**\s*(equal|diff|crash|abi)",a,re.I)
    r=re.search(r"REASON:\s*(.*)",a); c=re.search(r"CONF:\s*\**\s*(high|med|low)",a,re.I)
    return (v.group(1).lower() if v else "?"),(r.group(1).strip() if r else a[:100].replace("\n"," ")),(c.group(1).lower() if c else "?")
def calib(n):
    tr=load_tr(); random.seed(5)
    rows=list(tr.values()); sel=[]
    for v,k in (("equal",9),("diff",10),("crash",8),("abi",3)):
        sel+=random.sample([r for r in rows if r[4]==v],min(k,n))
    sel=sel[:n] if n<30 else sel
    def one(r):
        code,_=source(r[0]); return r,parse(ask(prompt(r[1],r[5],code))),code is not None
    with cf.ThreadPoolExecutor(8) as ex: res=list(ex.map(one,sel))
    ok=0;conf=collections.Counter()
    for r,(v,why,c),hc in res:
        ok+=v==r[4]; conf[(r[4],v)]+=1
    print("accuracy %d/%d = %.0f%%  (with source: %d)"%(ok,len(res),100*ok/len(res),sum(h for *_,h in res)))
    for k,c in sorted(conf.items()): print(" gold %-6s pred %-6s %d"%(k+(c,)))
def run():
    tr=load_tr()
    ob=tsv(G+"open_baseline.tsv"); kn={r[0] for r in tsv(G+"known.tsv")}
    rows=[r for r in ob if r[0] not in kn]
    cache=json.load(open(CACHE)) if os.path.exists(CACHE) else {}
    def one(r):
        va=r[0]; t=tr.get(va); name=t[1] if t else "?"
        why=t[5] if t else "(no judge text; judge row verdict %s kind %s)"%(r[1],r[2]) 
        code,sinfo=source(va)
        if va in cache: a=cache[va]
        else: a=ask(prompt(name,why,code)); cache[va]=a
        v,reason,conf=parse(a)
        return dict(va=va,name=name,owner=r[3],base=r[1],cls=t[3] if t else "?",llm=v,reason=reason,conf=conf,src=sinfo,hastext=bool(t))
    with cf.ThreadPoolExecutor(8) as ex: res=list(ex.map(one,rows))
    json.dump(cache,open(CACHE,"w"))
    with open(OUT,"w",encoding="utf-8",newline="\n") as f:
        f.write("# va\tname\towner\tjudge_verdict(open_baseline)\ttriage_class_1812\tllm_verdict\treason\tconf_hint\tgroup\tsrc\n")
        for d in res:
            if not d["hastext"]: grp="NO-TEXT"
            elif d["llm"]=="?": grp="PARSE-FAIL"
            elif d["llm"]=="equal": grp="LIKELY-JUDGE-ARTIFACT"
            elif d["llm"]==d["base"] or (d["base"]=="heap"): grp="LIKELY-REAL-BUG"
            else: grp="REAL-BUG-VERDICT-DIFFERS"
            # hint: agreement with judge verdict + LLM self conf + source available
            hint="%s%s%s"%(d["conf"],"+agree" if d["llm"]==d["base"] else "+disagree","+src" if d["src"].endswith((".cpp",".h")) else "")
            d["grp"]=grp
            f.write("\t".join([d["va"],d["name"],d["owner"],d["base"],d["cls"],d["llm"],d["reason"].replace("\t"," "),hint,grp,d["src"]])+"\n")
    c=collections.Counter(d["grp"] for d in res); print(len(res),"rows",dict(c))
    print(collections.Counter(d["llm"] for d in res))
    print("no src:",sum(d["src"]=="no-src" for d in res))
if __name__=="__main__":
    if sys.argv[1]=="calib": calib(int(sys.argv[2]) if len(sys.argv)>2 else 30)
    else: run()
