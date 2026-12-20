import json,time,urllib.request,concurrent.futures as cf,sys
T=json.load(open("tasks.json"))
def ask(t):
    d=json.dumps({"model":"qwen3-coder","messages":[{"role":"user","content":t["prompt"]}],"temperature":0,"max_tokens":200}).encode()
    t0=time.time()
    r=json.load(urllib.request.urlopen(urllib.request.Request("http://127.0.0.1:8765/v1/chat/completions",d,{"Content-Type":"application/json"}),timeout=600))
    dt=time.time()-t0
    return t,r["choices"][0]["message"]["content"].strip(),dt,r["usage"]
def ok(t,a):
    al=a.lower()
    if t["kind"]=="verdict": return al.strip(" .`'\"")==t["answer"]
    if t["kind"]=="class": return t["answer"].lower() in al
    if t["kind"]=="gate": return all(x.lower() in al for x in t["answer"])
    return any(x.lower() in al for x in t["answer"])
mode=sys.argv[1] if len(sys.argv)>1 else "par"
res=[]
t0=time.time()
if mode=="seq": res=[ask(t) for t in T]
else:
    with cf.ThreadPoolExecutor(8) as ex: res=list(ex.map(ask,T))
wall=time.time()-t0
by={}
for t,a,dt,u in res:
    by.setdefault(t["kind"],[]).append(ok(t,a))
out=[dict(id=t["id"],kind=t["kind"],gold=t["answer"],ans=a,ok=ok(t,a),sec=round(dt,2),pt=u["prompt_tokens"],ct=u["completion_tokens"]) for t,a,dt,u in res]
json.dump(out,open("eval_%s.json"%mode,"w"),indent=1)
for k,v in by.items(): print(k,sum(v),"/",len(v))
print("wall",round(wall,1),"s total completion tokens",sum(o["ct"] for o in out),"prompt tokens",sum(o["pt"] for o in out))
