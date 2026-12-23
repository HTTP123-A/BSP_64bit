// lua_host.cpp - see lua_host.h. The Lua under test is the shipped source, compiled with the same switches; only the calls out of it end here.
#include "lua_host.h"
#include "heap_scan.h"
#include "own/lua64.cpp"
#undef next                                                                   // a macro of lzio.h

// ---- the runtime that lua64.cpp asks for
namespace x32 {
__declspec(thread) u32 g_fs;
namespace {
Cpu g_cpu;
u32 g_heapAt, g_heapEnd;
u32 g_free[17];                                                              // blocks given back, by power of two
lua_host::Function g_functions[64];
u32 g_functionCount;
constexpr u32 kHeap = 0x20000000, kHeapBytes = 64u << 20, kFunctions = 0x2F000000, kPoolTake = 0xBD1780, kPoolGive = 0xBD17A0;

u32 power(u32 bytes) { u32 p = 4; while ((1u << p) < bytes + 8) ++p; return p; }
u32 take(u32 bytes) {
    const u32 p = power(bytes);
    u32 at = p < 17 ? g_free[p] : 0;
    if (at) g_free[p] = m32(at + 8);
    else {
        if (g_heapAt + (1u << p) > g_heapEnd) gstop(&g_cpu, "the test's heap is full");
        at = g_heapAt;
        g_heapAt += 1u << p;
    }
    m32(at) = p;
    return at + 8;
}
void give(u32 block) {
    if (!block) return;
    const u32 at = block - 8, p = m32(at);
    memset(gp(block), 0xDD, (1u << p) - 8);
    if (p < 17) { m32(block) = g_free[p]; g_free[p] = at; }
}
}  // namespace
Cpu* cur() { return &g_cpu; }
void glog(const char* format, ...) {                                         // own/lua64.cpp logs an unprotected error (B20.9) before its STOP
    va_list list;
    va_start(list, format);
    printf("log: ");
    vprintf(format, list);
    va_end(list);
    printf("\n");
}
void gstop(Cpu*, const char* format, ...) {
    va_list list;
    va_start(list, format);
    vprintf(format, list);
    va_end(list);
    printf("\n");
    fflush(stdout);
    _exit(2);
}
namespace { Rep* g_rows; lua_host::GameFunction g_game; }
bool rep_own(Rep*) { return true; }
Rep::Rep(u32 v, const char* m, const char* n, Fn f) : va(v), module(m), name(n), fn(f), next(g_rows) { g_rows = this; }      // the rows linked into the test: lua64.cpp, effect_rows_test.cpp
void reg_fn(const char* module, u32 at, Fn f, const char* name) { new Rep(at, module, name, f); }
Fn core_fn(u32) { return nullptr; }                                          // the exe's own text: not here
u32 import_address(const char*, const char*) { return 0; }
u32 gcall(Cpu&, u32, std::initializer_list<u32>, u32, u32) { gstop(nullptr, "an unwind through game frames: the test has none"); }
void call(Cpu& c, u32 target) {
    const u32 arguments = c.esp + 4;                                         // above the return address
    if (target == kPoolTake) { c.eax = take(m32(arguments)); c.esp += 4; return; }
    if (target == kPoolGive) { give(m32(arguments)); c.esp += 4; return; }
    if (target - kFunctions < g_functionCount) { const u32 sp = c.esp; c.eax = g_functions[target - kFunctions](c.ecx); c.esp = sp + 4; return; }
    if (g_game) {                                                              // a thiscall or cdecl function of the stand-in: one argument at most
        u32 result = 0;
        const int popped = g_game(target, c.ecx, m32(arguments), result);
        if (popped >= 0) { c.eax = result; c.esp += 4 + popped; return; }
    }
    for (Rep* row = g_rows; row; row = row->next)
        if (row->va == target) { row->fn(c); return; }
    gstop(&c, "call of %08X: the test has no such function", target);
}
}  // namespace x32
#undef size_t
#undef ptrdiff_t

// ---- the views of heap_scan.h are the layouts of this Lua
namespace lua_heap = script::lua_heap;
#define SAME(View, field, type, member) static_assert(offsetof(lua_heap::View, field) == offsetof(lua64::type, member))
static_assert(sizeof(lua_heap::Legacy32_Value) == sizeof(lua64::TValue) && sizeof(lua_heap::Legacy32_Node) == sizeof(lua64::Node));
SAME(Legacy32_Value, type, TValue, tt);
SAME(Legacy32_Node, key, Node, i_key);
SAME(Legacy32_Object, type, GCheader, tt);
SAME(Legacy32_Table, sizePower, Table, lsizenode);
SAME(Legacy32_Table, array, Table, array);
SAME(Legacy32_Table, node, Table, node);
SAME(Legacy32_Table, arraySize, Table, sizearray);
SAME(Legacy32_Function, flags, CClosure, isC);
SAME(Legacy32_Function, sizePower, CClosure, nupvalues);
static_assert(offsetof(lua64::CClosure, upvalue) == 0x18);
SAME(Legacy32_UpValue, place, UpVal, v);
SAME(Legacy32_Userdata, bytes, Udata, uv.len);
static_assert(sizeof(lua_heap::Legacy32_Userdata) == sizeof(lua64::Udata));
SAME(Legacy32_Proto, constants, Proto, k);
SAME(Legacy32_Proto, constantCount, Proto, sizek);
SAME(Legacy32_State, top, lua_State, top);
SAME(Legacy32_State, global, lua_State, l_G);
SAME(Legacy32_State, stack, lua_State, stack);
SAME(Legacy32_State, environment, lua_State, env);
SAME(Legacy32_Global, objects, global_State, rootgc);
static_assert(sizeof(lua64::TString) == 16 && LUA_TUPVAL == lua_heap::kUpValue && LUA_TPROTO == lua_heap::kProto);

namespace lua_host {
using lua64::lua_State;
namespace {
lua_State* state(State at) { return x32::gp<lua_State>(at); }
bool mapLow(x32::u32 at, x32::u32 bytes) { return VirtualAlloc(x32::gp(at), bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) == x32::gp(at); }
}  // namespace

LONG CALLBACK onFault(EXCEPTION_POINTERS* fault) {
    if (fault->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    printf("FAIL a fault at address %llX, code +%llX\n", (unsigned long long)fault->ExceptionRecord->ExceptionInformation[1], (unsigned long long)fault->ContextRecord->Rip - (unsigned long long)GetModuleHandleA(nullptr));
    fflush(stdout);
    _exit(1);
}
State open() {
    if (!x32::g_heapAt) {
        AddVectoredExceptionHandler(1, onFault);
        // the fixed nil object of the exe lies in its constants (D583A0); then variables that the LuaObject rows look at
        if (!mapLow(x32::kHeap, x32::kHeapBytes) || !mapLow(0xD50000, 0x10000) || !mapLow(0x1090000, 0x10000) || !mapLow(0x1230000, 0x30000)) x32::gstop(nullptr, "no memory at the addresses of the game");
        x32::g_cpu.esp = x32::kHeap + 0x100000;                               // the first MB: guest stack, thread block
        x32::g_cpu.cw = 0x27F;
        x32::g_fs = x32::kHeap;
        x32::g_heapAt = x32::kHeap + 0x200000;
        x32::g_heapEnd = x32::kHeap + x32::kHeapBytes;
    }
    lua64::vm64_pc = 53;
    return x32::h32(lua64::lua_newstate(0xA6A1D0, nullptr));
}
void openBase(State at) {                                                     // functions of the shipped lbaselib.c, by the addresses of natives.inc
    const struct { const char* name; x32::u32 address; } kBase[] = {{"type", 0xA66660}, {"assert", 0xA66990}, {"pcall", 0xA66B00}, {"error", 0xA66220}};
    for (const auto& one : kBase) {
        lua64::lua_pushcclosure(state(at), one.address, 0);
        lua64::lua_setfield(state(at), LUA_GLOBALSINDEX, one.name);
    }
}
void close(State at) { lua64::lua_close(state(at)); }
void setGame(GameFunction function) { x32::g_game = function; }
std::uint32_t guestBlock(std::uint32_t bytes) { return x32::take(bytes); }
void freeBlock(std::uint32_t at) { x32::give(at); }
const char* run(State at, const char* text) {
    lua_State* const L = state(at);
    if (lua64::luaL_loadbuffer(L, text, (unsigned)strlen(text), "test") == 0 && lua64::lua_pcall(L, 0, 0, 0) == 0) return nullptr;
    return lua64::lua_tolstring(L, -1, nullptr);
}
void bind(State at, const char* name, Function function) {
    x32::g_functions[x32::g_functionCount] = function;
    lua64::lua_pushcclosure(state(at), x32::kFunctions + x32::g_functionCount++, 0);
    lua64::lua_setfield(state(at), LUA_GLOBALSINDEX, name);
}
double number(State at, const char* name) {
    lua64::lua_getfield(state(at), LUA_GLOBALSINDEX, name);
    const double value = lua64::lua_type(state(at), -1) == LUA_TNUMBER ? lua64::lua_tonumber(state(at), -1) : -1;
    lua64::lua_settop(state(at), -2);
    return value;
}
std::uint32_t pointer(State at, int argument) {
    return lua64::lua_type(state(at), argument) == LUA_TLIGHTUSERDATA ? x32::h32(lua64::lua_touserdata(state(at), argument)) : 0;
}
std::uint32_t pointerField(State at, int argument, const char* name) {
    lua64::lua_getfield(state(at), argument, name);
    const std::uint32_t word = pointer(at, -1);
    lua64::lua_settop(state(at), -2);
    return word;
}
void pushPointer(State at, std::uint32_t word) { lua64::lua_pushlightuserdata(state(at), x32::gp(word)); }
void pushNumber(State at, double value) { lua64::lua_pushnumber(state(at), value); }
void pushTable(State at) { lua64::lua_createtable(state(at), 0, 0); }
void setField(State at, const char* name) { lua64::lua_setfield(state(at), -2, name); }
void setGlobal(State at, const char* name) { lua64::lua_setfield(state(at), LUA_GLOBALSINDEX, name); }
void pop(State at) { lua64::lua_settop(state(at), -2); }
void collect(State at) { lua64::lua_gc(state(at), LUA_GCCOLLECT, 0); }
void pushThreadWith(State at, std::uint32_t word) { lua64::lua_pushlightuserdata(lua64::lua_newthread(state(at)), x32::gp(word)); }
void pushClosureWith(State at, std::uint32_t word) {
    pushPointer(at, word);
    lua64::lua_pushcclosure(state(at), x32::kFunctions, 1);
}
void pushUserdata(State at, std::uint32_t word) { x32::gp<std::uint32_t>(x32::h32(lua64::lua_newuserdata(state(at), 8)))[1] = word; }
}  // namespace lua_host
