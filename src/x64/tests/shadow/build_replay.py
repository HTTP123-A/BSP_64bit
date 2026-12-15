# build_replay.py [cov] : obj/shadow/replay.exe = the oracle of fn_tools/ora (read only) with B4's own objects (RT/clean.lib) and replay.cpp. cov: the exe functions that ran are also built with branch counters (FUNCS = functions.tsv files)
import shutil,sys,os,subprocess,re,glob,time
H=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(H); sys.path.insert(0,'boot'); import run_lock; RT=os.environ.get('RT','obj/train3_rt'); O=os.path.abspath(os.environ.get('ORA','obj/shadow/ora')); B='obj/shadow/b'; os.makedirs(B+'/cov',exist_ok=True)
env=dict(l.rstrip('\n').split('=',1) for l in open('proto/env64.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';'); tool=lambda n: next(p+'\\'+n for p in P if os.path.exists(p+'\\'+n))
def go(*a):
    r=subprocess.run([tool(a[0]),'/nologo',*a[1:]],env=env,capture_output=True,text=True,errors='replace',creationflags=0x08004000)
    if r.returncode: print('\n'.join([l for l in r.stdout.split('\n') if 'error' in l or 'unresolved' in l][:40])); sys.exit(1)
def rep(s,a,b,n=None): assert (s.count(a)==n if n else s.count(a)),(a,s.count(a)); return s.replace(a,b)
s=open(O+'/cmp.cpp',encoding='utf8').read(); s=rep(s,'>= STACK && a < STACK + STACKN','>= g_slo && a < g_slo + 0x100000'); s=rep(s,'>= STACK &&','>= g_slo &&'); s=rep(s,'#include "int.h"','#include "int.h"\nnamespace ori { u32 g_slo = STACK; bool g_newmem = false; static std::set<u32> g_skip; }',1)
s=rep(s,'const bool com = v && !y.ecx && y.n &&','const bool com = v && y.n &&',1)
s=rep(s,'if (q >= g_slo && q < g_entry + 4 + args) continue;','if (q >= g_slo && q < g_entry + 4 + args) continue; if (g_skip.count(q)) continue; if (q >= BSS_END && q < 0x1270000) continue; if (!g_newmem && q >= HEAP && q < HEAP + HEAPN) continue; if (x - HEAP < HEAPN && y - HEAP < HEAPN && (!g_newmem || q == HEAP)) continue;',1)
s=rep(s,'if (std::fabs((double)u - v) <= tol *','if (std::fabs((double)u - v) <= 1e-5 || std::fabs((double)u - v) <= tol *',1)
open(B+'/ora_cmp.cpp','w',encoding='utf8').write(s)
s=open(O+'/rt.cpp',encoding='utf8').read()
s=rep(s,'void ext(Cpu& c, u32 t) {\n','''bool host_answer(Cpu& c, u32 t, const std::string& name);
static const std::string& cased(const std::string& n) { static std::map<std::string, std::string> m; auto& o = m[n]; if (o.empty()) { const size_t k = n.find('!'); const std::string b = k == n.npos ? n : n.substr(k + 1); o = b; for (auto& s : x32::g_stub) if (s.first.size() == b.size() && !_stricmp(s.first.c_str(), b.c_str())) o = s.first; } return o; }
void ext(Cpu& c, u32 t) {
    if (x32::g_stub0 && t - x32::g_stub0 < 8 * x32::g_stubn.size()) { const std::string& n = x32::g_stubn[(t - x32::g_stub0) / 8]; if (import(c, cased(n)) || host_answer(c, t, n)) return; g_note = "host " + n; stop(WILD); }   // a function of the host (Direct3D, sound, imports) as the recorded run knew it
''',1)
s=rep(s,'namespace x32 {','namespace x32 {\nextern const Entry more_table[]; u32 g_stub0 = 0; std::vector<std::string> g_stubn;',1) if s.count('namespace x32 {')==1 else s.replace('namespace x32 {','namespace x32 {\nextern const Entry more_table[]; u32 g_stub0 = 0; std::vector<std::string> g_stubn;',1)
s=rep(s,'if (import(c, n)) return; g_note = "import " + n;','if (import(c, n) || host_answer(c, t, n)) return; g_note = "import " + n;',1)
s=rep(s,'extern const Entry exe_table[]','extern const Entry exe_table[]',1) if 'extern const Entry exe_table[]' in s else s
s=rep(s,'    m32(TEB + 0x8010) = 0xFFFF;','    for (const Entry* e = x32::more_table; e->va; ++e) if (e->va < T1) x32::g_dir[e->va - T0] = e->fn; else x32::g_far[e->va] = e->fn;\n    m32(TEB + 0x8010) = 0xFFFF;',1)
s=rep(s,'if (n == "HeapFree") return ret(1, 3);','if (n == "HeapFree") { heap_free(a(2)); return ret(1, 3); }',1); s=rep(s,'static bool import(Cpu& c,','void heap_free(u32 p);\nstatic bool import(Cpu& c,',1)
s=rep(s,'    if (!g_running || !(av ||','    if (av && g_trace && r->ExceptionInformation[0] <= 1 && r->ExceptionInformation[1] >> 32 == 0) { const u32 q = (u32)r->ExceptionInformation[1]; if (g_state[q >> 12] && !g_open[q >> 12]) { g_open[q >> 12] = 1; g_read.push_back(q & ~4095u); prot(q & ~4095u, 4096, g_state[q >> 12] == 2); return EXCEPTION_CONTINUE_EXECUTION; } }\n    if (!g_running || !(av ||',1)
s=rep(s,'void touch(u32 a, u32 n)','static bool g_trace = false; static std::vector<u8> g_open; std::vector<u32> g_read;\nvoid touch(u32 a, u32 n)',1)
i=s.rindex('}'); s=s[:i]+'''void set_base(u32 a, const u8* d) { if (a >= 0x400000u && a < DATA) return; if (a < 0x10A0000u && a >= DATA) { static const u32 keep[] = {0x109DE38, 0x109DE3C, 0x109DE40, 0x109E1BC, 0x109DD84, 0x109DD90, 0xE15B00, 0xE15AFC, 0x109EEA0, 0x109EEA4}; u32 old[10]; u8 cs[288]; for (int i = 0; i < 10; ++i) old[i] = m32(keep[i]); memcpy(cs, P(0xE16478), 288); prot(a, 4096, true); prot(0xE15000, 0x2000, true); prot(0x109D000, 0x2000, true); memcpy(P(a), d, 4096); for (int i = 0; i < 10; ++i) m32(keep[i]) = old[i]; memcpy(P(0xE16478), cs, 288); prot(a, 4096, false); prot(0xE15000, 0x2000, false); prot(0x109D000, 0x2000, false); return; }
    if (!g_state[a >> 12]) { if (a < 0x10000000u || !map(a & ~0xFFFFu, 65536)) return; for (u32 i = 0; i < 16; ++i) g_state[((a & ~0xFFFFu) >> 12) + i] = 1; g_track.push_back({a & ~0xFFFFu, 65536}); prot(a & ~0xFFFFu, 65536, false); } prot(a, 4096, true); memcpy(P(a), d, 4096); prot(a, 4096, false); }   // only after cool()
void tracing(bool on) { static std::vector<std::pair<u32, u32>> J; std::vector<std::pair<u32, u32>> t = g_track; std::sort(t.begin(), t.end()); J.clear(); for (auto& x : t) if (!J.empty() && J.back().first + J.back().second == x.first) J.back().second += x.second; else J.push_back(x);
    g_open.assign(1 << 20, 0); for (auto& x : J) { DWORD o; VirtualProtect(P(x.first), x.second, on ? PAGE_NOACCESS : PAGE_READONLY, &o); } if (!on) for (auto& h : g_hot) prot(h.va, 4096, true); g_trace = on; }
'''+s[i:]
i=s.rindex('}'); s=s[:i]+'''// the memory written by rec_rt.cpp: like load_dump, but read piece by piece, and pages of zeros stay untouched (no RAM)
bool load_memory(const char* fn, std::string& err) {
    FILE* f = fopen(fn, "rb"); if (!f) { err = "memory not found"; return false; } cool(); thaw(); u32 hd[11]; fread(hd, 44, 1, f); u32 n; fread(&n, 4, 1, f); struct L { u32 a, hi, n, o; }; std::vector<L> l(n); fread(l.data(), 16, n, f); u64 taken = 0, lost = 0; static u8 b[65536], z[4096];
    const u32 keep[] = {0x109DE38, 0x109DE3C, 0x109DE40, 0x109E1BC, 0x109DD84, 0x109DD90, 0xE15B00, 0xE15AFC, 0x109EEA0, 0x109EEA4}; u32 old[10]; for (int i = 0; i < 10; ++i) old[i] = m32(keep[i]); std::vector<u8> cs(8 * 36); memcpy(cs.data(), P(0xE16478), cs.size());
    for (auto& r : l) { _fseeki64(f, r.o, SEEK_SET); for (u64 q = r.a; q < (u64)r.a + r.n;) { const u32 k = (u32)std::min<u64>((u64)r.a + r.n - q, 65536 - (q & 65535)), g = (u32)q & ~0xFFFFu; if (fread(b, 1, k, f) != k) { err = "memory cut short"; return false; }
        if (!g_state[g >> 12] && (g >= 0x10000000u || (g >= 0x1270000 && g < 0x6000000)) && map(g, 65536)) { for (u32 i = 0; i < 16; ++i) g_state[(g >> 12) + i] = 1; g_track.push_back({g, 65536}); }
        if (g_state[g >> 12] && (g < 0x6000000 || g >= 0x10000000u)) { for (u32 i = 0; i < k; i += 4096) { const u32 m = std::min(4096u, k - i); if (g < 0x6000000 || memcmp(b + i, z, m)) memcpy(P((u32)q + i), b + i, m); } taken += k; } else lost += k; q += k; } }
    fclose(f); for (int i = 0; i < 10; ++i) m32(keep[i]) = old[i]; memcpy(P(0xE16478), cs.data(), cs.size()); freeze(); fprintf(stderr, "replay: %llu MB of memory, %llu MB not placed\\n", (unsigned long long)taken >> 20, (unsigned long long)lost >> 20); return true;
}
}
'''; open(B+'/rt.cpp','w',encoding='utf8').write(s)
t=open(O+'/int.h',encoding='utf8').read(); open(B+'/int.h','w',encoding='utf8').write(rep(t,'TEB = 0x05000000','TEB = 0x06800000',1))   # our program lies at 0x1270000 .. 0x5FB0000 in the recorded memory
for x in('world','uc'): open(B+'/%s.cpp'%x,'w',encoding='utf8').write(open(O+'/%s.cpp'%x,encoding='utf8').read()); shutil.copy2(O+'/uc_regs.inc',B+'/uc_regs.inc')
pops={}
for f in glob.glob('imports/*.cpp')+glob.glob('d3d9/*.cpp')+glob.glob('eh/*.cpp')+glob.glob('boot/*.cpp'):
    x=open(f,encoding='utf8',errors='replace').read()
    for m in re.finditer(r'\bIMP\((\w+), *(\w+), *(\d+)\)',x): pops[m[2].lower()]=int(m[3])
    for m in re.finditer(r'\bIMPO\((\w+), *(\d+), *(\d+)\)',x): pops[m[1]+'!#'+m[2]]=int(m[3])
    for m in re.finditer(r'\b(?:IMPN|E[VP]|FX|[A-Z]{2,5})\((?:\w+, *){1,2}("[^"]+"), *(\d+)',x): pops[m[1].strip('"').lower()]=int(m[2])
open(B+'/pops.inc','w').write('\n'.join('{"%s", %d},'%x for x in sorted(pops.items()))); print(len(pops),'imports with a known number of arguments')
I=['/I'+B,'/I'+O,'/I'+O+'/rt']; F=['/c','/O2','/GS-','/EHs','/std:c++20','/w','/bigobj',*I,'/D_CRT_SECURE_NO_WARNINGS']
sys.path.insert(0,os.path.abspath('../autocpp/autocpp')); import coverage_
V=set()
for fn in os.environ.get('FUNCS','').split(';'):
    if fn and 'cov' in sys.argv: V|={int(l.split('\t')[1],16) for l in open(fn) if int(l.split('\t')[5])}
new=coverage_.sources(V); jobs=[]
if 'cov' in sys.argv or not os.path.exists(B+'/cov/table.obj'):
    for k,t in new.items():
        p=B+'/'+k; o=p[:-4]+'.obj'
        if not os.path.exists(o) or not os.path.exists(p) or open(p).read()!=t: open(p,'w').write(t); jobs.append((['cl.exe','/c','/O1','/GS-','/EHsc','/std:c++20','/w','/bigobj',*I,'/Fo'+o,p]))
else: new={os.path.relpath(x,B).replace('\\','/')[:-4]+'.cpp':0 for x in glob.glob(B+'/cov/*.obj')}
for a,b in((B+'/rt.cpp','rt'),(B+'/world.cpp','world'),(B+'/uc.cpp','uc'),('tests/shadow/replay.cpp','replay')): jobs.append(['cl.exe',*F,'/Fo%s/%s.obj'%(B,b),a])
if not os.path.exists(B+'/ultra.obj') or 'ultra' in sys.argv:
    for a,b in(('clean/entry.cpp','entry'),('clean/ultra_x64.cpp','ultra')): jobs.append(['cl.exe',*F,'/Iclean','/Iclean/gen_src/dll','/Fo%s/%s.obj'%(B,b),a])
from concurrent.futures import ThreadPoolExecutor
def one(j):
    with run_lock.cl(): go(*j)
t=time.time(); list(ThreadPoolExecutor(int(os.environ.get('J','3'))).map(one,jobs)); print(len(jobs),'compiled in %.0f s'%(time.time()-t),flush=True)
with run_lock.cl():
    if not os.path.exists(B+'/bodies.lib') or os.path.getmtime(B+'/bodies.lib')<os.path.getmtime(RT+'/clean.lib'):
        M=subprocess.run([tool('lib.exe'),'/nologo','/list',RT+'/clean.lib'],env=env,capture_output=True,text=True,creationflags=0x08000000).stdout.split(); bad=[m for m in M if os.path.basename(m.replace('\\','/')) in('replace.obj','entry.obj','ultra_x64.obj')]; print(len(M),'bodies, left out',bad)
        go('lib.exe','/OUT:'+B+'/bodies.lib',RT+'/clean.lib',*('/REMOVE:'+m for m in bad))
    G=[O+'/obj/'+os.path.basename(g)[:-4]+'.obj' for g in sorted(glob.glob(O+'/gen/g_[0-9]*.cpp'))]
    open(B+'/link.rsp','w').write('\n'.join('"%s"'%x for x in G+[B+'/%s.obj'%x for x in('rt','replay','entry','ultra','world','uc')]+[O+'/obj/b/%s.obj'%x for x in('g_table','x87')]+[B+'/'+k[:-4]+'.obj' for k in new])+'\n"/WHOLEARCHIVE:%s/bodies.lib"\n'%B)
    go('link.exe','/OUT:'+os.environ.get('OUT','obj/shadow/replay.exe'),'/BASE:0x70000000','/DYNAMICBASE:NO','/LARGEADDRESSAWARE','/INCREMENTAL:NO','/MAP:'+os.environ.get('OUT','obj/shadow/replay.exe')[:-4]+'.map','/OPT:NOREF,NOICF','@'+B+'/link.rsp','user32.lib','advapi32.lib','winmm.lib','dbghelp.lib','shell32.lib','ole32.lib','gdi32.lib','version.lib','shlwapi.lib')
print('linked')
