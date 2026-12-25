// rt_stub.cpp (linux_p L4, 22.12.2026) - the little guest runtime the d3d9 facade needs, for the Linux facade test (d3d9_replay) only. It is NOT the
// game's runtime (that is L1's runtime/ on Linux): one thread, guest memory = one reservation below 4 GB with a best-fit heap, host functions = a table
// the test calls through, the log = a file. Everything the facade only reaches with the game present (replaced exe functions, the frame packet's guest
// calls) stops the test with its name: d3d9_replay sets packet=0, short_path=0, so they are never reached.
#include "../../../runtime/guest.h"
#include "../../../runtime/quit.h"
#include "../../../imports/live.h"
#include <cstdarg>
#include <cstdio>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <sys/mman.h>
#include <unistd.h>
#include <vector>
namespace x32 {
thread_local u32 g_fs; thread_local bool t_low; volatile LONG g_quit; HANDLE g_quit_ev; volatile u64 g_vtime; volatile xlong32 g_saves_off;
bool (*g_ui_layer)(const void* frame, size_t bytes);
FILE* g_log;
void glog(const char* f, ...) { va_list a; va_start(a, f); vfprintf(g_log ? g_log : stderr, f, a); va_end(a); fputc('\n', g_log ? g_log : stderr); if (g_log) fflush(g_log); }
[[noreturn]] void gstop(Cpu*, const char* f, ...) {
    char b[2048]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); glog("STOP: %s", b); fprintf(stderr, "STOP: %s\n", b); fflush(nullptr); _exit(3);
}
void saves_off(const char*) {}
const std::string& home() { static const std::string h = [] { char b[4096]; return std::string(getcwd(b, sizeof b) ? b : ".") + "/"; }(); return h; }   // absolute: the renderer refuses a relative log path
// ---- guest memory: [kLow, kHigh) reserved once, best fit over a free list (address -> size and size -> address), 16-byte blocks
static const u32 kLow = 0x20000000u, kHigh = 0xF0000000u;
static std::mutex g_mem; static std::map<u32, u32> g_free; static std::set<std::pair<u32, u32>> g_bySize; static std::map<u32, std::pair<u32, u32>> g_used;   // used: addr -> (asked, taken)
static bool reserve() {
    static bool done, ok; if (done) return ok; done = true;
    void* p = mmap((void*)(uintptr_t)kLow, (size_t)(kHigh - kLow), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
    ok = p == (void*)(uintptr_t)kLow; if (!ok) { fprintf(stderr, "rt_stub: cannot reserve guest memory at %08X (%p)\n", kLow, p); return false; }
    g_free[kLow] = kHigh - kLow; g_bySize.insert({kHigh - kLow, kLow}); return true;
}
static void put_free(u32 a, u32 n) {
    auto nx = g_free.lower_bound(a); if (nx != g_free.end() && a + n == nx->first) { n += nx->second; g_bySize.erase({nx->second, nx->first}); nx = g_free.erase(nx); }
    if (nx != g_free.begin()) { auto pv = std::prev(nx); if (pv->first + pv->second == a) { g_bySize.erase({pv->second, pv->first}); a = pv->first; n += pv->second; g_free.erase(pv); } }
    g_free[a] = n; g_bySize.insert({n, a});
}
u32 gmalloc(u32 n, bool zero) {
    std::lock_guard<std::mutex> l(g_mem); if (!reserve()) return 0; const u32 t = std::max(16u, (n + 15) & ~15u); auto it = g_bySize.lower_bound({t, 0}); if (it == g_bySize.end()) return 0;
    const u32 a = it->second, have = it->first; g_bySize.erase(it); g_free.erase(a); if (have > t) { g_free[a + t] = have - t; g_bySize.insert({have - t, a + t}); }
    g_used[a] = {n, t}; if (zero) memset(gp(a), 0, t); return a;
}
void gfree(u32 p) { if (!p) return; std::lock_guard<std::mutex> l(g_mem); auto u = g_used.find(p); if (u == g_used.end()) gstop(nullptr, "gfree(%08X): no block", p); const u32 t = u->second.second; g_used.erase(u); put_free(p, t); }
u32 gsize(u32 p) { std::lock_guard<std::mutex> l(g_mem); auto u = g_used.find(p); return u == g_used.end() ? 0 : u->second.first; }
u32 grealloc(u32 p, u32 n, bool zero) { const u32 q = gmalloc(n, zero); if (p && q) { memcpy(gp(q), gp(p), std::min(n, gsize(p))); gfree(p); } return q; }
bool gpages_short() { return false; }
u32 gpages(u32 bytes, u32, bool, u32) { return gmalloc((bytes + 4095) & ~4095u, true); }
u32 ga(const void* p) { const uintptr_t a = (uintptr_t)p; if (a >> 32) gstop(nullptr, "ga: %p is above 4 GB", p); return (u32)a; }
u32 gstr(const char* s) { const u32 n = (u32)strlen(s) + 1; const u32 g = gmalloc(n); memcpy(gp(g), s, n); return g; }
// ---- host functions: each gets 16 guest bytes as its address; the test calls through host_target()
static std::map<u32, std::pair<std::string, Fn>> g_fn;
u32 host_fn(const char* name, void (*fn)(Cpu&)) { const u32 a = gmalloc(16, true); m32(a) = 0xCCCCCCCC; g_fn[a] = {name, fn}; return a; }
Fn host_target(u32 va) { auto f = g_fn.find(va); return f == g_fn.end() ? nullptr : f->second.second; }
// ---- imports: the facade's IMP shims register here (Direct3DCreate9, d3dx); the test calls them by name
static Imp* g_imps;
Imp::Imp(const char* d, const char* n, void (*f)(Cpu&)) : dll(d), name(n), fn(f), next(g_imps) { g_imps = this; }
u32 import_address(const char* dll, const char* name) {
    for (Imp* i = g_imps; i; i = i->next) if (!strcasecmp(i->dll, dll) && !strcmp(i->name, name)) { static std::map<Imp*, u32> made; u32& a = made[i]; if (!a) a = host_fn(name, i->fn); return a; }
    return 0;
}
static Cpu g_cpu{};
Cpu* cur() { return &g_cpu; }
Cpu* attach(const char*, u32) { return &g_cpu; }
void detach() {}
// ---- the way out: nothing to park, the renderer's close is called by the test itself
void quit_add(const char*, void (*)(), u32) {}
[[noreturn]] void quit_park() { gstop(nullptr, "quit_park"); }
[[noreturn]] void quit_all(u32 code, const char* why) { glog("quit_all(%u): %s", code, why); fflush(nullptr); _exit((int)code); }
// ---- live.h: no window to cover in the test
int live(const char*, int def) { return def; }
void window_cover(u32) {}
}
// ---- the game side the facade reaches only with the exe present (replace.ini rows, scene walk, helper jobs): absent in this test, a call stops it
#include "../../../clean/clean.h"
#include "../../../clean/jobs.h"
#include "../../../clean/own/scene/scene_walk.h"
#include "../../../clean/own/shared/stock.h"
namespace x32 {
#define L4_ABSENT(what) x32::gstop(nullptr, "d3d9_replay: %s is not in the facade test (game side)", what)
Rep::Rep(u32 v, const char* m, const char* n, Fn f) : va(v), module(m), name(n), fn(f), next(nullptr) {}
bool rep_own(Rep*) { return true; }
bool rep_on(const char*, u32) { return false; }                    // every replace.ini switch off: no frame packet, no short path
void call(Cpu&, u32 va) { gstop(nullptr, "d3d9_replay: call into the exe at %08X", va); }
Fn core_fn(u32) { return nullptr; }
}
extern "C" const x32::Fn stock_00A8EA20 = [](x32::Cpu&) { L4_ABSENT("DirectionalShadowOwner_SubmitCascades"); };   // less_draws.cpp goes round it
namespace jobs { void start(int) {} int helpers() { return 0; } bool open(int, int, void (*)(void*, int, int), void*) { return false; } bool close_in_time() { return true; } }
namespace hot {
OwnWalk ownWalk; TooSmall tooSmall;
const Sphere& boundsOf(Cpu&, Node&) { L4_ABSENT("hot::boundsOf"); }
u32 sidesOf(Cpu&, Camera&, const Sphere&) { L4_ABSENT("hot::sidesOf"); }
u32 sidesOf(Cpu&, Camera&, Node&, u32) { L4_ABSENT("hot::sidesOf"); }
float sizeOnScreen(Cpu&, Camera&, const Sphere&) { L4_ABSENT("hot::sizeOnScreen"); }
void drawNode(Cpu&, const Walk&, Node&, float, float, u32) { L4_ABSENT("hot::drawNode"); }
void drawSurface(Cpu&, const Walk&, Mesh&, const Look&, Surface&) { L4_ABSENT("hot::drawSurface"); }
}
// B20.8 fpscap: video_pace.cpp asks the xlive stub (imports/imp_xlive.cpp, not linked into the facade test) for its frame limiter: none here
bool BspXliveStub_SetFpsLimit(int) { return false; }
