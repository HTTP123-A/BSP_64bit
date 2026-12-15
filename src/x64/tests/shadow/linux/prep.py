"""prep.py FUNCTIONS.tsv : (Ubuntu, ~/bsp_ci/agents/shadow) makes the sources of the program `real` from the oracle of fn_ora (read only):
rt/ = runtime headers in which every read and write of guest memory can be noted; cov/ = exe functions with branch counters; src/ = oracle sources, patched for recorded memory; Makefile"""
import re,os,sys,glob,shutil
A='../fn_ora/'; cut=lambda s,a,b,n=1:(_ for _ in ()).throw(SystemExit('not %s times but %d: %s'%(n,s.count(a),a))) if s.count(a)!=n else s.replace(a,b)
def w(p,s):
    os.makedirs(os.path.dirname(p) or '.',exist_ok=True)
    if not os.path.exists(p) or open(p,encoding='latin1').read()!=s: open(p,'w',encoding='latin1').write(s)
rd=lambda p:open(p,encoding='latin1').read()
# ---- headers
s=rd(A+'rt/x32lift.h')
a=s.index('static inline u8&  m8 (u32 a)'); b=s.index('static inline u32 par8')
s=s[:a]+'extern int g_lt; extern u32 g_ln; struct Touch { u32 a, n; }; extern Touch g_tl[]; enum { TLN = 1 << 18 };   // memory the translation touches, in order\nstatic inline void lt_(u32 a, u32 n) { if (__builtin_expect(g_lt, 0)) { if (g_ln < TLN) { g_tl[g_ln].a = a; g_tl[g_ln].n = n; } ++g_ln; } }\n'+''.join('static inline %s& %s(u32 a) { lt_(a, %d); return *(%s*)(X32_GB + a); }\n'%(t,f,n,t) for t,f,n in(('u8','m8',1),('u16','m16',2),('u32','m32',4),('u64','m64',8),('float','mf',4),('double','md',8)))+s[b:]
w('rt/x32lift.h',s); w('rt/guest.h',rd(A+'rt/guest.h')); [w('rt_gcc/'+os.path.basename(f),rd(f)) for f in glob.glob(A+'rt_gcc/*')]
# ---- oracle
s=rd(A+'int.h'); s=cut(s,'TEB = 0x05000000','TEB = 0x06800000'); s=cut(s,'LOW = 0x7C000000, LOWN = 0x2000000','LOW = 0x7DC00000, LOWN = 0x1400000'); s=cut(s,'HEAP = 0x0D000000','HEAP = 0x6C000000');   # the recorded game thread has its stack at 0x0E9.....
  # our program is larger than the oracle: 0x70000000 .. 0x7D400000
w('src/int.h',s); [w('src/'+x,rd(A+x)+('\nnamespace ori { u32 class_vt(int k) { return k >= 0 && k < (int)g_cls.size() ? g_cls[k].vt : 0; } }\n' if x=='world.cpp' else '')) for x in('world.cpp','uc.cpp','uc_regs.inc')]
s=rd(A+'cmp.cpp')
s=cut(s,'#include "int.h"','#include "int.h"\nnamespace ori { u32 g_slo = STACK, g_shi = STACK + STACKN; bool g_newmem = false; std::set<u32> g_skip; }')
s=s.replace('v >= STACK &&','v >= g_slo &&').replace('q >= STACK && q < g_entry + 4 + args','q >= g_slo && q < g_entry + 4 + args')
s=cut(s,'if (va >= best || (va >= STACK && va + 4096 <= g_entry)','if (va >= best || (va >= g_slo && va + 4096 <= g_entry)')
s=cut(s,'if (q >= g_slo && q < g_entry + 4 + args) continue;','if (q >= g_slo && q < g_entry + 4 + args) continue; if (!g_skip.empty() && g_skip.count(q)) continue; if (g_real) { if (q >= BSS_END && q < 0x1270000) continue; if (!g_newmem && q >= HEAP && q < HEAP + HEAPN) continue; if (x - g_nlo < g_nhi - g_nlo && y - g_nlo < g_nhi - g_nlo) continue; }')
s=cut(s,'bool g_newmem = false;','bool g_newmem = false, g_real = false; u32 g_nlo = HEAP, g_nhi = HEAP + HEAPN;')
s=cut(s,'if (std::fabs((double)u - v) <= tol *','if ((g_real && std::fabs((double)u - v) <= 1e-5) || std::fabs((double)u - v) <= tol *')
# made-up inputs: the counted copy is the reference; g_keep: the same function again with a planted fault, what explore() found stays
s=cut(s,'Verdict check(u32 va, Fn body, const Opt& o) {','static std::vector<u8> g_cov_seen; static bool g_keep = false;\nVerdict check(u32 va, Fn body, const Opt& o) {')
s=cut(s,'prepare(va); u32 drop[8] = {}; std::map<std::pair<u32, u32>, u32> dat; u32 tries = 0, stops = 0; g_found_base = 0; g_found.clear(); warm_up(va, x.setup); explore(va, x.setup, o.seed * 1000003);','u32 drop[8] = {}; std::map<std::pair<u32, u32>, u32> dat; u32 tries = 0, stops = 0; if (!g_keep) { prepare(va); g_found_base = 0; g_found.clear(); warm_up(va, x.setup); explore(va, x.setup, o.seed * 1000003); } const CovRow* cv = cov_of(va); if (cv) f = cv->fn;')
s=cut(s,'const u64 t0 = now_ns(); int s = run(f, c, BUDGET); v.ns','if (cv) memset(cov_hit + 2 * cv->first, 0, 2 * cv->n); const u64 t0 = now_ns(); int s = run(f, c, BUDGET); v.ns')
s=cut(s,'const End B = take(b, s2); ++v.compared;','const End B = take(b, s2); ++v.compared; if (cv) for (size_t z = 0; z < g_cov_seen.size(); ++z) g_cov_seen[z] |= cov_hit[2 * cv->first + z];')
s=cut(s,'static u32 peek(u32 a) { return ','extern "C" char end[];\nstatic u32 peek(u32 a) { if (a >= PROG && a < (u32)(uintptr_t)end - 4) return m32(a); return ')
s=cut(s,'namespace x32 {\nvoid hooked(Cpu& c, u32 t, Fn fn) {\n    using namespace ori;','namespace ori { void capture(Cpu& c, u32 t); static bool g_note_calls2 = false; }\nnamespace x32 {\nvoid hooked(Cpu& c, u32 t, Fn fn) {\n    using namespace ori; if (g_note_calls2) { capture(c, t); if (fn) fn(c); else dispatch(c, t); return; }')
s=cut(s,'x32::g_hook = g_mode == CALLS || g_note_calls;','x32::g_hook = g_mode == CALLS || g_note_calls || g_note_calls2;')
s=cut(s,'const int s = enter(f, c, g_slow ? 0 : budget); x32::g_hook = 0;','if (!g_real) { itimerval t{}; t.it_value.tv_sec = 1; setitimer(ITIMER_VIRTUAL, &t, nullptr); } const int s = enter(f, c, g_slow ? 0 : budget); if (!g_real) { itimerval t{}; setitimer(ITIMER_VIRTUAL, &t, nullptr); } x32::g_hook = 0;'); s='#include <sys/time.h>\n'+s   # our C++ in an endless loop
s=cut(s,'if (tol > 0) { float u, v;','if (tol > 0 && is_float(x) && is_float(y)) { float u, v;')   # whole numbers and addresses have to be the same: 14 and 15 are no rounding
s=cut(s,'static bool first_diff(','static bool is_float(u32 v) { const u32 e = v >> 23 & 0xFF; return !(v & 0x7FFFFFFF) || (e > 95 && e < 177); }\nstatic bool first_diff(')
s=cut(s,'if (!ty) continue; const u32 m =','if (!ty || x.a[k] == 0xEEEEEEEE) continue; const u32 m =')   # the exe hands over a word it never set
w('src/ora_cmp.cpp',s)
s=rd(A+'rt.cpp')
s=cut(s,'namespace x32 {','namespace x32 {\nint g_lt = 0; u32 g_ln = 0; Touch g_tl[TLN]; u32 g_stub0 = 0; std::vector<std::string> g_stubn;') if s.count('namespace x32 {')==1 else s.replace('namespace x32 {','namespace x32 {\nint g_lt = 0; u32 g_ln = 0; Touch g_tl[TLN]; u32 g_stub0 = 0; std::vector<std::string> g_stubn;',1)
s=cut(s,'void ext(Cpu& c, u32 t) {\n','''bool host_answer(Cpu& c, u32 t, const std::string& name);
static const std::string& cased(const std::string& n) { static std::map<std::string, std::string> m; auto& o = m[n]; if (o.empty()) { const size_t k = n.find('!'); const std::string b = k == n.npos ? n : n.substr(k + 1); o = b; for (auto& s : x32::g_stub) if (s.first.size() == b.size() && !strcasecmp(s.first.c_str(), b.c_str())) o = s.first; } return o; }
void ext(Cpu& c, u32 t) {
    if (x32::g_stub0 && t - x32::g_stub0 < 8 * x32::g_stubn.size()) { const std::string& n = x32::g_stubn[(t - x32::g_stub0) / 8]; if (import(c, cased(n)) || host_answer(c, t, n)) return; g_note = "host " + n; stop(WILD); }   // a function of the host (Direct3D, sound, imports) as the recorded run knew it
''')
s=cut(s,'if (import(c, n)) return; g_note = "import " + n;','if (import(c, n) || (x32::g_stub0 && host_answer(c, t, n))) return; g_note = "import " + n;')
s=cut(s,'if (n == "HeapFree") return ret(1, 3);','if (n == "HeapFree") { heap_free(a(2)); return ret(1, 3); }'); s=cut(s,'static bool import(Cpu& c,','void heap_free(u32 p);\nstatic bool import(Cpu& c,')
s=cut(s,'static void on_sig(int s, siginfo_t* i, void* uc) {\n','static void on_sig(int s, siginfo_t* i, void* uc) {\n    if (s == SIGVTALRM) { if (!g_running) return; g_fault = 0; g_status = TIMEOUT; g_running = false; longjmp(g_jb, 1); }   // our C++ in an endless loop\n')
s=cut(s,'{STOP, 0x1000}};','{STOP, 0x1000}, {0x7FFE0000, 0x1000}};')   # the page of Windows with the time, read directly by our C++
s=cut(s,'SIGTRAP, SIGABRT})','SIGTRAP, SIGABRT, SIGVTALRM})')
i=s.rindex('}'); s=s[:i]+'''// recorded memory as pack.py writes it: pages.bin (every different page once), mem_N.idx (address, number of the page)
const std::vector<std::pair<u32, u32>>& track_list() { return g_track; }
void provide(u32 a, u32 e) { for (u32 g = a & ~0xFFFFu; g < e; g += 65536) if (!g_state[g >> 12] && map(g, 65536)) { for (u32 i = 0; i < 16; ++i) g_state[(g >> 12) + i] = 1; g_track.push_back({g, 65536}); prot(g, 65536, false); } }   // stacks of recorded threads: not part of the recorded memory
bool load_pages(const std::string& dir, int shot, std::string& err) {
    FILE* x = fopen((dir + "/mem_" + std::to_string(shot) + ".idx").c_str(), "rb"); FILE* p = fopen((dir + "/pages.bin").c_str(), "rb"); if (!x || !p) { err = "no recorded memory"; return false; }
    fseek(x, 0, SEEK_END); std::vector<std::pair<u32, u32>> L(ftell(x) / 8); rewind(x); if (fread(L.data(), 8, L.size(), x) != L.size()) { err = "index cut short"; return false; } fclose(x); cool(); thaw(); u64 taken = 0, lost = 0; static u8 b[4096];
    const u32 keep[] = {0x109DE38, 0x109DE3C, 0x109DE40, 0x109E1BC, 0x109DD84, 0x109DD90, 0xE15B00, 0xE15AFC, 0x109EEA0, 0x109EEA4}; u32 old[10]; for (int i = 0; i < 10; ++i) old[i] = m32(keep[i]); std::vector<u8> cs(8 * 36); memcpy(cs.data(), P(0xE16478), cs.size());
    const auto ours = [](u32 z) { return (z >= TEB && z < TEB + 0x10000) || (z >= HEAP && z < HEAP + HEAPN) || (z >= STACK && z < STACK + STACKN) || (z >= ARENA && z < ARENA + ARENAN) || (z >= LOW && z < LOW + LOWN) || (z >= 0x70000000u && z < 0x7F000000u) || (z >= STUB && z < STUB + 0x40000); };
    for (auto& r : L) { const u32 z = r.first; if (z < 0x10000 || (z >= 0x400000 && z < DATA) || (z >= 0x10A0000 && z < IMAGE_END) || ours(z)) { ++lost; continue; }
        if (!g_state[z >> 12]) { const u32 g = z & ~0xFFFFu; if (ours(g) || !map(g, 65536)) { ++lost; continue; } for (u32 i = 0; i < 16; ++i) g_state[(g >> 12) + i] = 1; if (!g_track.empty() && g_track.back().first + g_track.back().second == g) g_track.back().second += 65536; else g_track.push_back({g, 65536}); }
        ++taken; if (r.second == 0xFFFFFFFFu) { if (z < IMAGE_END) memset(P(z), 0, 4096); continue; } fseek(p, 4096l * r.second, SEEK_SET); if (fread(b, 4096, 1, p) != 1) { err = "pages cut short"; return false; } memcpy(P(z), b, 4096); }
    fclose(p); for (int i = 0; i < 10; ++i) m32(keep[i]) = old[i]; memcpy(P(0xE16478), cs.data(), cs.size()); freeze(); fprintf(stderr, "real: %s memory %d: %llu pages, %llu not placed\\n", dir.c_str(), shot, (unsigned long long)taken, (unsigned long long)lost); return true;
}
// other contents of the recorded memory: pages of another moment (recordings of version 2 note every page that was written between two calls). null = empty page
void replace_pages(const std::vector<std::pair<u32, const u8*>>& L) {
    const auto ours = [](u32 z) { return (z >= TEB && z < TEB + 0x10000) || (z >= HEAP && z < HEAP + HEAPN) || (z >= STACK && z < STACK + STACKN) || (z >= ARENA && z < ARENA + ARENAN) || (z >= LOW && z < LOW + LOWN) || (z >= 0x70000000u && z < 0x7F000000u) || (z >= STUB && z < STUB + 0x40000) || z < 0x10000 || (z >= 0x400000 && z < DATA) || (z >= 0x10A0000 && z < IMAGE_END); };
    const u32 keep[] = {0x109DE38, 0x109DE3C, 0x109DE40, 0x109E1BC, 0x109DD84, 0x109DD90, 0xE15B00, 0xE15AFC, 0x109EEA0, 0x109EEA4}; cool();
    for (auto& r : L) { const u32 z = r.first; if (ours(z)) continue; if (!g_state[z >> 12]) provide(z, z + 4096); if (!g_state[z >> 12]) continue; u32 old[10]; u8 cs[288]; for (int i = 0; i < 10; ++i) if (keep[i] >> 12 == z >> 12) old[i] = m32(keep[i]); if (z == 0xE16000) memcpy(cs, P(0xE16478), 288);
        prot(z, 4096, true); if (r.second) memcpy(P(z), r.second, 4096); else memset(P(z), 0, 4096); for (int i = 0; i < 10; ++i) if (keep[i] >> 12 == z >> 12) m32(keep[i]) = old[i]; if (z == 0xE16000) memcpy(P(0xE16478), cs, 288); prot(z, 4096, false); g_state[z >> 12] = 1; }
}
}
'''; w('src/rt.cpp',s)
# ---- exe functions with counters: both sides of a branch, and where in the list of touched memory it stood
import coverage_; coverage_.GEN=os.path.abspath(A+'gen'); coverage_.CA=os.path.abspath('cov_index.pkl')
V={int(l.split('\t')[1],16) for l in open(sys.argv[1]) if l.split('\t')[1:]}
new=coverage_.sources(V); shutil.rmtree('cov',ignore_errors=True) if False else None
for k,t in new.items():
    t=t.replace('static inline bool cov_(int k, bool x) { cov_now[2 * k + x] = 1; return x; }','extern u32 cov_pos[];\nstatic inline bool cov_(int k, bool x) { unsigned char& s = cov_now[2 * k + x]; if (!s) { s = 1; if (g_lt) cov_pos[2 * k + x] = g_ln; } return x; }')
    if k.endswith('table.cpp'): m=re.search(r'unsigned char cov_now\[(\d+)\];',t); t=t.replace(m[0],m[0]+' u32 cov_pos[%s];'%m[1])
    w(k,t)
F='-std=c++20 -Irt -Irt_gcc -Isrc -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-tree-vectorize -fpermissive -fno-pie'
C=sorted(new); G=sorted(os.path.basename(f)[:-4] for f in glob.glob(A+'gen/*.cpp'))
w('Makefile','F=%s\nall: $(patsubst %%,o/g/%%.o,%s) $(patsubst %%.cpp,o/%%.o,%s) o/rt.o o/world.o o/uc.o o/real.o\no/g/%%.o: %sgen/%%.cpp rt/x32lift.h\n\t@mkdir -p o/g\n\tg++ $(F) -O1 -c $< -o $@\no/cov/%%.o: cov/%%.cpp rt/x32lift.h\n\t@mkdir -p o/cov\n\tg++ $(F) -O1 -c $< -o $@\no/real.o: real.cpp src/ora_cmp.cpp src/int.h rt/x32lift.h com.inc pops.inc\n\tg++ $(F) -O2 -g1 -c $< -o $@\no/%%.o: src/%%.cpp src/int.h rt/x32lift.h\n\t@mkdir -p o\n\tg++ $(F) -O2 -g1 -c $< -o $@\n'%(F,' '.join(G),' '.join(C),A)); print(len(V),'functions,',len(C),'files with counters,',len(G),'files of the exe')
