// lua64test: own\lua64.cpp against the translated Lua of the exe, in one process, on the same inputs (lua64_jobs.py). Both start from an empty pool at the same
// address; after every chunk the trace of results and EVERY BYTE of the Lua memory are compared.   lua64test.exe <exe> <cw hex> job...
#include "../entry.h"
#undef A
#undef AF
#undef AP
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#include "lowstack.h"
#include <cstdio>
#include <map>
#include <string>
#include <vector>
namespace x32 { void load_image(const char* path); void bind_imports(); void replace_install(); struct Rep; Rep* rep_list(); }
using namespace x32;
static u32 POOL, g_top, PTD; static const u32 kPool = 0x18000000; static std::map<u32, std::vector<u32>> g_free; static u32 g_used;
static void reset() { memset(gp(POOL), 0, g_top ? g_top : 16); g_top = 16; g_free.clear(); g_used = 0; }
static std::vector<std::pair<u32,u32>> g_log; static void Alloc(Cpu& c) { g_log.push_back({m32(c.esp + 4), m32(c.esp)}); const u32 n = (m32(c.esp + 4) + 15) & ~15u; auto& f = g_free[n]; if (!f.empty()) { c.eax = f.back(); f.pop_back(); } else { if (g_top + n > kPool) { printf("pool full\n"); exit(3); } c.eax = POOL + g_top; g_top += n; } g_used += n; c.esp += 4; }
static void Free(Cpu& c) { const u32 n = (m32(c.esp + 8) + 15) & ~15u; memset(gp(m32(c.esp + 4)), 0, n); g_free[n].push_back(m32(c.esp + 4)); g_used -= n; c.esp += 4; }
static std::string g_tr; static unsigned long long g_rng[4];
static void Cap(Cpu& c) {
    const u32 L = c.ecx, top = m32(L + 8); for (u32 o = m32(L + 0xC); o < top; o += 16) { const u32 t = m32(o + 8), v = m32(o);
        if (t == 0) g_tr += '0'; else if (t == 1) g_tr += v ? "b1" : "b0"; else if (t == 3) { double d = *gp<double>(o); static const bool raw = getenv("RAWNAN"); if (d != d && !raw) d = NAN; g_tr += 'n'; g_tr.append((char*)&d, 8); } else if (t == 4) { const u32 n = m32(v + 12); g_tr += 's'; g_tr.append((char*)&n, 4); g_tr.append(gp<char>(v + 16), n); } else g_tr += t == 5 ? 't' : t == 6 ? 'f' : t == 7 ? 'u' : t == 2 ? 'l' : 'h'; }
    g_tr += '\n'; c.eax = 0; c.esp += 4;
}
static void Hrand(Cpu& c) { const u32 L = c.ecx, o = m32(L + 0xC); int k = o < m32(L + 8) && m32(o + 8) == 3 ? (int)*gp<double>(o) : 1; if (k < 1 || k > 3) k = 1; auto& x = g_rng[k]; x ^= x >> 12; x ^= x << 25; x ^= x >> 27; const double v = ((x * 0x2545F4914F6CDD1Dull) >> 11) / 9007199254740992.0; const u32 t = m32(L + 8); *gp<double>(t) = v; m32(t + 8) = 3; m32(L + 8) = t + 16; c.eax = 1; c.esp += 4; }
// a game function with a handler of its own on the guest's chain, left by a Lua error: the handler must be called once for the unwind, the chain must be whole after it
static int g_handler; static u32 g_hnd; static void Handler(Cpu& c) { if (m32(m32(c.esp + 4) + 4) & 2) ++g_handler; c.eax = 1; c.esp += 4; }
static void WithFrame(Cpu& c) { const u32 L = c.ecx; c.esp -= 8; m32(c.esp) = m32(g_fs); m32(c.esp + 4) = g_hnd; m32(g_fs) = c.esp; c.ebx = 0x1111; c.esi = 0x2222; c.ecx = L; c.esp -= 4; m32(c.esp) = 0xC0DE; call(c, 0xA68390); printf("lua_error came back\n"); exit(4); }
static u32 fast(Cpu& c, u32 va, u32 cx, u32 dx = 0, std::initializer_list<u32> st = {}) { return gcall(c, va, st, cx, dx); }
static u32 kStr; static u32 str(const std::string& s) { memcpy(gp(kStr), s.c_str(), s.size() + 1); return kStr; }
struct Cmd { char k; std::string name, data; };
static std::vector<Cmd> read(const char* path) { std::vector<Cmd> v; FILE* f = fopen(path, "rb"); if (!f) { printf("no %s\n", path); exit(2); } char k; while (fread(&k, 1, 1, f) == 1) { Cmd c; c.k = k; u32 n; fread(&n, 4, 1, f); c.name.resize(n); fread(c.name.data(), 1, n, f); fread(&n, 4, 1, f); c.data.resize(n); fread(c.data.data(), 1, n, f); v.push_back(std::move(c)); } fclose(f); return v; }
// memory of one chunk as a sum over the words with a meaning (the same rule as in the word by word comparison); copies of the whole memory are kept only up to 150 MB in all
static unsigned long long sum_mem() {
    unsigned long long h = 14695981039346656037ull; const auto w = [&](u32 o) { h = (h ^ m32(POOL + o)) * 1099511628211ull; h ^= h >> 29; };
    for (u32 o = 0; o + 16 <= g_top; o += 16) { const u32 t = m32(POOL + o + 8); w(o + 8); if (t) { w(o); if (t == 3) w(o + 4); } } return h;
}
static size_t g_kept; struct Step { unsigned long long sum; std::vector<std::pair<u32,u32>> log; std::string trace, err; u32 top, used; double ms; std::vector<u8> mem; };
static u32 cap_, hrand_, frame_, big_;
static std::vector<Step> play(Cpu& c, const std::vector<Cmd>& job, bool keep) {
    reset(); g_tr.clear(); g_handler = 0; g_log.clear(); std::vector<Step> out; const u32 L = fast(c, 0xA6A260, 0); fast(c, 0xA68280, L, 6, {100});
    for (u32 r = 0xCF8350; m32(r + 4); r += 8) { fast(c, 0xA67B20, L, m32(r + 4), {0}); fast(c, 0xA67A50, L, m32(r)); fast(c, 0xA68090, L, 1, {0}); }
    const auto reg = [&](const char* n, u32 f) { fast(c, 0xA67B20, L, f, {0}); fast(c, 0xA67E40, L, (u32)-10002, {str(n)}); }; reg("__cap", cap_); reg("_hrand", hrand_); reg("__frame", frame_);
    for (const Cmd& q : job) {
        if (q.k == 'N') { const u32 n = (u32)q.data.size() / 8; fast(c, 0xA67D10, L, n, {0}); for (u32 i = 0; i < n; ++i) { u32 w[2]; memcpy(w, q.data.data() + 8 * i, 8); fast(c, 0xA679D0, L, 0, {w[0], w[1]}); fast(c, 0xA67F00, L, (u32)-2, {i + 1}); } fast(c, 0xA67E40, L, (u32)-10002, {str(q.name)}); }
        else if (q.k == 'S') { memcpy(gp(big_), q.data.data(), q.data.size()); fast(c, 0xA67A10, L, big_, {(u32)q.data.size()}); fast(c, 0xA67E40, L, (u32)-10002, {str(q.name)}); }
        else if (q.k == 'R') { unsigned long long s; memcpy(&s, q.data.data(), 8); for (int k = 1; k < 4; ++k) g_rng[k] = s * 0x9E3779B97F4A7C15ull + 0x1234567ull * k + 1; }
        else { Step s; memcpy(gp(big_), q.data.data(), q.data.size()); LARGE_INTEGER a, b, f; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&a); const u32 sp = c.esp, fs0 = m32(g_fs);
            u32 st = fast(c, 0xA6A160, L, big_, {(u32)q.data.size(), str(q.name)}); if (!st) st = fast(c, 0xA680E0, L, 0, {0, 0}); QueryPerformanceCounter(&b); s.ms = (b.QuadPart - a.QuadPart) * 1e3 / f.QuadPart;
            if (st) { const u32 t = fast(c, 0xA67810, L, (u32)-1, {0}); s.err = t ? gp<char>(t) : "(no text)"; fast(c, 0xA673E0, L, (u32)-2); } if (c.esp != sp || m32(g_fs) != fs0) s.err += " [stack or handler chain not restored]";
            if (g_handler) s.err += " handlers " + std::to_string(g_handler); s.trace = g_tr; g_tr.clear(); s.log.swap(g_log); g_log.clear(); s.top = g_top; s.used = g_used; s.sum = keep ? sum_mem() : 0; if (keep && g_kept + g_top < 150u << 20) { s.mem.assign(gp<u8>(POOL), gp<u8>(POOL) + g_top); g_kept += g_top; } out.push_back(std::move(s)); }
    }
    fast(c, 0xA68A90, L); if (g_used) printf("  memory left after lua_close: %u bytes\n", g_used); return out;
}
static int g_n; static char** g_v;
static void Ptd(Cpu& c) { c.eax = PTD; c.esp += 4; } static void Same(Cpu& c) { c.eax = m32(c.esp + 4); c.esp += 4; }
static unsigned long long Main(void*) {
    Cpu& c = *attach("test", 0x800000); c.cw = (u16)strtoul(g_v[2], nullptr, 16); POOL = gpages(kPool); PTD = gpages(0x1000); kStr = gpages(0x10000); big_ = gpages(0x1000000);
    m32(0x109EEA0) = m32(0x109EEA4) = 1; m32(0x109DD78) = 1; m32(PTD + 0x68) = m32(0xE160D0); m32(PTD + 0x6C) = m32(0xE162B0); m32(PTD + 0x24) = PTD + 0x300; m32(0xE15BE0) = 0xC06768; m32(0xE15BE4) = 0xC05E11; m32(0xE15BE8) = 0xC05D7B; m32(0xE15BEC) = 0xC05D0A;
    cap_ = host_fn("cap", Cap); hrand_ = host_fn("hrand", Hrand); frame_ = host_fn("frame", WithFrame); g_hnd = host_fn("handler", Handler); g_top = 0; int bad = 0;
    std::vector<std::vector<Cmd>> jobs; for (int i = 3; i < g_n; ++i) jobs.push_back(read(g_v[i])); 
    { std::vector<Cmd> f(2); f[0].k = f[1].k = 'C'; f[0].name = f[1].name = "=frame"; f[0].data = "__cap(pcall(__frame,'E1')) __cap(pcall(function() __cap(pcall(__frame,'E2')) error('E3') end)) local co=coroutine.create(function() __frame('E4') end) __cap(coroutine.resume(co))"; f[1].data = "__frame('E5')"; jobs.push_back(f); }
    std::vector<std::vector<Step>> ref; const bool keep = !getenv("NOMEM"); for (auto& j : jobs) ref.push_back(play(c, j, keep));
    int on = 0; for (Rep* r = rep_list(); r; r = r->next) if (!strcmp(r->module, "lua64")) { if (!set_fn(r->va, r->fn, r->name)) printf("%08X %s refused\n", r->va, r->name); ++on; } printf("x64 Lua: %d functions\n", on);
    for (size_t i = 0; i < jobs.size(); ++i) {
        g_kept = 0; auto us = play(c, jobs[i], keep); const char* n = i + 3 < (size_t)g_n ? g_v[i + 3] : "errors through game frames"; double ta = 0, tb = 0; int diff = 0; size_t bytes = 0, recs = 0, pad = 0;
        for (size_t k = 0; k < us.size(); ++k) { const Step &a = ref[i][k], &b = us[k]; ta += a.ms; tb += b.ms; recs += std::count(a.trace.begin(), a.trace.end(), '\n');
            if (a.trace != b.trace) { ++diff; if (FILE* f = fopen("clean/obj/t/lua_exe.tr", "wb")) { fwrite(a.trace.data(), 1, a.trace.size(), f); fclose(f); } if (FILE* f = fopen("clean/obj/t/lua_ours.tr", "wb")) { fwrite(b.trace.data(), 1, b.trace.size(), f); fclose(f); } size_t o = 0; while (o < a.trace.size() && o < b.trace.size() && a.trace[o] == b.trace[o]) ++o; size_t l = std::count(a.trace.begin(), a.trace.begin() + o, '\n'), s = o > 60 ? o - 60 : 0; const auto cl = [](std::string x) { for (char& q : x) if ((u8)q < 32 || (u8)q > 126) q = '.'; return x; }; printf("  TRACE %s chunk %zu record %zu byte %zu of %zu/%zu: exe ...%s | ours ...%s\n", n, k, l, o, a.trace.size(), b.trace.size(), cl(a.trace.substr(s, 130)).c_str(), cl(b.trace.substr(s, 130)).c_str()); }
            if (a.err != b.err) { ++diff; printf("  ERR %s chunk %zu: exe <%.200s> ours <%.200s>\n", n, k, a.err.c_str(), b.err.c_str()); }
            if (a.top != b.top || a.used != b.used) { ++diff; printf("  POOL %s chunk %zu: exe top %u used %u, ours %u %u\n", n, k, a.top, a.used, b.top, b.used); }
            for (size_t o = 0; o < a.log.size() || o < b.log.size(); ++o) { const u32 x = o < a.log.size() ? a.log[o].first : 0, y = o < b.log.size() ? b.log[o].first : 0; if (x != y) { ++diff; printf("  ALLOC %s chunk %zu: request %zu of %zu/%zu: exe %u bytes, ours %u (one before: %u)\n", n, k, o, a.log.size(), b.log.size(), x, y, o ? a.log[o - 1].first : 0); break; } }
            bytes += a.top; if (a.sum != b.sum) { ++diff; printf("  SUM %s chunk %zu: the words with a meaning differ\n", n, k); }
            if (a.mem.size() && b.mem.size()) { size_t w = 0, at = 0; for (size_t o = 0; o + 4 <= a.mem.size() && o + 4 <= b.mem.size(); o += 4) if (memcmp(&a.mem[o], &b.mem[o], 4)) { if ((o & 15) == 12 || ((o & 15) == 4 && !memcmp(&a.mem[o + 4], &b.mem[o + 4], 4) && *(u32*)&a.mem[o + 4] != 3) || ((o & 15) == 0 && o + 12 <= b.mem.size() && !*(u32*)&a.mem[o + 8] && !*(u32*)&b.mem[o + 8])) { ++pad; continue; } if (!w++) at = o; }   // a TValue: value (8 bytes), type, 4 bytes without meaning; nil has no value; for all types but numbers the 2nd word of the value has no meaning either
                if (w) { ++diff; printf("  MEMORY %s chunk %zu: %zu of %zu words differ, first at pool+%zX: exe %08X ours %08X (around: %08X %08X | %08X)\n", n, k, w, a.mem.size() / 4, at, *(u32*)&a.mem[at], *(u32*)&b.mem[at], *(u32*)&a.mem[at - 8], *(u32*)&a.mem[at - 4], *(u32*)&a.mem[at + 4]); } } }
        printf("%-12s cw %04X: %zu chunks, %zu records, %.1f MB of Lua memory compared (%zu words without meaning differ): %s; translated %.0f ms, x64 %.0f ms%s\n", std::string(n).substr(std::string(n).find_last_of("/\\") + 1).c_str(), c.cw, us.size(), recs, bytes / 1048576.0, pad, diff ? "DIFFERENT" : "equal", ta, tb, ref[i].back().err.empty() ? "" : (" (ends with error: " + ref[i].back().err.substr(0, 80) + ")").c_str()); bad += diff; fflush(stdout);
    }
    PROCESS_MEMORY_COUNTERS pm{}; GetProcessMemoryInfo(GetCurrentProcess(), &pm, sizeof pm); printf("peak memory: %zu MB\n", pm.PeakPagefileUsage >> 20);
    printf("lua64test: %s\n", bad ? "FAIL" : "ok"); return bad;
}
int main(int n, char** v) {
    setvbuf(stdout, nullptr, _IONBF, 0); g_n = n; g_v = v;
    { const char* e = getenv("MEMCAP_MB"); JOBOBJECT_EXTENDED_LIMIT_INFORMATION l{}; l.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_PROCESS_MEMORY | JOB_OBJECT_LIMIT_PROCESS_TIME | JOB_OBJECT_LIMIT_DIE_ON_UNHANDLED_EXCEPTION; l.ProcessMemoryLimit = (SIZE_T)(e ? atoi(e) : 1024) << 20; l.BasicLimitInformation.PerProcessUserTimeLimit.QuadPart = 120ll * 10000000;
      HANDLE j = CreateJobObjectA(nullptr, nullptr); if (!SetInformationJobObject(j, JobObjectExtendedLimitInformation, &l, sizeof l) || !AssignProcessToJobObject(j, GetCurrentProcess())) { printf("no memory cap: not started\n"); return 5; } } load_image(v[1]); bind_imports(); replace_install(); set_fn(0xC051B7, Ptd, "test"); set_fn(0xC04FDE, Same, "test"); set_fn(0xBD1780, Alloc, "test"); set_fn(0xBD17A0, Free, "test");
    for (Rep* r = rep_list(); r; r = r->next) if (r->va == 0xBFE6E8 || r->va == 0xBFE6F2 || r->va == 0xBFE6F9 || r->va == 0xBF701A) set_fn(r->va, r->fn, r->name);   // sinh cosh tanh have no whole translation, atan2 of the translation is off by the last bit
    const u32 size = 0x2000000, st = gpages(size); low_stack(gp(st), size); return (int)run_on_stack(gp(st), size, Main, nullptr) != 0;
}
