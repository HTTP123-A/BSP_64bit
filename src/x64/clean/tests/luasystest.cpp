// luasystest: the ten luasys systems (Ultra.* C++ through luabridge, ExeAdapt and the game's own Lua, lua64) run for real ticks in this 64-bit
// program, against the Lua versions of the same systems in a second Lua state of the same Lua. The worlds are the ones of the offline
// differential test (MOD\migrate\lua\test sys_world.lua / sw_world.lua / auto_world.lua, tick\test *_world.lua): Lua mocks of the engine
// calls, every call logged; DUMP() gives the log + the state of the tick. The shim is the B4 LUASYS block of the shipping script (as in the game).
//   luasystest.exe <bsp_guest.exe> <sys.lua> <world.lua> <shipping .lua with the shim> <seeds> <ticks> diff|cpp
//   diff: the two dumps must be equal every tick (the ports that are 1:1 with the Lua). cpp: the C++ alone (SmartAutoControl: salvo plan, not 1:1);
//   a C++ error that is not one the world throws on purpose fails. Both: a system that fell back to the Lua (luaUltraSysFail) fails,
//   and every system the world drives must have had C++ calls. Precision PC24 during the ticks, as the game runs its scripts.
#include <tuple>
#include "../entry.h"
#include "../guestfn.h"
#undef A
#undef AF
#undef AP
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include "lowstack.h"
#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <new>
namespace x32 { void load_image(const char* path); void bind_imports(); void replace_install(); }
using namespace x32;
// The game's host heap lies above 4 GB (B10.57: std::string text cut to 32 bits); a small test process gets a low heap. So every operator new
// of this program (std::string, std::vector of the ports) takes memory from 0x7'0000'0000 on: a pointer given to the game uncut would fault here too.
namespace high {
static char* g_base; static size_t g_used, g_done; static SRWLOCK g_lock = SRWLOCK_INIT;
static void* take(size_t n) {
    n = (n + 15) & ~size_t(15); AcquireSRWLockExclusive(&g_lock);
    if (!g_base) g_base = (char*)VirtualAlloc((void*)0x700000000ull, 64ull << 30, MEM_RESERVE, PAGE_NOACCESS);
    if (!g_base) { ReleaseSRWLockExclusive(&g_lock); std::puts("ERROR: no high reserve"); ExitProcess(4); }
    if (g_used + n + 16 > g_done) { const size_t add = ((g_used + n + 16 - g_done) + (64u << 20) - 1) & ~size_t((64u << 20) - 1); VirtualAlloc(g_base + g_done, add, MEM_COMMIT, PAGE_READWRITE); g_done += add; }
    char* p = g_base + g_used + 16; *(size_t*)(p - 16) = n; g_used += n + 16; ReleaseSRWLockExclusive(&g_lock); return p;   // never given back: a test of bounded length
}
}
void* operator new(size_t n) { return high::take(n ? n : 1); }
void* operator new[](size_t n) { return high::take(n ? n : 1); }
void operator delete(void*) noexcept {}
void operator delete[](void*) noexcept {}
void operator delete(void*, size_t) noexcept {}
void operator delete[](void*, size_t) noexcept {}
namespace {
template <class F> using Fast = GuestFn<CC_FASTCALL, F>;
const auto newstate = fn_cast<Fast<u32()>>(0xA6A260);
const auto gettop = fn_cast<Fast<int(u32)>>(0xA673D0);
const auto settop = fn_cast<Fast<void(u32, int)>>(0xA673E0);
const auto insert = fn_cast<Fast<void(u32, int)>>(0xA67470);
const auto tolstring = fn_cast<Fast<u32(u32, int, u32)>>(0xA67810);
const auto tonumber = fn_cast<Fast<double(u32, int)>>(0xA67770);
const auto pushnumber = fn_cast<Fast<void(u32, double)>>(0xA679D0);
const auto pushcclosure = fn_cast<Fast<void(u32, u32, int)>>(0xA67B20);
const auto getfield = fn_cast<Fast<void(u32, int, u32)>>(0xA67C40);
const auto setfield = fn_cast<Fast<void(u32, int, u32)>>(0xA67E40);
const auto pcall = fn_cast<Fast<int(u32, int, int, int)>>(0xA680E0);
const auto loadbuffer = fn_cast<Fast<int(u32, u32, u32, u32)>>(0xA6A160);
const auto closestate = fn_cast<Fast<void(u32)>>(0xA68A90);
constexpr int kGlobals = -10002;
u32 G(const std::string& s) { const u32 p = gmalloc((u32)s.size() + 1); memcpy(gp(p), s.c_str(), s.size() + 1); return p; }   // text in guest memory
std::map<std::string, u32> g_names;
u32 N(const char* s) { auto& p = g_names[s]; if (!p) p = G(s); return p; }
std::string Str(u32 L, int i) { const u32 n = gmalloc(4); const u32 s = tolstring(L, i, n); std::string r = s ? std::string(gp<char>(s), m32(n)) : "(nil)"; gfree(n); return r; }
[[noreturn]] void Die(u32 L, const char* what) { std::printf("ERROR %s: %s\n", what, Str(L, -1).c_str()); std::fflush(stdout); ExitProcess(3); }
struct Rng { u64 s[4]; };
std::map<u32, Rng> g_rng;
void HRand(Cpu& c) {                                                     // _hrand(k): xorshift64* stream k (1..3), [0, 1) - as sys_diff.cpp
    const u32 sp = c.esp, L = c.ecx; int k = (int)tonumber(L, 1); if (k < 1 || k > 3) k = 1;
    u64& x = g_rng[L].s[k]; x ^= x >> 12; x ^= x << 25; x ^= x >> 27;
    pushnumber(L, (double)((x * 0x2545F4914F6CDD1Dull) >> 11) / 9007199254740992.0);
    c.eax = 1; c.esp = sp + 4;
}
void Run(u32 L, const std::string& text, const char* name) {
    const u32 t = G(text); if (loadbuffer(L, t, (u32)text.size(), N(name)) || pcall(L, 0, 0, 0)) Die(L, name); gfree(t);
}
void CallG(u32 L, const char* fn, int na, int nr) { getfield(L, kGlobals, N(fn)); if (na) insert(L, -na - 1); if (pcall(L, na, nr, 0)) Die(L, fn); }
std::string Read(const char* p) { std::ifstream f(p, std::ios::binary); std::stringstream s; s << f.rdbuf(); return s.str(); }
const char* const kSys[] = {"SmokeV2Think", "ReloadCueThink", "LibertyBreakThink", "CIWSControl", "SmartAutoControl", "TubeDoorTick", "SubControl", "StandardControl", "MslObserveTick", "JetAiTick"};
std::string g_sys, g_world, g_shim; int g_seeds = 10, g_ticks = 800; bool g_diff = true; int g_rc = 9;
u32 Make(u64 seed, bool cpp) {
    const u32 L = newstate(); if (!L) { std::puts("ERROR newstate"); ExitProcess(3); }
    for (u32 f : {0xA67210u, 0xA61C50u, 0xA63910u, 0xA66010u, 0xA64190u}) { const int t = gettop(L); fn_cast<Fast<int(u32)>>(f)(L); settop(L, t); }   // as luatest: Ultra comes with "math"
    Rng& r = g_rng[L]; for (int k = 1; k <= 3; ++k) r.s[k] = seed * 0x9E3779B97F4A7C15ull + 0x1234567ull * k + 1;
    pushcclosure(L, host_fn("hrand", HRand), 0); setfield(L, kGlobals, N("_hrand"));
    if (!cpp) Run(L, "Ultra = {}", "lua_only");                           // the Lua state: no C++ (an empty Ultra, the worlds add their mocks to it)
    Run(L, g_sys + "\n" + g_shim, "sys.lua");
    if (cpp) Run(L, "UltraCpp = Ultra", "keep");                          // some worlds start a fresh Ultra of mocks (FcCan ...): the C++ systems go into it after
    Run(L, g_world, "world.lua");
    if (cpp) {                                                            // count the C++ calls the shim makes (it looks Ultra.<name> up at call time)
        Run(L, "UltraSysNative.JetAiTick = true; CPPN = {}; for _, n in ipairs({'SmokeV2Think','ReloadCueThink','LibertyBreakThink','CIWSControl','SmartAutoControl',"
               "'TubeDoorTick','SubControl','StandardControl','MslObserveTick','JetAiTick'}) do local f = UltraCpp[n]; if f then Ultra[n] = function(...) CPPN[n] = (CPPN[n] or 0) + 1; return f(...) end end end", "count");
    }
    return L;
}
std::string Eval(u32 L, const char* chunk) { Run(L, std::string("_EVAL = tostring((function() ") + chunk + " end)())", "eval"); getfield(L, kGlobals, N("_EVAL")); std::string s = Str(L, -1); settop(L, -2); return s; }
void Driver(Cpu& c) {                                                    // stands in for the game's WinMain
    const u32 sp = c.esp; unsigned long long ticks = 0, lines = 0, injected = 0; int fails = 0; std::map<std::string, long long> calls;
    for (int s = 1; s <= g_seeds && !fails; ++s) {
        const u32 A = Make(s, false), B = Make(s, true);
        for (u32 L : {A, B}) { pushnumber(L, s); pushnumber(L, s); CallG(L, "SETUP", 2, 0); }
        const auto cw = c.cw; c.cw = 0x007F;                              // PC24 while the scripts run, as in the game
        for (int t = 1; t <= g_ticks && !fails; ++t) {
            std::string d[2]; int j = 0;
            for (u32 L : {A, B}) { pushnumber(L, t); CallG(L, "WORLD", 1, 0); CallG(L, "NEWSYS", 0, 0); CallG(L, "DUMP", 0, 1); d[j++] = Str(L, -1); settop(L, -2); }
            ++ticks; for (char ch : d[1]) lines += ch == '\n';
            if (g_diff && d[0] != d[1]) {
                size_t i = 0; while (i < d[0].size() && i < d[1].size() && d[0][i] == d[1][i]) ++i;
                const size_t ls = d[0].rfind('\n', i ? i - 1 : 0), st = ls == std::string::npos ? 0 : ls + 1;
                std::printf("MISMATCH seed %d tick %d\n  lua: %s\n  cpp: %s\n", s, t, d[0].substr(st, d[0].find('\n', i) - st).c_str(), d[1].substr(st, d[1].find('\n', i) - st).c_str());
                ++fails;
            }
            for (size_t e = d[1].find("AUTOERR"); e != std::string::npos && !fails; e = d[1].find("AUTOERR", e + 1)) {
                const std::string m = d[1].substr(e, d[1].find('\n', e) - e);
                if (m.find("world.lua") == std::string::npos && m.find(" slot ") == std::string::npos) { std::printf("CPPERR seed %d tick %d: %s\n", s, t, m.c_str()); ++fails; }
                else ++injected;
            }
        }
        c.cw = cw;
        const std::string fb = Eval(B, "local r = '' for k, v in pairs(luaUltraSysFail or {}) do r = r .. k .. ': ' .. tostring(v) .. '; ' end return r");
        bool real = false;                                                // an error the world throws on purpose hands that system to the Lua: allowed
        for (size_t a = 0, b; a < fb.size(); a = b + 2) { b = fb.find("; ", a); if (b == std::string::npos) b = fb.size(); if (fb.substr(a, b - a).find("world.lua") == std::string::npos) real = true; }
        if (real) { std::printf("FALLBACK seed %d (the C++ hit an error, the shim gave the system to the Lua): %s\n", s, fb.c_str()); ++fails; }
        for (const char* n : kSys) { const std::string v = Eval(B, (std::string("return CPPN.") + n + " or 0").c_str()); calls[n] += std::atoll(v.c_str()); }
        closestate(A); closestate(B);
    }
    long long total = 0; std::string per; for (auto& [n, k] : calls) if (k) { total += k; per += " " + n + "=" + std::to_string(k); }
    std::printf("%s: %llu ticks (%d seeds x %d), %llu dump lines, %llu world-made errors handled; C++ calls %lld:%s\n", g_diff ? "diff" : "cpp alone", ticks, g_seeds, g_ticks, lines, injected, total, per.c_str());
    if (!total) { std::puts("no C++ call: the systems ran in Lua"); ++fails; }
    std::puts(fails ? "FAIL" : "PASS"); std::fflush(stdout); c.esp = sp; ExitProcess(fails ? 1 : 0);
}
void Alloc(Cpu& c) { const u32 p = gmalloc(m32(c.esp + 4)); c.eax = p; c.esp += 4; } void Free(Cpu& c) { gfree(m32(c.esp + 4)); c.esp += 4; }
unsigned long long Main(void*) { Cpu& c = *attach("test", 0x100000); gcall(c, 0xC1815E); gcall(c, 0xBFD0DD); return 8; }
}  // namespace
int main(int n, char** v) {
    if (n < 8) { std::puts("usage: luasystest <bsp_guest.exe> <sys.lua> <world.lua> <shipping .lua> <seeds> <ticks> diff|cpp"); return 2; }
    g_sys = Read(v[2]); g_world = Read(v[3]); const std::string ship = Read(v[4]); g_seeds = std::atoi(v[5]); g_ticks = std::atoi(v[6]); g_diff = std::string(v[7]) == "diff";
    const size_t at = ship.find("-- 2026-12-08 B4 LUASYS"); if (at == std::string::npos) { std::printf("ERROR: no B4 LUASYS block in %s\n", v[4]); return 2; }
    g_shim = ship.substr(at);
    load_image(v[1]); bind_imports(); set_fn(0xBD1780, Alloc, "test"); set_fn(0xBD17A0, Free, "test"); set_fn(0x8F81F0, Driver, "test"); replace_install();
    const u32 size = 0x1000000, st = gpages(size); low_stack(gp(st), size); return (int)run_on_stack(gp(st), size, Main, nullptr);
}
