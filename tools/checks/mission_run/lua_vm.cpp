// lua_vm.cpp - the game's own Lua (own/lua64/*.c as they are) as a small program for the checks of the mission scripts: lua_vm script.lua [arguments]
// What differs from the game: pointers inside the objects take 8 bytes (the game: 4), sin / pow and their like come from
// the host's C library. The arithmetic is the game's: 24 bits (a number is a float), so a clock of hours has steps of 1/256 s here, too.
// Built by mission_run.py with g++ or cl.exe into the temp folder; nothing of it goes into the game. Not here: io, package, and most of os / debug.
#include <cfloat>
#include <cassert>
#include <climits>
#include <clocale>
#include <cmath>
#include <cctype>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <emmintrin.h>
using std::isfinite;
using std::isinf;
using std::isnan;
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <sys/mman.h>
#endif
#undef small
#define P32P(T) T *
#define P32
#define size_t unsigned int
#define ptrdiff_t int
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct lua_State;
static void lua64_throw(lua_State* L, int code);
[[noreturn]] static void lua64_stop(const char* text) { printf("VM STOP %s\n", text); fflush(stdout); exit(3); }
static int lua64_callC(lua_State* L, unsigned f);
struct lua_Debug;
static void lua64_callhook(lua_State* L, unsigned hook, lua_Debug* ar);
static void* lua64_alloc(unsigned, void*, void* p, unsigned o, unsigned n);
static void lua64_unprotected(lua_State*, int) {}
static const char* lua64_unprotected_text = "Lua error outside of a protected call";
static double crt2008_pow(double a, double b, unsigned) { return ::pow(a, b); }
#define LUA_CORE
#define LUA_LIB
#define CRT2008_NO 1
#ifndef _MSC_VER
#define luaall_c
#include "luaconf.h"
#undef LUAI_DATA
#define LUAI_DATA extern
#endif
#include "vm64_num.c"
#include "lapi.c"
#include "lcode.c"
#include "ldebug.c"
#include "ldo.c"
#include "ldump.c"
#include "lfunc.c"
#include "lgc.c"
#include "llex.c"
#include "lmem.c"
#include "lobject.c"
#include "lopcodes.c"
#include "lparser.c"
#include "lstate.c"
#include "lstring.c"
#include "ltable.c"
#include "ltm.c"
#include "lundump.c"
#include "lvm.c"
#include "lzio.c"
#include "lauxlib.c"
#include "lbaselib.c"
#include "lstrlib.c"
#include "ltablib.c"
#include "lmathlib.c"
#undef next

// the memory of the scripts: below 4 GB as in the game (ldo.c counts with 32-bit addresses); blocks of a power of two, given back to the list of their size
static char* const kPool = (char*)0x20000000;
constexpr unsigned kPoolBytes = 1u << 30;
static void* lua64_alloc(unsigned, void*, void* p, unsigned o, unsigned n) {
    static void* freed[32];
    static unsigned used;
    const auto power = [](unsigned bytes) { unsigned b = 4; while ((1u << b) < bytes) ++b; return b; };
    if (p && o && n && power(o) == power(n)) return p;
    void* block = nullptr;
    if (n) {
        const unsigned b = power(n);
        if (freed[b]) { block = freed[b]; memcpy(&freed[b], block, 8); }
        else if (used + (1u << b) > kPoolBytes) return nullptr;
        else { block = kPool + used; used += 1u << b; }
        if (p && o) memcpy(block, p, o < n ? o : n);
    }
    if (p && o) { const unsigned b = power(o); memcpy(p, &freed[b], 8); freed[b] = p; }
    return block;
}

struct lua_longjmp { lua_longjmp* previous; int status; };
struct LuaError { lua_longjmp* to; };
static void lua64_throw(lua_State* L, int code) { L->errorJmp->status = code; throw LuaError{L->errorJmp}; }
int luaD_rawrunprotected(lua_State* L, Pfunc f, void* ud) {
    lua_longjmp j{L->errorJmp, 0};
    L->errorJmp = &j;
    try { f(L, ud); } catch (const LuaError& e) { if (e.to != &j) throw; }
    L->errorJmp = j.previous;
    return j.status;
}

typedef int (*Native)(lua_State*);
struct NativeRow { unsigned va; Native fn; };
static int traceback(lua_State* L) {                                          // debug.traceback([message]): the names and lines, one call a line
    std::string out = lua_isstring(L, 1) ? lua_tostring(L, 1) : "";
    lua_Debug ar;
    for (int level = 1; level < 14 && lua_getstack(L, level, &ar); ++level) {
        lua_getinfo(L, "Sln", &ar);
        char row[300];
        snprintf(row, sizeof row, " < %s:%d %s", (const char*)ar.short_src, ar.currentline, ar.name ? (const char*)ar.name : "?");
        out += row;
    }
    lua_pushlstring(L, out.data(), (unsigned)out.size());
    return 1;
}
static int print(lua_State* L) {
    const int n = lua_gettop(L);
    lua_getglobal(L, "tostring");
    for (int i = 1; i <= n; ++i) {
        lua_pushvalue(L, -1); lua_pushvalue(L, i); lua_call(L, 1, 1);
        printf("%s%s", i > 1 ? "\t" : "", lua_tostring(L, -1) ? lua_tostring(L, -1) : "?");
        lua_pop(L, 1);
    }
    putchar('\n');
    return 0;
}
static int loadfile(lua_State* L) {
    const char* name = luaL_checkstring(L, 1);
    FILE* f = fopen(name, "rb");
    if (!f) { lua_pushnil(L); lua_pushfstring(L, "cannot open %s", name); return 2; }
    std::string text; char part[65536];
    for (unsigned n; (n = (unsigned)fread(part, 1, sizeof part, f)) != 0;) text.append(part, n);
    fclose(f);
    if (text.rfind("\xEF\xBB\xBF", 0) == 0) text.erase(0, 3);
    if (luaL_loadbuffer(L, text.data(), (unsigned)text.size(), (std::string("@") + name).c_str()) == 0) return 1;
    lua_pushnil(L); lua_insert(L, -2);
    return 2;
}
// vm_globals(function): every place in it, and in the functions written inside it, that names a global: { line of its function, "set" / "get", name, line }
static void walkGlobals(lua_State* L, const Proto* p, int& n) {
    for (int i = 0; i < p->sizecode; ++i) {
        const Instruction c = p->code[i];
        const OpCode op = GET_OPCODE(c);
        if (op != OP_GETGLOBAL && op != OP_SETGLOBAL) continue;
        lua_newtable(L);
        lua_pushinteger(L, p->linedefined); lua_rawseti(L, -2, 1);
        lua_pushstring(L, op == OP_SETGLOBAL ? "set" : "get"); lua_rawseti(L, -2, 2);
        lua_pushstring(L, svalue(&p->k[GETARG_Bx(c)])); lua_rawseti(L, -2, 3);
        lua_pushinteger(L, p->lineinfo ? p->lineinfo[i] : 0); lua_rawseti(L, -2, 4);
        lua_rawseti(L, -2, ++n);
    }
    for (int i = 0; i < p->sizep; ++i) walkGlobals(L, p->p[i], n);
}
static int globals(lua_State* L) {
    luaL_checktype(L, 1, LUA_TFUNCTION);
    const Closure* f = clvalue(L->base);
    if (f->c.isC) return luaL_error(L, "vm_globals: a function of a script was wanted");
    const Proto* p = f->l.p;
    int n = 0;
    lua_newtable(L);
    walkGlobals(L, p, n);
    return 1;
}
static unsigned g_budget;                                                     // instructions left for this call, in thousands; 0 = no limit
static int budget(lua_State* L) { g_budget = (unsigned)luaL_checknumber(L, 1); return 0; }
static void lua64_callhook(lua_State* L, unsigned, lua_Debug*) { if (g_budget && --g_budget == 0) luaL_error(L, "endless loop (instruction budget used up)"); }
static int leave(lua_State* L) { fflush(stdout); exit((int)luaL_optinteger(L, 1, 0)); }
static int clock_(lua_State* L) { lua_pushnumber(L, (double)clock() / CLOCKS_PER_SEC); return 1; }
static const NativeRow kNative[] = {
#include "natives.inc"
{1, &math_pow}, {2, &traceback}, {3, &print}, {4, &loadfile}, {5, &budget}, {6, &leave}, {7, &clock_}, {8, &globals},
};
static int lua64_callC(lua_State* L, unsigned f) {
    static Native table[0x6000];
    static bool made = false;
    if (!made) { made = true; for (const NativeRow& r : kNative) table[r.va < 16 ? r.va : r.va - 0xA61600 + 16] = r.fn; }
    const unsigned at = f < 16 ? f : f - 0xA61600 + 16;
    if (at >= 0x6000 || !table[at]) lua64_stop("a C function without an address");
    return table[at](L);
}
static unsigned address(Native fn) { for (const NativeRow& r : kNative) if (r.fn == fn) return r.va; lua64_stop("a library function that natives.inc does not list"); }
struct Entry { const char* name; Native fn; };
static void library(lua_State* L, const char* name, std::initializer_list<Entry> rows) {      // name 0: globals
    if (name) { lua_newtable(L); lua_pushvalue(L, -1); lua_setglobal(L, name); } else lua_pushvalue(L, LUA_GLOBALSINDEX);
    for (const Entry& e : rows) { lua_pushcclosure(L, address(e.fn), 0); lua_setfield(L, -2, e.name); }
}

int main(int argc, char** argv) {
    if (argc < 2) return puts("lua_vm script.lua [arguments]"), 2;
    // two constant objects of the exe that the sources name by address: an empty table node and the nil object, all zero
#ifdef _WIN32
    if (!VirtualAlloc((void*)0xD50000, 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) lua64_stop("no memory at 0xD50000");
    if (!VirtualAlloc(kPool, kPoolBytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) lua64_stop("no memory for the pool");
#else
    if (mmap((void*)0xD58000, 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void*)0xD58000) lua64_stop("no memory at 0xD58000");
    if (mmap(kPool, kPoolBytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0) != kPool) lua64_stop("no memory for the pool");
#endif
    lua_State* L = lua_newstate(0, nullptr);
    if (!L) lua64_stop("no state");
    lua_pushvalue(L, LUA_GLOBALSINDEX); lua_setglobal(L, "_G");
    lua_pushliteral(L, "Lua 5.1"); lua_setglobal(L, "_VERSION");
    library(L, nullptr, {{"assert", luaB_assert}, {"collectgarbage", luaB_collectgarbage}, {"error", luaB_error}, {"gcinfo", luaB_gcinfo}, {"getfenv", luaB_getfenv},
        {"getmetatable", luaB_getmetatable}, {"loadfile", loadfile}, {"load", luaB_load}, {"loadstring", luaB_loadstring}, {"next", luaB_next}, {"pcall", luaB_pcall},
        {"print", print}, {"rawequal", luaB_rawequal}, {"rawget", luaB_rawget}, {"rawset", luaB_rawset}, {"select", luaB_select}, {"setfenv", luaB_setfenv},
        {"setmetatable", luaB_setmetatable}, {"tonumber", luaB_tonumber}, {"tostring", luaB_tostring}, {"type", luaB_type}, {"unpack", luaB_unpack}, {"xpcall", luaB_xpcall},
        {"vm_budget", budget}, {"vm_globals", globals}});
    lua_pushcclosure(L, address(ipairsaux), 0); lua_pushcclosure(L, address(luaB_ipairs), 1); lua_setglobal(L, "ipairs");
    lua_pushcclosure(L, address(luaB_next), 0); lua_pushcclosure(L, address(luaB_pairs), 1); lua_setglobal(L, "pairs");
    library(L, "coroutine", {{"create", luaB_cocreate}, {"resume", luaB_coresume}, {"running", luaB_corunning}, {"status", luaB_costatus}, {"wrap", luaB_cowrap}, {"yield", luaB_yield}});
    library(L, "table", {{"concat", tconcat}, {"foreach", foreach}, {"foreachi", foreachi}, {"getn", getn}, {"maxn", maxn}, {"insert", tinsert}, {"remove", tremove}, {"setn", setn}, {"sort", sort}});
    library(L, "math", {{"abs", math_abs}, {"acos", math_acos}, {"asin", math_asin}, {"atan2", math_atan2}, {"atan", math_atan}, {"ceil", math_ceil}, {"cos", math_cos}, {"cosh", math_cosh},
        {"deg", math_deg}, {"exp", math_exp}, {"floor", math_floor}, {"fmod", math_fmod}, {"mod", math_fmod}, {"frexp", math_frexp}, {"ldexp", math_ldexp}, {"log10", math_log10}, {"log", math_log},
        {"max", math_max}, {"min", math_min}, {"modf", math_modf}, {"pow", math_pow}, {"rad", math_rad}, {"sin", math_sin}, {"sinh", math_sinh}, {"sqrt", math_sqrt}, {"tan", math_tan}, {"tanh", math_tanh}});
    lua_pushnumber(L, 3.14159265358979323846); lua_setfield(L, -2, "pi"); lua_pushnumber(L, HUGE_VAL); lua_setfield(L, -2, "huge");
    library(L, "os", {{"exit", leave}, {"clock", clock_}});
    library(L, "debug", {{"traceback", traceback}});
    library(L, "string", {{"byte", str_byte}, {"char", str_char}, {"find", str_find}, {"format", str_format}, {"gfind", gfind_nodef}, {"gmatch", gmatch}, {"gsub", str_gsub}, {"len", str_len},
        {"lower", str_lower}, {"match", str_match}, {"rep", str_rep}, {"reverse", str_reverse}, {"sub", str_sub}, {"upper", str_upper}});
    lua_newtable(L); lua_pushliteral(L, ""); lua_pushvalue(L, -2); lua_setmetatable(L, -2); lua_pop(L, 1);        // "abc":len()
    lua_getglobal(L, "string"); lua_setfield(L, -2, "__index");
    lua_settop(L, 0);
    lua_newtable(L);
    for (int i = 2; i < argc; ++i) { lua_pushstring(L, argv[i]); lua_rawseti(L, -2, i - 1); }
    lua_setglobal(L, "arg");
    lua_sethook(L, 8, LUA_MASKCOUNT, 1000);
    lua_pushcclosure(L, 2, 0);
    lua_pushcclosure(L, 4, 0); lua_pushstring(L, argv[1]);
    if (lua_pcall(L, 1, 2, 1) || lua_isnil(L, -2)) { printf("VM ERROR %s\n", lua_tostring(L, -1)); return 1; }
    lua_pop(L, 1);
    const int bad = lua_pcall(L, 0, 0, 1);
    if (bad) printf("VM ERROR %s\n", lua_tostring(L, -1) ? lua_tostring(L, -1) : "(no text)");
    fflush(stdout);
    return bad ? 1 : 0;
}
