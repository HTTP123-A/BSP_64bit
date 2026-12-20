import json,random,csv
M=r"C:/BSP/Battlestation Pacifics/MOD/agents/sub/"
rows=[l.rstrip("\n").split("\t") for l in open(M+"faultsim_data/triage/open_triage_1812.tsv",encoding="utf-8") if not l.startswith("#")]
rows=[r for r in rows if len(r)>=6]
random.seed(1219)
sel=[]
for v,n in (("crash",6),("abi",3),("equal",5),("diff",6)):
    c=[r for r in rows if r[4]==v]; sel+=random.sample(c,n)
random.shuffle(sel)
tasks=[]
for r in sel:
    why=r[5][:600]
    tasks.append(dict(id="verdict_"+r[0],kind="verdict",answer=r[4],prompt=
f"""A fault-simulation judge compares a function of the original game exe against our C++ rewrite. Each row ends with a verdict:
- equal: the rewrite behaves like the exe (differences seen are exe-side faults only)
- diff: results differ (memory, pool, call or result mismatch)
- crash: the C++ faults/crashes where the exe returns normally
- abi: calling-convention / x87 stack / register mismatch
Judge text: "{why}"
Function: {r[1]}
Answer with exactly one word: equal, diff, crash or abi."""))
    tasks.append(dict(id="class_"+r[0],kind="class",answer=r[3],prompt=
f"""A fault-simulation judge compares a function of the original game exe against our C++ rewrite. Classes: FIXED, REAL-MEMORY, REAL-POOL, REAL-RESULT, MODEL-CALL, MODEL-WILD, MODEL-LOCAL, OTHER.
Hints: REAL-* = a real difference in memory/pool/result; MODEL-* = the simulator's model of the exe was wrong (wild pointer, bad call model, local); FIXED = already fixed/equal.
Verdict: {r[4]}
Judge text: "{why}"
Function: {r[1]}
Answer with exactly one class name from the list."""))
g=open(M+"g2_status.txt",encoding="utf-8",errors="replace").read().split("\n")
blk="\n".join(g[165:171])
qs=[("Which train name was used for the B10.18 g6 gate, and what time did it PASS?","B18g6e","09:03"),
("What was the boot hash of the B10.18 g6 gate train?","88f60880",None),
("Which commit fixed the renderer hang after device loss (g_gone cleared after new thread started)?","d3077376",None),
("What was the result of the msl_groups test B18msl and where did it crash?","FAIL","nextType"),
("What was the picker test result and which main commit includes profile_fix2?","29/0","93c35e8")]
for i,(q,a,b) in enumerate(qs):
    tasks.append(dict(id=f"gate_q{i+1}",kind="gate",answer=[a]+([b] if b else []),prompt=f"Status block:\n{blk}\n\nQuestion: {q}\nAnswer in one short sentence."))
bugs=[("""int sum_pos(const int* a, int n){ int s=0; for(int i=0;i<=n;i++){ if(a[i]>0) s+=a[i]; } return s; }""",["<=","off-by-one","out of bounds","i<n","i < n"]),
("""struct Node{int v; Node* next;};
void drop_all(Node* h){ while(h){ delete h; h = h->next; } }""",["use-after-free","after delete","freed","use after"]),
("""bool has_room(unsigned used, unsigned cap, int want){ return used + want <= cap; }
// called with want = -5 when releasing""",["signed","unsigned","conver","negative","wrap"])]
for i,(c,k) in enumerate(bugs):
    tasks.append(dict(id=f"bug_{i+1}",kind="bug",answer=k,prompt=f"There is exactly one bug in this C++ code. Name the bug in at most two sentences.\n```cpp\n{c}\n```"))
json.dump(tasks,open("tasks.json","w"),indent=1)
print(len(tasks))
