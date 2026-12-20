#include "setup.h"
// zerocase1219 19.12: start states for the lua64 rows (the Lua 5.1 library the game links, built __fastcall /Gr) that ran 0 real cases.
// Why they had none: the judge already owns a RUNNING script state made by the exe's own code (rt.cpp open_lua: g_lua.L, globals, tables, functions, strings, values of
// every kind in g_lua.vals), but it only hands it to rows that call the LuaObject constructor B66C00 with ecx (world.cpp). The library rows take the state as their
// FIRST argument (ecx, or the first stack word for the vararg cdecl ones); with a made-up 0x400-byte pool object there the exe faults in luaH_* / luaS_* (A6FD74, A6FE14:
// 23 of the 35 rows) or runs for ever. Here: the real state in ecx, 0..6 real values of every kind on its stack (top set like world.cpp does for script rows), and the
// other arguments in their real ranges (stack indexes 1..n / -1..-n / the pseudo indexes, key texts, chunk texts that load and that do not).
// Rows that end in lua_error (luaD_throw -> no errorJmp -> panic -> exit) are judged as 'never returned' cases on both sides.
namespace ori {
namespace zl {
static u32 m(u32 a) { touch(a, 4); return *(u32*)(uintptr_t)a; }
static std::vector<u32> of_kind(u32 tt) { std::vector<u32> v; for (u32 i = 0; i < g_lua.vals.size(); ++i) if (g_lua.vals[i][2] == tt) v.push_back(i); return v; }
static void put_value(u32 at, u32 i) { touch(at, 16); std::memcpy((void*)(uintptr_t)at, g_lua.vals[i % g_lua.vals.size()].data(), 16); }
// n values on the stack of the state; 'first' (a value index, or -1) goes to slot 1 when given. Returns n.
static u32 stack(u32 n, int first = -1, int second = -1) {
    const u32 L = g_lua.L, b = m(L + 0xC); touch(L, 64);
    for (u32 i = 0; i < n; ++i) put_value(b + 16 * i, i == 0 && first >= 0 ? (u32)first : i == 1 && second >= 0 ? (u32)second : random((u32)g_lua.vals.size()));
    set(L + 8, b + 16 * n); return n;
}
static int pick(u32 tt) { const auto v = of_kind(tt); return v.empty() ? -1 : (int)v[random((u32)v.size())]; }
static u32 index(u32 n) {   // a valid stack index of the current frame, or a pseudo index (globals -10002, registry -10000), now and then an empty slot above top
    const u32 k = random(10); if (n && k < 4) return 1 + random(n); if (n && k < 7) return (u32)-(int)(1 + random(n)); if (k == 7) return (u32)-10002; if (k == 8) return (u32)-10000; return n + 1;
}
static const char* key() { static const char* K[] = {"ID", "Name", "x", "a", "Party", "Type", "KEEP", "nope", ""}; return K[random(9)]; }
static const char* chunk() { static const char* C[] = {"return 1 + 1", "local t = {1, 2, 3} return #t", "x = (", "return KEEP[1]", "", "local a, b = ... return b", "error('in chunk')", "for i = 1, 3 do end"}; return C[random(8)]; }
static bool ready() { return g_lua.L && !g_lua.vals.empty(); }
using Fn = void (*)(x32::Cpu&, u32);
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
// lua_CFunction rows (base, string, table, math library): int f(lua_State* L), L in ecx, arguments on the Lua stack
static void cfunction(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; const u32 k = random(4); stack(random(6), k == 0 ? pick(5) : k == 1 ? pick(4) : k == 2 ? pick(3) : -1); }
// lua_gettable / lua_settable (L, idx): key (and value) on top
static void tableidx(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; const u32 n = 1 + stack(1 + random(5), pick(5)); stack(n, pick(5)); c.edx = index(n); }
// lua_setfield (L, idx, k): value on top, key text in arg 1
static void setfield(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; const u32 n = stack(1 + random(5), pick(5)); c.edx = index(n); arg(1) = text(key()); }
// lua_call (L, nargs, nresults): a function and nargs values on top
static void luacall(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; const u32 na = random(3), n = stack(1 + na + random(2)); const int f = random(4) ? pick(6) : -1; if (f >= 0) put_value(m(g_lua.L + 8) - 16 * (na + 1), (u32)f); c.edx = na; arg(1) = random(3) ? random(3) : (u32)-1; }
// lua_resume (L, narg): the main state (status 0, ci = base_ci after open_lua's call) with a function and narg values on top
static void resume(x32::Cpu& c, u32) { luacall(c, 0); arg(1) = 0; }
// lua_error (L): an error value on top
static void error(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; stack(1 + random(3), pick(4)); }
// luaL_error (L, fmt, ...) cdecl
static void lerror(x32::Cpu& c, u32) { if (!ready()) return; stack(random(3)); arg(1) = g_lua.L; arg(2) = text(random(2) ? "bad %s at %d" : "plain"); arg(3) = text("thing"); arg(4) = random(100); }
// luaL_argerror / luaL_typerror (L, narg, text)
static void argerror(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; const u32 n = stack(1 + random(4)); c.edx = 1 + random(n + 1); arg(1) = text(random(2) ? "number expected" : "table"); }
// luaL_checkudata (L, ud, tname)
static void checkudata(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; const u32 n = stack(1 + random(4), pick(7)); c.edx = index(n); arg(1) = text(random(2) ? "Entity" : "Vector3"); }
// luaL_loadbuffer (L, buff, sz, name) / luaL_loadstring (L, s) / lua_load (L, reader = getS A6A140, data = LoadS {s, size}, chunkname)
static void loadbuffer(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; stack(random(3)); const char* t = chunk(); c.edx = text(t); arg(1) = (u32)std::strlen(t); arg(2) = text(random(2) ? "=chunk" : "@universe/x.lua"); }
static void loadstring(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; stack(random(3)); c.edx = text(chunk()); }
static void load(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; stack(random(3)); const char* t = chunk(); const u32 ls = empty(8); set(ls, text(t)); set(ls + 4, (u32)std::strlen(t)); c.edx = 0xA6A140; arg(1) = ls; arg(2) = text("=chunk"); }
// lua_newstate (f = l_alloc A6A1D0, ud): what luaL_newstate A6A260 passes
static void newstate(x32::Cpu& c, u32) { c.ecx = 0xA6A1D0; c.edx = 0; }
// lua_close (L): the real state
static void close(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; stack(random(3)); }
// game rows that take the state: MissionSave_EncodeTableByIntKey (L in ecx, table index in edx), ReconTables_Install ([[game E188A8] + 1A08] = the script owner, [owner + 4] = L)
static void encode(x32::Cpu& c, u32) { if (!ready()) return; c.ecx = g_lua.L; const u32 n = stack(1 + random(4), pick(5)); c.edx = random(4) ? 1 : index(n); }
[[maybe_unused]] static void install(x32::Cpu&, u32) { if (!ready()) return; u32 g = m(0xE188A8); if (!readable(g) || !readable(g + 0x1A0C)) { g = object(0x2400); set(0xE188A8, g); }   /* a made-up word there (5, -1) is no object: the judge itself died writing to it */ touch(g + 0x1A08, 4); set(g + 0x1A08, g_lua.owner); stack(random(3)); }
static Many m1({0x00A619A0, 0x00A61820, 0x00A61F60, 0x00A62170, 0x00A63000, 0x00A63210, 0x00A655F0, 0x00A65690, 0x00A65800, 0x00A66220, 0x00A66430, 0x00A666E0, 0x00A66770,
                0x00A66920, 0x00A66B00, 0x00A66E50, 0x00A66ED0, 0x00A66FD0}, cfunction);
static Many m2({0x00A67C20, 0x00A67E10}, tableidx);
static Many m3({0x00A67E40}, setfield);
static Many m4({0x00A68090}, luacall);
static Many m5({0x00A69670}, resume);
static Many m6({0x00A68390}, error);
static Many m7({0x00A698B0}, lerror);
static Many m8({0x00A6A290, 0x00A6A340}, argerror);
static Many m9({0x00A6A3C0}, checkudata);
static Many m10({0x00A6A160}, loadbuffer);
static Many m11({0x00A6A190}, loadstring);
static Many m12({0x00A681F0}, load);
static Many m13({0x00A68950}, newstate);
static Many m14({0x00A68A90}, close);
static Many m15({0x006B3130}, encode);
// ReconTables_Install (00803A40) is NOT given 'install': with the real owner in [game + 1A08] the judge process itself dies (signal 11 at host address D0A864 = an exe .rdata
// address used as a host pointer outside a run); left for the judge owner, see faultsim_data/triage/zerocase_1219.tsv.
}
}
