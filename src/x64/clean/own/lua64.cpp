// lua64.cpp - the game's Lua 5.1.1 as one block of x64 code. Design: lua64_design.txt. Source: own\lua64 (made by make_p4.py from the proved 64-bit port).
// The state stays in guest memory, byte for byte as the exe keeps it, so the parts that still run translated (io, os, debug, opening of the libraries, files)
// work on the same objects. Switch in clean\replace.ini: lua64 (all rows or none).
#include "../../d3d9/frame_audit.h"
#include "x64/reg_common.inc"
#include "own/lua64/has_object.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "shared/va_places.h"
extern "C" {
#include "crt/crt2008_math.h"
}
#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#endif
#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <limits.h>
#include <locale.h>
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <emmintrin.h>
#undef A
#undef M
#undef FPUSH
#undef FPOP
#undef call
#undef small
#undef hyper
#if defined(_MSC_VER)
#define P32 __ptr32 __uptr
#define P32P(T) T * P32              // a pointer field of 4 bytes inside guest objects (make_p4.py writes P32P(T) for "T * P32")
#else
// gcc/clang have no __ptr32: a 4-byte handle that behaves like the pointer (the guest is mapped at its own addresses below 4 GB, as in the
// MSVC build, where __uptr zero-extends the same 32 bits)
template <class T> struct p32 {
    uint32_t v;
    p32() = default;
    p32(T* p) : v(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p))) {}
    template <class U> explicit p32(U* p) : v(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p))) {}
    p32& operator=(T* p) { v = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); return *this; }
    T* get() const { return reinterpret_cast<T*>(static_cast<uintptr_t>(v)); }
    operator T*() const { return get(); }
    template <class U> explicit operator U*() const { return reinterpret_cast<U*>(static_cast<uintptr_t>(v)); }
    template <class I, std::enable_if_t<std::is_integral_v<I>, int> = 0> explicit operator I() const { return static_cast<I>(v); }   // (lu_mem)p: the 32 bits
    T* operator->() const { return get(); }
    T* operator++() { *this = get() + 1; return get(); }                 // the new value, as a pointer: "c ? p : ++q" has one type
    T* operator--() { *this = get() - 1; return get(); }
    T* operator++(int) { T* o = get(); *this = o + 1; return o; }
    T* operator--(int) { T* o = get(); *this = o - 1; return o; }
    p32& operator+=(ptrdiff_t n) { *this = get() + n; return *this; }
    p32& operator-=(ptrdiff_t n) { *this = get() - n; return *this; }
};
#define P32P(T) p32<T>
#endif
#define size_t unsigned int          // as in the exe: lengths in objects, sizes in byte code, limits
#define ptrdiff_t int
struct lua_State;
#include "exe/addresses.h"
// luaL_register of every library the game opens (luaopen_* run translated and reach 0xA6AA00 through K3 or the dispatcher) goes to this function
// when it is set: the Lua bridge (gen_src dll/features/luabridge.cpp RegisterHook, set by subst_own.py) registers the library itself, adds the table
// Ultra after "math" and the sandbox stubs to os / io / package, as the 32-bit DLL's hook on 0xA6AA00 did. Pointers are guest addresses (< 4 GB).
extern "C" void (*lua64_register_hook)(void* L, const char* libname, const void* l);
// told after each library a Lua state opens; there a unit of the port gives the scripts a function the game does not have (lua64_add_function)
extern "C" void (*lua64_library_opened)(void* L, const char* libname);
namespace x32 { void glog(const char* format, ...); }
namespace script_lua_slot_patches { int endDyingTrackers(unsigned guestLo, unsigned guestHi, unsigned hostLo, unsigned hostHi); }   // script/lua_slot_patches.cpp (memguard 24.12)
namespace lua64 {
using x32::Cpu; using x32::u32; using x32::m32;
struct lua_State; struct lua_Debug;
static int lua64_callC(lua_State* L, u32 f);
static void lua64_callhook(lua_State* L, u32 hook, lua_Debug* ar);
static void* lua64_alloc(u32 f, void* ud, void* p, unsigned osize, unsigned nsize);
[[noreturn]] static void lua64_stop(const char* why) { x32::gstop(x32::cur(), "lua64: %s", why); }
[[noreturn]] static void lua64_throw(lua_State* L, int code);
// B20.9 (23.12): an error outside every pcall (lua_call of a chunk run by the engine) stopped the game with only "Lua error outside of a
// protected call": no message, no script line (B20.9 data: deviceclasses.lua indexed nil, every machine stopped at the main menu, nothing logged).
// luaD_throw now calls lua64_unprotected first: the error message and the Lua call list go to guest64.log, the message into the STOP line.
static void lua64_unprotected(lua_State* L, int code);
static char lua64_unprotected_text[1024] = "Lua error outside of a protected call";
#define LUA_CORE
#define LUA_LIB
#if !defined(_MSC_VER)
#define luaall_c                     // gcc/clang: one block, so the core functions are static (MSVC accepts extern-then-static, gcc does not)
#include "lua64/luaconf.h"
#undef LUAI_DATA
#define LUAI_DATA extern             // the data stay declarations (luaall_c would make them definitions without a value)
#endif
#define CRT2008_NO 1
#include "lua64/vm64_num.c"
#include "lua64/lapi.c"
#include "lua64/lcode.c"
#include "lua64/ldebug.c"
#include "lua64/ldo.c"
#include "lua64/ldump.c"
#include "lua64/lfunc.c"
#include "lua64/lgc.c"
#include "lua64/llex.c"
#include "lua64/lmem.c"
#include "lua64/lobject.c"
#include "lua64/lopcodes.c"
#include "lua64/lparser.c"
#include "lua64/lstate.c"
#include "lua64/lstring.c"
#include "lua64/ltable.c"
#include "lua64/ltm.c"
#include "lua64/lundump.c"
#include "lua64/lvm.c"
#include "lua64/lzio.c"
#include "lua64/lauxlib.c"
#include "lua64/lbaselib.c"
#include "lua64/lstrlib.c"
#include "lua64/ltablib.c"
#define CW_ (vm64_pc == 24 ? 0x7Fu : 0x27Fu)
#define sin(x) crt2008_sin(x, CW_)
#define cos(x) crt2008_cos(x, CW_)
#define tan(x) crt2008_tan(x, CW_)
#define asin(x) crt2008_asin(x, CW_)
#define acos(x) crt2008_acos(x, CW_)
#define atan(x) crt2008_atan(x, CW_)
#define atan2(y, x) crt2008_atan2(y, x, CW_)
#define exp(x) crt2008_exp(x, CW_)
#define log(x) crt2008_log(x, CW_)
#define log10(x) crt2008_log10(x, CW_)
#define pow(x, y) crt2008_pow(x, y, CW_)
#define sinh(x) crt2008_sinh(x, CW_)
#define cosh(x) crt2008_cosh(x, CW_)
#define tanh(x) crt2008_tanh(x, CW_)
#define fmod(x, y) lua64_fmod(x, y)
static double lua64_fmod(double x, double y);
#include "lua64/lmathlib.c"
#undef fmod
#undef pow
#undef exp
#undef log
static double lua64_fmod(double x, double y) { return x32::m8(0xBF857A) == 0xE9 && x == x && y == y && fabs(x) <= DBL_MAX && y != 0 ? ::fmod(x, y) : crt2008_fmod(x, y, CW_); }   // EXE_SPEED patch: fprem, exact
static_assert(sizeof(TValue) == 16 && sizeof(Node) == 32 && sizeof(Table) == 32 && sizeof(TString) == 16 && sizeof(Udata) == 24 && sizeof(CallInfo) == 24 && sizeof(Proto) == 76);
static_assert(sizeof(CClosure) == 40 && offsetof(CClosure, upvalue) == 24 && sizeof(LClosure) == 24 && sizeof(UpVal) == 32 && sizeof(LocVar) == 12);
static_assert(sizeof(lua_State) == 0x78 && sizeof(global_State) == 0x100 && offsetof(lua_State, hookmask) == 0x36 && offsetof(lua_State, hook) == 0x40 && offsetof(lua_State, l_gt) == 0x48 && offsetof(lua_State, errorJmp) == 0x70 && offsetof(global_State, panic) == 0x58 && offsetof(global_State, totalbytes) == 0x44 && sizeof(lua_Debug) == 100);

// ---- errors. The exe: longjmp, which first lets the handlers of the game frames in between run (RtlUnwind on the guest's chain). Here: the same unwind, then a
// C++ throw of a type of its own, which takes away the x64 frames. The block that waits for it lies on the guest stack, L->errorJmp holds its address as in the exe
struct lua_longjmp { P32P(lua_longjmp) previous; int status; u32 fs, esp, ebp, ebx, esi, edi, top, df; unsigned short cw; };
struct LuaError { lua_longjmp* to; };
// memguard 24.12: the exe's unwind ends the LuaObjects of every frame it leaves (destructors in the frames' EH tables). The C++ throw runs only the
// destructors C++ knows of: an object in a plain frame block (a generated row's struct { LuaObject part; u8 rest[n]; } v_{}, a port's Env locals)
// stayed in its owner's tracker list with the address of a dead frame, and the next release in that owner moved it (slot -= 1): a write into
// another frame (ASan, CHG01: PrepareClass(317) -> 964790 -> GetByName of nil). So, after the game frames' handlers ran, every object still
// tracked in the frames this error leaves is ended, deepest first, as the exe's unwind would (script/lua_slot_patches.cpp endDyingTrackers).
// The frames left: on the guest stack below the catcher's block j, on the host stack below the catcher's frame (Catcher.host).
struct Catcher { const lua_longjmp* j; uintptr_t host; };
constexpr int kCatchers = 64;
static thread_local Catcher t_catchers[kCatchers];
static thread_local int t_catching;
static void lua64_throw(lua_State* L, int code) {
    Cpu& c = *x32::cur(); lua_longjmp* j = L->errorJmp; j->status = code;
    if (m32(x32::g_fs) != j->fs) { static const u32 unwind = x32::import_address("kernel32", "RtlUnwind"); x32::gcall(c, unwind, {j->fs, 0, 0, 0}); m32(x32::g_fs) = j->fs; }
    volatile char here = 0; uintptr_t host = 0;
    for (int i = (t_catching < kCatchers ? t_catching : kCatchers) - 1; i >= 0 && !host; --i) if (t_catchers[i].j == j) host = t_catchers[i].host;
    const uintptr_t low = reinterpret_cast<uintptr_t>(&here); const bool onLow = host && host <= 0xFFFFFFFFu && low < host;
    const u32 guestHi = static_cast<u32>(reinterpret_cast<uintptr_t>(j));
    if (const int ended = ::script_lua_slot_patches::endDyingTrackers(c.esp < guestHi ? c.esp : guestHi, guestHi, onLow ? u32(low) : 0, onLow ? u32(host) : 0))
        x32::glog("lua64: Lua error %d: %d tracked LuaObject(s) in the frames it leaves ended, as the exe's unwind does", code, ended);
    throw LuaError{j};
}
static int luaD_rawrunprotected(lua_State* L, Pfunc f, void* ud) {
    frameaudit::Timer timer(frameaudit::Lua);
    Cpu& c = *x32::cur(); const u32 sp = c.esp; c.esp = (sp - (u32)sizeof(lua_longjmp) - 16) & ~15u; lua_longjmp* const j = x32::gp<lua_longjmp>(c.esp);
    j->previous = L->errorJmp; j->status = 0; j->fs = m32(x32::g_fs); j->esp = sp; j->ebp = c.ebp; j->ebx = c.ebx; j->esi = c.esi; j->edi = c.edi; j->top = c.top; j->df = c.df; j->cw = c.cw; L->errorJmp = j; const int pc = vm64_pc;
    volatile char frame = 0; const int depth = t_catching++;                 // this frame: the host stack below it is the error's (lua64_throw)
    if (depth < kCatchers) t_catchers[depth] = {j, reinterpret_cast<uintptr_t>(&frame)};
    struct Leave { int depth; ~Leave() { t_catching = depth; } } leave{depth};
    try { f(L, ud); } catch (const LuaError& e) {
        if (e.to != j) throw;                                              // of another Lua state further out
        c.ebp = j->ebp; c.ebx = j->ebx; c.esi = j->esi; c.edi = j->edi; c.top = j->top; c.df = j->df; c.cw = j->cw; vm64_pc = pc;
    }
    const int status = j->status; L->errorJmp = j->previous; c.esp = sp; return status;
}
static void lua64_unprotected(lua_State* L, int code) {
    char number[64]; const char* msg = "(no message)";
    if (code == LUA_ERRMEM) msg = "not enough memory";
    else if (code == LUA_ERRERR) msg = "error in error handling";
    else if ((const TValue*)L->top > (const TValue*)L->base) {
        const TValue* o = (const TValue*)L->top - 1;
        if (ttisstring(o)) msg = svalue(o);
        else if (ttisnumber(o)) { snprintf(number, sizeof number, "%.14g", nvalue(o)); msg = number; }
        else msg = luaT_typenames[ttype(o)];
    }
    snprintf(lua64_unprotected_text, sizeof lua64_unprotected_text, "Lua error outside of a protected call: %s", msg);
    x32::glog("lua64: %s", lua64_unprotected_text);
    lua_Debug ar;
    for (int level = 0; level < 24 && lua_getstack(L, level, &ar); ++level) {
        if (!lua_getinfo(L, "Sln", &ar)) break;
        x32::glog("lua64:   %d: %s:%d %s %s", level, ar.short_src, ar.currentline, ((const char*)ar.namewhat)[0] ? (const char*)ar.namewhat : (const char*)ar.what, ar.name ? (const char*)ar.name : "?");
    }
}

// ---- calls out: a C function of the game (int __fastcall f(L)), the game's memory pool
static __forceinline void to_exe(Cpu& c, u32 va) { c.esp -= 4; m32(c.esp) = 0xA69330; x32::call(c, va); }
typedef int (*Native)(lua_State*); struct NativeRow { u32 va; Native fn; };
static constexpr NativeRow kNative[] = {
#include "lua64/natives.inc"
};
// math.pow: make_p4.py's libs.tsv has no address for it, so it is named here. The exe's math_pow hands its two numbers to the CRT's x87 pow
// (BFEB10), as the VM's ^ does (luai_numpow); lmathlib.c's math_pow (the host's pow) is not that pow.
static int math_pow_exe(lua_State* L) {
    const double x = luaL_checknumber(L, 1);
    const double y = luaL_checknumber(L, 2);
    lua_pushnumber(L, luai_numpow(x, y));
    return 1;
}
static constexpr NativeRow kNativeByHand[] = {{::game::exe::fn::lua::math_pow, &math_pow_exe}};
static const u32 kLo = ::game::exe::fn::lua::firstLibraryFunction, kN = (0xA67230 - kLo) >> 4; static Native g_native[kN];
#include "lua64/dead_units.h"
static int lua64_callC(lua_State* L, u32 f) {
    const u32 k = f - kLo; if (k < kN * 16 && !(k & 15) && g_native[k >> 4]) return g_native[k >> 4](L);
    if (int results; answersForGoneUnit(L, f, &results)) return results;
    Cpu& c = *x32::cur(); c.ecx = (u32)(uintptr_t)L; to_exe(c, f); vm64_pc = c.cw & 0x300 ? 53 : 24; return (int)c.eax;
}
static void lua64_callhook(lua_State* L, u32 hook, lua_Debug* ar) {
    Cpu& c = *x32::cur(); const u32 sp = c.esp; c.esp = (sp - (u32)sizeof(lua_Debug)) & ~15u; memcpy(x32::gp(c.esp), ar, sizeof(lua_Debug)); c.ecx = (u32)(uintptr_t)L; c.edx = c.esp; to_exe(c, hook); c.esp = sp;
}
static void* lua64_alloc(u32 f, void* ud, void* p, unsigned osize, unsigned nsize) {
    Cpu& c = *x32::cur(); const u32 sp = c.esp;
    if (f != 0xA6A1D0) { c.esp -= 8; m32(c.esp) = osize; m32(c.esp + 4) = nsize; c.ecx = (u32)(uintptr_t)ud; c.edx = (u32)(uintptr_t)p; to_exe(c, f); c.esp = sp; return x32::gp(c.eax); }
    u32 n = 0; c.esp -= 8;                                                 // l_alloc: always a new block, copy, then the old one back
    if (nsize) { m32(c.esp) = nsize; to_exe(c, 0xBD1780); n = c.eax; }
    if (const unsigned k = osize < nsize ? osize : nsize; (int)k > 0) memcpy(x32::gp(n), p, k);
    if (osize) { m32(c.esp) = (u32)(uintptr_t)p; m32(c.esp + 4) = osize; to_exe(c, 0xBD17A0); }
    c.esp = sp; return x32::gp(n);
}

// ---- entries: __fastcall as the exe's Lua was compiled (first two whole numbers in ecx, edx, the rest on the stack, the callee takes it away)
struct In { Cpu& c; int reg = 0; u32 at; template <class T> T get() {
    if constexpr (std::is_same_v<T, double>) { const double v = *x32::gp<double>(at); at += 8; return v; }
    else { const u32 v = reg == 0 ? c.ecx : reg == 1 ? c.edx : m32(at); if (reg++ >= 2) at += 4; if constexpr (std::is_pointer_v<T>) return (T)(uintptr_t)v; else return (T)v; } } };
static inline void enter(const Cpu& c) { vm64_pc = c.cw & 0x300 ? 53 : 24; }
template <class R> inline void leave(Cpu& c, R r) { if constexpr (std::is_same_v<R, double>) x64::push_st0(c, r); else if constexpr (std::is_pointer_v<R>) c.eax = (u32)(uintptr_t)r; else c.eax = (u32)r; }
template <class F> struct Sig; template <class R, class... P> struct Sig<R(P...)> { template <auto F> static void go(Cpu& c) {
    enter(c); In in{c, 0, c.esp + 4}; std::tuple<P...> a{in.get<P>()...};   // braces: left to right
    if constexpr (std::is_void_v<R>) std::apply(F, a); else leave(c, std::apply(F, a)); c.esp = in.at; } };
static void call_timed(lua_State* L, int nargs, int nresults) { frameaudit::Timer timer(frameaudit::Lua); lua_call(L, nargs, nresults); }   // the game also calls Lua outside of every pcall (luaD_rawrunprotected has the other Timer)
template <auto F> void api(Cpu& c) { Sig<std::remove_pointer_t<decltype(F)>>::template go<F>(c); }
// a list of arguments of the exe (4-byte words, 8-byte doubles) as an x64 list
#if defined(_MSC_VER)
struct Args { unsigned long long v[64]; int n = 0; Args(const char* f, u32 sp) { for (; *f; ++f) if (*f == '%') { const char t = *++f; if (!t) break; if (t == 'f') { v[n++] = *x32::gp<unsigned long long>(sp); sp += 8; } else if (strchr("sdcp", t)) { v[n++] = m32(sp); sp += 4; } if (n == 64) lua64_stop("too many arguments of lua_pushfstring"); } } va_list list() { return (va_list)v; } };
#else
struct Args { unsigned long long v[64]; int n = 0; VaPlaces places; Args(const char* f, u32 sp) { for (; *f; ++f) if (*f == '%') { const char t = *++f; if (!t) break; if (t == 'f') { v[n++] = *x32::gp<unsigned long long>(sp); sp += 8; } else if (strchr("sdcp", t)) { v[n++] = m32(sp); sp += 4; } if (n == 64) lua64_stop("too many arguments of lua_pushfstring"); } } std::decay_t<va_list> list() { return places.over(v); } };
#endif
static void pushvf(Cpu& c) { enter(c); Args a(x32::gp<char>(c.edx), m32(c.esp + 4)); leave(c, lua_pushvfstring(x32::gp<lua_State>(c.ecx), x32::gp<char>(c.edx), a.list())); c.esp += 8; }
static void pushf(Cpu& c) { enter(c); const char* f = x32::gp<char>(m32(c.esp + 8)); Args a(f, c.esp + 12); leave(c, lua_pushvfstring(x32::gp<lua_State>(m32(c.esp + 4)), f, a.list())); c.esp += 4; }
static void pushf_raw(Cpu& c) { enter(c); const char* f = x32::gp<char>(m32(c.esp + 8)); Args a(f, c.esp + 12); leave(c, luaO_pushvfstring(x32::gp<lua_State>(m32(c.esp + 4)), f, a.list())); c.esp += 4; }
static void error_f(Cpu& c) { enter(c); lua_State* L = x32::gp<lua_State>(m32(c.esp + 4)); const char* f = x32::gp<char>(m32(c.esp + 8)); Args a(f, c.esp + 12); luaL_where(L, 1); lua_pushvfstring(L, f, a.list()); lua_concat(L, 2); lua_error(L); }
struct Reader { u32 fn, ud; };
static const char* read_exe(lua_State* L, void* ud, size_t* n) {
    const Reader& r = *(Reader*)ud; Cpu& c = *x32::cur(); const u32 sp = c.esp; c.esp -= 8; const u32 at = c.esp + 4; m32(at) = 0; m32(c.esp) = at; c.ecx = (u32)(uintptr_t)L; c.edx = r.ud; to_exe(c, r.fn); *n = m32(at); c.esp = sp; return x32::gp<char>(c.eax);
}
static void load(Cpu& c) { enter(c); Reader r{c.edx, m32(c.esp + 4)}; leave(c, lua_load(x32::gp<lua_State>(c.ecx), &read_exe, &r, x32::gp<char>(m32(c.esp + 8)))); c.esp += 12; }
static int write_exe(lua_State* L, const void* p, size_t n, void* ud) {   // the block is a host buffer or guest memory: below 4 GB or copied
    const Reader& r = *(Reader*)ud; Cpu& c = *x32::cur(); const u32 sp = c.esp; u32 at = (u32)(uintptr_t)p; if ((uintptr_t)p >> 32) { if (n > 0x8000) lua64_stop("lua_dump: block too big"); c.esp = (c.esp - n) & ~15u; at = c.esp; memcpy(x32::gp(at), p, n); }
    c.esp -= 8; m32(c.esp) = n; m32(c.esp + 4) = r.ud; c.ecx = (u32)(uintptr_t)L; c.edx = at; to_exe(c, r.fn); c.esp = sp; return (int)c.eax;
}
static void dump(Cpu& c) { enter(c); Reader r{c.edx, m32(c.esp + 4)}; leave(c, lua_dump(x32::gp<lua_State>(c.ecx), &write_exe, &r)); c.esp += 8; }
// luaD_rawrunprotected and luaD_throw for the parts of Lua that still run translated
static void run_exe(lua_State* L, void* ud) { const Reader& r = *(Reader*)ud; Cpu& c = *x32::cur(); c.ecx = (u32)(uintptr_t)L; c.edx = r.ud; to_exe(c, r.fn); }
static void rawrun(Cpu& c) { enter(c); Reader r{c.edx, m32(c.esp + 4)}; c.eax = (u32)luaD_rawrunprotected(x32::gp<lua_State>(c.ecx), &run_exe, &r); c.esp += 8; }
static void raise(Cpu& c) { enter(c); luaD_throw(x32::gp<lua_State>(c.ecx), (int)c.edx); }
template <Native F> void lib(Cpu& c) { enter(c); c.eax = (u32)F(x32::gp<lua_State>(c.ecx)); c.esp += 4; }
static void lib_row(Cpu& c);
static void luaL_register_entry(lua_State* L, const char* libname, const luaL_Reg* l) {   // 0xA6AA00: the bridge's hook, or the plain luaL_register
    if (::lua64_register_hook) ::lua64_register_hook(L, libname, l); else luaL_register(L, libname, l);
    if (::lua64_library_opened) ::lua64_library_opened(L, libname);
}
static const struct { u32 va; const char* n; x32::Fn fn; } kRows[] = {
#define R_(va, f) {va, #f, &api<&f>},
    R_(0xA672F0, lua_checkstack) R_(0xA67340, lua_xmove) R_(0xA67390, lua_atpanic) R_(0xA673A0, lua_newthread) R_(0xA673D0, lua_gettop) R_(0xA673E0, lua_settop) R_(0xA67430, lua_remove) R_(0xA67470, lua_insert) R_(0xA674C0, lua_replace)
    R_(0xA67570, lua_pushvalue) R_(0xA675A0, lua_type) R_(0xA675C0, lua_typename) R_(0xA675E0, lua_iscfunction) R_(0xA67600, lua_isnumber) R_(0xA67630, lua_isstring) R_(0xA67660, lua_isuserdata) R_(0xA67680, lua_rawequal) R_(0xA676C0, lua_equal)
    R_(0xA67720, lua_lessthan) R_(0xA67770, lua_tonumber) R_(0xA677A0, lua_tointeger) R_(0xA677E0, lua_toboolean) R_(0xA67810, lua_tolstring) R_(0xA67880, lua_objlen) R_(0xA678F0, lua_tocfunction) R_(0xA67910, lua_touserdata) R_(0xA67930, lua_tothread)
    R_(0xA67950, lua_topointer) R_(0xA679C0, lua_pushnil) R_(0xA679D0, lua_pushnumber) R_(0xA679F0, lua_pushinteger) R_(0xA67A10, lua_pushlstring) R_(0xA67A50, lua_pushstring) R_(0xA67B20, lua_pushcclosure) R_(0xA67BC0, lua_pushboolean)
    R_(0xA67BE0, lua_pushlightuserdata) R_(0xA67C00, lua_pushthread) R_(0xA67C20, lua_gettable) R_(0xA67C40, lua_getfield) R_(0xA67CA0, lua_rawget) R_(0xA67CD0, lua_rawgeti) R_(0xA67D10, lua_createtable) R_(0xA67D50, lua_getmetatable) R_(0xA67DA0, lua_getfenv)
    R_(0xA67E10, lua_settable) R_(0xA67E40, lua_setfield) R_(0xA67EA0, lua_rawset) R_(0xA67F00, lua_rawseti) R_(0xA67F70, lua_setmetatable) R_(0xA68010, lua_setfenv) {0xA68090, "lua_call", &api<&call_timed>}, R_(0xA680E0, lua_pcall) R_(0xA681C0, lua_cpcall) R_(0xA68270, lua_status)
    R_(0xA68280, lua_gc) R_(0xA68390, lua_error) R_(0xA683A0, lua_next) R_(0xA683D0, lua_concat) R_(0xA68460, lua_setallocf) R_(0xA68480, lua_newuserdata) R_(0xA68520, lua_getupvalue) R_(0xA685B0, lua_setupvalue) R_(0xA68950, lua_newstate) R_(0xA68A90, lua_close)
    R_(0xA69170, lua_yield) R_(0xA69670, lua_resume) R_(0xA6AAB0, lua_sethook) R_(0xA6AAE0, lua_gethook) R_(0xA6AAF0, lua_gethookmask) R_(0xA6AB00, lua_gethookcount) R_(0xA6AB10, lua_getstack) R_(0xA6AC20, lua_getlocal) R_(0xA6AC70, lua_setlocal) R_(0xA6B840, lua_getinfo)
    R_(0xA69850, luaL_where) R_(0xA698F0, luaL_newmetatable) R_(0xA69950, luaL_checkstack) R_(0xA69980, luaL_getmetafield) R_(0xA699E0, luaL_callmeta) R_(0xA69A60, luaL_findtable) R_(0xA69DA0, luaL_ref) R_(0xA69E40, luaL_unref) R_(0xA6A160, luaL_loadbuffer)
    R_(0xA6A190, luaL_loadstring) R_(0xA6A290, luaL_argerror) R_(0xA6A340, luaL_typerror) R_(0xA6A3C0, luaL_checkudata) R_(0xA6A450, luaL_checktype) R_(0xA6A4B0, luaL_checkany) R_(0xA6A4E0, luaL_checklstring) R_(0xA6A540, luaL_optlstring) R_(0xA6A5A0, luaL_checknumber)
    R_(0xA6A620, luaL_optnumber) R_(0xA6A650, luaL_checkinteger) R_(0xA6A6C0, luaL_optinteger) R_(0xA6A6F0, luaI_openlib) R_(0xA6A820, luaL_gsub)
    {0xA6AA00, "luaL_register", &api<&luaL_register_entry>},
    {0xA67AC0, "lua_pushvfstring", &pushvf}, {0xA67AF0, "lua_pushfstring", &pushf}, {0xA6BF60, "luaO_pushfstring", &pushf_raw}, {0xA698B0, "luaL_error", &error_f}, {0xA681F0, "lua_load", &load}, {0xA68230, "lua_dump", &dump},
    {0xA68B80, "luaD_rawrunprotected", &rawrun}, {0xA69330, "luaD_throw", &raise},
};
template <size_t... I> static void libs(std::integer_sequence<size_t, I...>) { static x32::Rep* r[] = {new x32::Rep(kNative[I].va, "lua64", "library function", &lib<kNative[I].fn>)...}; for (x32::Rep* q : r) x32::rep_own(q); }
}
static const bool g_reg = [] {
    for (const auto& r : lua64::kNative) lua64::g_native[(r.va - lua64::kLo) >> 4] = r.fn;
    for (const auto& r : lua64::kNativeByHand) lua64::g_native[(r.va - lua64::kLo) >> 4] = r.fn;
    x32::rep_own(new x32::Rep(lua64::kNativeByHand[0].va, "lua64", "math.pow", &lua64::lib<&lua64::math_pow_exe>));
    for (const auto& r : lua64::kRows) x32::rep_own(new x32::Rep(r.va, "lua64", r.n, r.fn));
    lua64::libs(std::make_integer_sequence<unsigned, (unsigned)std::size(lua64::kNative)>{});
    return true;
}();
extern "C" int x64_keep_lua64() { return g_reg; }
// the script line that runs now (the nearest Lua function in the call list), for log lines: "scripts/global/smartweapons.lua:3292"
extern "C" void x64_lua_where(void* state, char* out, unsigned size) {
    lua64::lua_State* L = static_cast<lua64::lua_State*>(state);
    lua64::lua_Debug ar;
    for (int level = 1; level < 8 && lua64::lua_getstack(L, level, &ar); ++level) {
        lua64::lua_getinfo(L, "Sl", &ar);
        if (ar.currentline > 0) { snprintf(out, size, "%s:%d", ar.short_src, ar.currentline); return; }
    }
}
void (*lua64_register_hook)(void* L, const char* libname, const void* l) = nullptr;
void (*lua64_library_opened)(void* L, const char* libname) = nullptr;
// a global function of the scripts; guestFunction: x32::host_fn. The stack stays as it was
extern "C" void lua64_add_function(void* state, const char* name, unsigned guestFunction) {
    lua64::lua_State* L = static_cast<lua64::lua_State*>(state);
    lua64::lua_pushcclosure(L, guestFunction, 0);
    lua64::lua_setfield(L, LUA_GLOBALSINDEX, name);
}
extern "C" const x32::Fn k3a_00A672F0 = &::lua64::api<&lua64::lua_checkstack>; extern "C" void k3_00A672F0(x32::Cpu& c) { k3a_00A672F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67390 = &::lua64::api<&lua64::lua_atpanic>; extern "C" void k3_00A67390(x32::Cpu& c) { k3a_00A67390(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A673D0 = &::lua64::api<&lua64::lua_gettop>; extern "C" void k3_00A673D0(x32::Cpu& c) { k3a_00A673D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A673E0 = &::lua64::api<&lua64::lua_settop>; extern "C" void k3_00A673E0(x32::Cpu& c) { k3a_00A673E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67430 = &::lua64::api<&lua64::lua_remove>; extern "C" void k3_00A67430(x32::Cpu& c) { k3a_00A67430(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67470 = &::lua64::api<&lua64::lua_insert>; extern "C" void k3_00A67470(x32::Cpu& c) { k3a_00A67470(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A674C0 = &::lua64::api<&lua64::lua_replace>; extern "C" void k3_00A674C0(x32::Cpu& c) { k3a_00A674C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67570 = &::lua64::api<&lua64::lua_pushvalue>; extern "C" void k3_00A67570(x32::Cpu& c) { k3a_00A67570(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A675A0 = &::lua64::api<&lua64::lua_type>; extern "C" void k3_00A675A0(x32::Cpu& c) { k3a_00A675A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67600 = &::lua64::api<&lua64::lua_isnumber>; extern "C" void k3_00A67600(x32::Cpu& c) { k3a_00A67600(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67630 = &::lua64::api<&lua64::lua_isstring>; extern "C" void k3_00A67630(x32::Cpu& c) { k3a_00A67630(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67680 = &::lua64::api<&lua64::lua_rawequal>; extern "C" void k3_00A67680(x32::Cpu& c) { k3a_00A67680(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67720 = &::lua64::api<&lua64::lua_lessthan>; extern "C" void k3_00A67720(x32::Cpu& c) { k3a_00A67720(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67770 = &::lua64::api<&lua64::lua_tonumber>; extern "C" void k3_00A67770(x32::Cpu& c) { k3a_00A67770(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A677A0 = &::lua64::api<&lua64::lua_tointeger>; extern "C" void k3_00A677A0(x32::Cpu& c) { k3a_00A677A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A677E0 = &::lua64::api<&lua64::lua_toboolean>; extern "C" void k3_00A677E0(x32::Cpu& c) { k3a_00A677E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67810 = &::lua64::api<&lua64::lua_tolstring>; extern "C" void k3_00A67810(x32::Cpu& c) { k3a_00A67810(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67880 = &::lua64::api<&lua64::lua_objlen>; extern "C" void k3_00A67880(x32::Cpu& c) { k3a_00A67880(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67910 = &::lua64::api<&lua64::lua_touserdata>; extern "C" void k3_00A67910(x32::Cpu& c) { k3a_00A67910(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67930 = &::lua64::api<&lua64::lua_tothread>; extern "C" void k3_00A67930(x32::Cpu& c) { k3a_00A67930(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A679C0 = &::lua64::api<&lua64::lua_pushnil>; extern "C" void k3_00A679C0(x32::Cpu& c) { k3a_00A679C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A679D0 = &::lua64::api<&lua64::lua_pushnumber>; extern "C" void k3_00A679D0(x32::Cpu& c) { k3a_00A679D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A679F0 = &::lua64::api<&lua64::lua_pushinteger>; extern "C" void k3_00A679F0(x32::Cpu& c) { k3a_00A679F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67A10 = &::lua64::api<&lua64::lua_pushlstring>; extern "C" void k3_00A67A10(x32::Cpu& c) { k3a_00A67A10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67A50 = &::lua64::api<&lua64::lua_pushstring>; extern "C" void k3_00A67A50(x32::Cpu& c) { k3a_00A67A50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67B20 = &::lua64::api<&lua64::lua_pushcclosure>; extern "C" void k3_00A67B20(x32::Cpu& c) { k3a_00A67B20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67BC0 = &::lua64::api<&lua64::lua_pushboolean>; extern "C" void k3_00A67BC0(x32::Cpu& c) { k3a_00A67BC0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67C20 = &::lua64::api<&lua64::lua_gettable>; extern "C" void k3_00A67C20(x32::Cpu& c) { k3a_00A67C20(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67C40 = &::lua64::api<&lua64::lua_getfield>; extern "C" void k3_00A67C40(x32::Cpu& c) { k3a_00A67C40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67CD0 = &::lua64::api<&lua64::lua_rawgeti>; extern "C" void k3_00A67CD0(x32::Cpu& c) { k3a_00A67CD0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67D10 = &::lua64::api<&lua64::lua_createtable>; extern "C" void k3_00A67D10(x32::Cpu& c) { k3a_00A67D10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67D50 = &::lua64::api<&lua64::lua_getmetatable>; extern "C" void k3_00A67D50(x32::Cpu& c) { k3a_00A67D50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67E10 = &::lua64::api<&lua64::lua_settable>; extern "C" void k3_00A67E10(x32::Cpu& c) { k3a_00A67E10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67E40 = &::lua64::api<&lua64::lua_setfield>; extern "C" void k3_00A67E40(x32::Cpu& c) { k3a_00A67E40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67F00 = &::lua64::api<&lua64::lua_rawseti>; extern "C" void k3_00A67F00(x32::Cpu& c) { k3a_00A67F00(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67F70 = &::lua64::api<&lua64::lua_setmetatable>; extern "C" void k3_00A67F70(x32::Cpu& c) { k3a_00A67F70(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A68010 = &::lua64::api<&lua64::lua_setfenv>; extern "C" void k3_00A68010(x32::Cpu& c) { k3a_00A68010(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A68090 = &::lua64::api<&lua64::call_timed>; extern "C" void k3_00A68090(x32::Cpu& c) { k3a_00A68090(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A680E0 = &::lua64::api<&lua64::lua_pcall>; extern "C" void k3_00A680E0(x32::Cpu& c) { k3a_00A680E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A68270 = &::lua64::api<&lua64::lua_status>; extern "C" void k3_00A68270(x32::Cpu& c) { k3a_00A68270(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A683A0 = &::lua64::api<&lua64::lua_next>; extern "C" void k3_00A683A0(x32::Cpu& c) { k3a_00A683A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A683D0 = &::lua64::api<&lua64::lua_concat>; extern "C" void k3_00A683D0(x32::Cpu& c) { k3a_00A683D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A68480 = &::lua64::api<&lua64::lua_newuserdata>; extern "C" void k3_00A68480(x32::Cpu& c) { k3a_00A68480(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A68950 = &::lua64::api<&lua64::lua_newstate>; extern "C" void k3_00A68950(x32::Cpu& c) { k3a_00A68950(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A68A90 = &::lua64::api<&lua64::lua_close>; extern "C" void k3_00A68A90(x32::Cpu& c) { k3a_00A68A90(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A69670 = &::lua64::api<&lua64::lua_resume>; extern "C" void k3_00A69670(x32::Cpu& c) { k3a_00A69670(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A698F0 = &::lua64::api<&lua64::luaL_newmetatable>; extern "C" void k3_00A698F0(x32::Cpu& c) { k3a_00A698F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A69950 = &::lua64::api<&lua64::luaL_checkstack>; extern "C" void k3_00A69950(x32::Cpu& c) { k3a_00A69950(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A69A60 = &::lua64::api<&lua64::luaL_findtable>; extern "C" void k3_00A69A60(x32::Cpu& c) { k3a_00A69A60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A160 = &::lua64::api<&lua64::luaL_loadbuffer>; extern "C" void k3_00A6A160(x32::Cpu& c) { k3a_00A6A160(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A190 = &::lua64::api<&lua64::luaL_loadstring>; extern "C" void k3_00A6A190(x32::Cpu& c) { k3a_00A6A190(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A290 = &::lua64::api<&lua64::luaL_argerror>; extern "C" void k3_00A6A290(x32::Cpu& c) { k3a_00A6A290(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A3C0 = &::lua64::api<&lua64::luaL_checkudata>; extern "C" void k3_00A6A3C0(x32::Cpu& c) { k3a_00A6A3C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A450 = &::lua64::api<&lua64::luaL_checktype>; extern "C" void k3_00A6A450(x32::Cpu& c) { k3a_00A6A450(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A4B0 = &::lua64::api<&lua64::luaL_checkany>; extern "C" void k3_00A6A4B0(x32::Cpu& c) { k3a_00A6A4B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A4E0 = &::lua64::api<&lua64::luaL_checklstring>; extern "C" void k3_00A6A4E0(x32::Cpu& c) { k3a_00A6A4E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A540 = &::lua64::api<&lua64::luaL_optlstring>; extern "C" void k3_00A6A540(x32::Cpu& c) { k3a_00A6A540(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A5A0 = &::lua64::api<&lua64::luaL_checknumber>; extern "C" void k3_00A6A5A0(x32::Cpu& c) { k3a_00A6A5A0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A620 = &::lua64::api<&lua64::luaL_optnumber>; extern "C" void k3_00A6A620(x32::Cpu& c) { k3a_00A6A620(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A6C0 = &::lua64::api<&lua64::luaL_optinteger>; extern "C" void k3_00A6A6C0(x32::Cpu& c) { k3a_00A6A6C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6A820 = &::lua64::api<&lua64::luaL_gsub>; extern "C" void k3_00A6A820(x32::Cpu& c) { k3a_00A6A820(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6AA00 = &::lua64::api<&lua64::luaL_register_entry>; extern "C" void k3_00A6AA00(x32::Cpu& c) { k3a_00A6AA00(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6AB10 = &::lua64::api<&lua64::lua_getstack>; extern "C" void k3_00A6AB10(x32::Cpu& c) { k3a_00A6AB10(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6B840 = &::lua64::api<&lua64::lua_getinfo>; extern "C" void k3_00A6B840(x32::Cpu& c) { k3a_00A6B840(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A67AF0 = &::lua64::pushf; extern "C" void k3_00A67AF0(x32::Cpu& c) { k3a_00A67AF0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A681F0 = &::lua64::load; extern "C" void k3_00A681F0(x32::Cpu& c) { k3a_00A681F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A68B80 = &::lua64::rawrun; extern "C" void k3_00A68B80(x32::Cpu& c) { k3a_00A68B80(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A69330 = &::lua64::raise; extern "C" void k3_00A69330(x32::Cpu& c) { k3a_00A69330(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A698B0 = &::lua64::error_f; extern "C" void k3_00A698B0(x32::Cpu& c) { k3a_00A698B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6BF60 = &::lua64::pushf_raw; extern "C" void k3_00A6BF60(x32::Cpu& c) { k3a_00A6BF60(c); }   // K3 direct target (batch 6: adapter of this module)
