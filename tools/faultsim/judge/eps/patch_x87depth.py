# patch_x87depth.py SRC_DIR (ora_fs28 -> ora_fs29), faultsim2 18.12, lane E-a TODO 'report x87 stack depth at each call boundary':
# every noted call (made-up callee or real one) records how many x87 values the function holds when it makes the call (Call::fd); an 'abi' verdict
# 'x87 stack: the exe leaves N values, C++ M' now carries the sequence 'callee:depth' of both sides and the depth at the end, so a leak in OUR code
# (the depths differ before the first made-up callee answer) is told apart from a made-up callee that pushed a result (the depths differ right after it).
import sys
d = sys.argv[1]
def patch(fn, pairs):
    p = d + '/' + fn; t = open(p).read()
    for old, new in pairs:
        assert t.count(old) == 1, (fn, old[:70], t.count(old)); t = t.replace(old, new)
    open(p, 'w').write(t)
patch('cmp.cpp', [
 ('u32 behind[15][16]; u8 words[15]; };', 'u32 behind[15][16]; u8 words[15]; int fd; };   /* fs29: x87 values held when the call is made */'),
 ('static Call note(Cpu& c, u32 t, u32& n, u32& pops, bool& f) {', 'static u32 g_top0 = 0;   /* fs29: x87 top at the start of the run */\nstatic Call note(Cpu& c, u32 t, u32& n, u32& pops, bool& f) {'),
 ('    Call k{}; k.t = t;', '    Call k{}; k.fd = (int)((8 + g_top0 - c.top) & 7); k.t = t;'),
 ('static int run(Fn f, Cpu& c, int budget) { g_log.clear();', 'static int run(Fn f, Cpu& c, int budget) { g_top0 = c.top; g_log.clear();'),
 ('static std::string cmp_calls(const std::vector<Call>& a,',
  'static std::string fd_trace(const std::vector<Call>& L, int end) { std::string s; for (size_t i = 0; i < L.size() && i < 10; ++i) s += fmt("%s%X:%d", i ? " " : "", L[i].t, L[i].fd); if (L.size() > 10) s += fmt(" (+%zu calls)", L.size() - 10); return s + fmt("%send:%d", s.empty() ? "" : " ", end); }\n'
  'static std::string cmp_calls(const std::vector<Call>& a,'),
 ('return fmt("x87 stack: the exe leaves %d values, C++ %d", da, db); }',
  'return fmt("x87 stack: the exe leaves %d values, C++ %d (depth entering each call, callee:values: exe [%s] C++ [%s])", da, db, fd_trace(A.log, da).c_str(), fd_trace(B.log, db).c_str()); }'),
])
print('patched x87 depth', d)
