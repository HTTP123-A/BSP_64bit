// Lua bridge (see luabridge.h). Evidence for every address in lua51.h.
#include "ultra.h"
#include "luabridge.h"
#include <cstring>
#include <windows.h>

namespace ultra::lua {
static HostC g_host[96]; static CFunction g_guest[96]; static int g_hosts;
template <int K> static void Entry(x32::Cpu& c) { const x32::u32 sp = c.esp; const int r = g_host[K](reinterpret_cast<State*>(static_cast<uintptr_t>(c.ecx))); c.eax = static_cast<x32::u32>(r); c.esp = sp + 4; }
template <int... K> static x32::Fn Pick(int k, std::integer_sequence<int, K...>) { static const x32::Fn all[] = {&Entry<K>...}; return all[k]; }
CFunction lua_fn(HostC f) {
    for (int i = 0; i < g_hosts; ++i) if (g_host[i] == f) return g_guest[i];
    if (g_hosts == 96) { Log("luab: no room for another Lua function"); return g_guest[0]; }
    g_host[g_hosts] = f; return g_guest[g_hosts++] = CFunction(x32::host_fn("lua function", Pick(g_hosts, std::make_integer_sequence<int, 96>())));
}
}
namespace ultra::luab {
namespace {
constexpr int kMax = 64;
lua::Reg g_regs[kMax + 1];      // null-terminated luaL_Reg array
int g_n;
void (*g_onNew[8])();
int g_nOnNew;
uint32_t g_states;
const char kVersion[] = "bsp_ultra msl2c (08/12)";

// Lua sandbox (L 09/12, coordinator security request): the game's commandhelpers.lua luaMissionCompletedNew runs
// os.execute("sus_prog.exe"), an unknown exe in the game folder. With [lua] sandbox=1 (default) os.execute, os.exit,
// io.popen and package.loadlib are replaced by stubs that log and fail, in every Lua state (they are all opened through
// this luaL_register hook: os 0xA6419A, io 0xA6530E, package 0xC2FFC9).
bool g_sandbox;
long g_blocked;
void LogBlocked(lua::State* L, const char* what) {
    const char* arg = lua::type(L, 1) == 4 ? lua::tolstring(L, 1, nullptr) : nullptr;   // 4 = LUA_TSTRING
    char a[160] = {};
    if (arg) { strncpy(a, arg, sizeof a - 1); }
    const long n = InterlockedIncrement(&g_blocked);
    if (n <= 200) Log("lua sandbox: blocked %s(%s%s%s)", what, arg ? "\"" : "", arg ? a : "", arg ? "\"" : "");
}
int __fastcall BlockedExecute(lua::State* L) {   // os.execute: no shell, fail with exit status 1
    LogBlocked(L, "os.execute");
    lua::pushnumber(L, lua::gettop(L) == 0 ? 0.0 : 1.0);   // os.execute() = "is a shell there": 0 = no
    return 1;
}
int __fastcall BlockedExit(lua::State* L) { LogBlocked(L, "os.exit"); return 0; }
int __fastcall BlockedNilMsg(lua::State* L, const char* what) {
    LogBlocked(L, what);
    lua::pushnil(L);
    lua::pushstring(L, "blocked by bsp_ultra lua sandbox");
    return 2;
}
int __fastcall BlockedPopen(lua::State* L) { return BlockedNilMsg(L, "io.popen"); }
int __fastcall BlockedLoadlib(lua::State* L) {
    const int r = BlockedNilMsg(L, "package.loadlib");
    lua::pushstring(L, "absent");
    return r + 1;
}
void SetStub(lua::State* L, const char* name, lua::HostC fn) {   // library table on top of the stack
    lua::pushcclosure(L, lua::lua_fn(fn), 0);
    lua::setfield(L, -2, name);
}

void OpenUltra(lua::State* L) {
    if (g_n == 0 && g_nOnNew == 0) return;   // sandbox only: no Ultra table
    for (int i = 0; i < g_nOnNew; ++i) g_onNew[i]();
    lua::openlib(L, "Ultra", g_regs, 0);          // creates global table Ultra (and _LOADED.Ultra), leaves it on the stack
    lua::pushstring(L, kVersion);
    lua::setfield(L, -2, "version");
    lua::settop(L, -2);                           // pop Ultra: luaopen_math continues with the math table on top
    if (++g_states <= 20) Log("luab: Ultra table (%d functions) registered in Lua state %p (#%u)", g_n, static_cast<void*>(L), g_states);
}

// replaces luaL_register: same convention (__fastcall L, libname, l; callee pops 4)
void __fastcall RegisterHook(lua::State* L, const char* libname, const lua::Reg* l) {
    lua::openlib(L, libname, l, 0);   // leaves the library table on top
    if (!libname) return;
    if (strcmp(libname, "math") == 0) OpenUltra(L);
    if (!g_sandbox) return;
    if (strcmp(libname, "os") == 0) { SetStub(L, "execute", &BlockedExecute); SetStub(L, "exit", &BlockedExit); }
    else if (strcmp(libname, "io") == 0) SetStub(L, "popen", &BlockedPopen);
    else if (strcmp(libname, "package") == 0) SetStub(L, "loadlib", &BlockedLoadlib);
}
}  // namespace

void Add(const char* name, lua::HostC fn) {
    if (g_n >= kMax) { Log("luab: too many functions (%s)", name); return; }
    g_regs[g_n++] = {name, lua::lua_fn(fn)};
    g_regs[g_n] = {nullptr, nullptr};
}

void OnNewState(void (*fn)()) {
    if (g_nOnNew < 8) g_onNew[g_nOnNew++] = fn;
}

void Sandbox() { g_sandbox = true; }
long SandboxBlocked() { return g_blocked; }

bool Install() {
    static bool done, ok;
    if (done) return ok;
    done = true;
    ok = HookJmp("luab luaL_register", lua::kLuaLRegister, lua::kLuaLRegisterOrig, sizeof lua::kLuaLRegisterOrig,
                 reinterpret_cast<const void*>(&RegisterHook));
    return ok;
}
}  // namespace ultra::luab
