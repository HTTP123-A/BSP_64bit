// hitch_host_pre.inl - claude2 / opt_hitches (09/12/2026), rewritten by ng2_hitch (25/12/2026). Included by bsp_r4host.cpp right before makeShader / prepareShader.
//
// H1  No shader is made in play. Until 25.12 every shader of the game was made at its first draw: on win4060 0.1 - 3.6 s per frame, 13 frames in the first 30 s
//     of a mission. The time is opening files (text, blob, text again; the stack samples stood in NtCreateFile / NtQueryFullAttributesFile through the virus
//     scanner), neither the compiler nor the driver. A prewarm existed, but only bsp_r4host.exe ever switched it on, and it started before the options were known.
//     Now a pool of shaders by NAME, filled by threads from the start of the renderer (shader_prewarm.inl: the list, the threads, what is done before play).
//     A draw takes its shader from the pool; one the threads have not reached is made by the draw itself, one that is being made is waited for. Both sides
//     run the same functions (makeShader, vsVariant, thin::vsFor), so texts, names and variants cannot differ. The game makes several objects of
//     one bytecode (treeshaT3.vso three times in one frame): they share the one of the pool.
// H3  Time and names of what a frame made by itself, for the "hitch:" lines (hitch_host_frame.inl).
// H4  Play begins with the first shader of a scene (opensPlay): all threads have finished and the host's own passes are made (beforePlay), inside the first
//     picture of the mission, the loading screen still stands. From then on each shader object made on the renderer's thread is a fault: one log line
//     at once and "BSPCHECK shaders_in_play FAIL" at the end of the session. made() counts them at the call of the device itself, whoever makes it.
#pragma once
#include "cmpmask.h"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>

static void Log(const char* f, ...);
namespace hh {
static long long qpcNow() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart; }
static double qpcMs(long long q) { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return 1000.0 * q / f.QuadPart; }
// ---- H3: what this frame made by itself. The renderer's thread only: a thread of the pool (t_pre) leaves these alone
static thread_local bool t_pre;                              // this thread works for the pool
static long long g_createQ, g_presentQ; static uint32_t g_createShaders, g_createLayouts, g_createVariants, g_prewarmHits;
static std::string g_createNames;                            // DX11 13/12: what was created on the render thread in this frame (capped)
static std::string g_making;                                 // the game shader the renderer's thread is making, "" = one of the host's own
struct Making {                                              // a shader is made from here to the end of the block
    std::string outer;
    explicit Making(const std::string& n) { if (t_pre) return; outer = g_making; g_making = n; if (g_createNames.size() < 400) { g_createNames += ' '; g_createNames += n; } }
    ~Making() { if (!t_pre) g_making = outer; }
};

struct CreateTimer {
    long long a, *acc, *longest;
    explicit CreateTimer(long long* p, long long* most = nullptr) : a(qpcNow()), acc(p), longest(most) {}
    ~CreateTimer() { if (t_pre) return; const long long d = qpcNow() - a; *acc += d; if (longest && d > *longest) *longest = d; }
};
// ---- H4: shaders made in play
static bool g_play;                                          // renderer's thread: the first scene of the session has begun, everything is made
static uint32_t g_playMade, g_playLayouts; static long long g_layoutQ, g_layoutMost; static std::string g_playNames;
static const void* made(const void* code, const char* function) {   // around the code argument of every Create..Shader of this renderer (macros below)
    if (t_pre || !g_play) return code;
    const std::string n = g_making.empty() ? std::string("host:") + function : g_making;
    if (g_playMade++ < 40) Log("shader made in play: %s", n.c_str());
    if (g_playNames.size() < 600) { g_playNames += ' '; g_playNames += n; }
    return code;
}
static void countLayout() { ++g_createLayouts; if (g_play) ++g_playLayouts; }
// where the time of the pool goes (all threads together): the driver's Create call; the compiler counts for itself (sc::g_compileQ); the rest is files and texts
static std::atomic<long long> g_driverQ;
struct DriverTimer { long long a = qpcNow(); ~DriverTimer() { g_driverQ += qpcNow() - a; } };

// ---- H1: the pool
struct Made { Shader s; int state = 0; };                    // state: 0 nobody has it yet, 1 being made, 2 made (or known not to be possible)
struct Pool {
    std::mutex mu; std::condition_variable cv;               // held to look up, take and finish an entry, never while one is made
    std::unordered_map<std::string, Made> by;                // key: shader name ("ocean0F3.pso"); an entry never moves
    std::vector<std::string> names; std::atomic<size_t> next{0}; size_t done = 0;   // the list in order; done (mu): how many of the list are made
    std::vector<std::thread> threads; std::atomic<bool> stop{false}; std::atomic<long long> busyQ{0}, toldQ{0}; long long t0 = 0; unsigned compiles0 = 0;
};
static Pool* g_pool;                                         // made and freed by the renderer's thread (prewarmStart / prewarmStop)
// shader_prewarm.inl
static void makeAll(Shader& s);                              // the shader and every variant a draw can ask of it
static Shader blank(const std::string& name);
static void finished(Pool& p, Made& m);
static void adopt(Shader& s, const Shader& from);            // the game's object s gets what the pool has under its name
static void beforePlay();                                    // the pool is complete, the host's passes are made
static bool opensPlay(const Shader& s) { return s.stage == 1 && s.pass != P_HUD && s.pass != P_POST && s.pass != P_CLEAR && s.pass != P_MISC; }   // menus and films draw with gui* / post shaders only
// prepareShader: s from the pool. true = s.ok
static bool fetch(Shader& s) {
    if (!g_pool) { Making k(s.name); makeAll(s); return s.ok; }   // a program without a prewarm (shader_sweep.inl)
    if (!g_play && opensPlay(s)) beforePlay();
    Pool& p = *g_pool; std::unique_lock<std::mutex> l(p.mu);
    const auto in = p.by.try_emplace(s.name); Made& m = in.first->second;
    if (in.second) m.s = blank(s.name);                      // not on the list: the plant, or a fault of the list
    if (m.state == 0) {
        m.state = 1; l.unlock(); { Making k(s.name); makeAll(m.s); }
        if (in.second) { l.lock(); m.state = 2; } else { finished(p, m); l.lock(); }
    } else {
        ++g_prewarmHits; p.cv.wait(l, [&] { return m.state == 2; });
    }
    adopt(s, m.s); return s.ok;
}
}  // namespace hh
// every shader object of this renderer passes made(): a macro does not expand inside itself, so these are the device's own calls with one argument wrapped
#define CreateVertexShader(code, bytes, link, out) CreateVertexShader(hh::made(code, __FUNCTION__), bytes, link, out)
#define CreatePixelShader(code, bytes, link, out) CreatePixelShader(hh::made(code, __FUNCTION__), bytes, link, out)
#define CreateGeometryShader(code, bytes, link, out) CreateGeometryShader(hh::made(code, __FUNCTION__), bytes, link, out)
#define CreateComputeShader(code, bytes, link, out) CreateComputeShader(hh::made(code, __FUNCTION__), bytes, link, out)
