// entry.h - turns a typed C++ entry of BSP_Source (the function our 32-bit hook jumps to) into a replacement f(Cpu&).
// The convention is lost in x64, so port.py reads it from the source and writes one X64_ABI row per entry; argument types come from the C++ type.
#pragma once
#include "clean.h"
#include "asmx64.h"
#include <type_traits>
namespace x32 {
enum Conv { CC_CDECL, CC_STDCALL, CC_THISCALL, CC_FASTCALL };
struct ArgReader { Cpu& c; Conv cc; u32 sp, next = 0; int reg = 0;
    template <class Q> Q get() {
        using T = std::remove_reference_t<Q>;
        if constexpr (std::is_reference_v<Q>) { T& v = *(T*)gp(sp + next); next += (sizeof(T) + 3) & ~3u; return v; } else {
        static_assert(sizeof(T) <= 8 || std::is_trivially_copyable_v<T>);
        constexpr bool inreg = !std::is_floating_point_v<T> && !std::is_class_v<T> && (std::is_pointer_v<T> || sizeof(T) <= 4);
        u32 w;
        if (inreg && ((cc == CC_FASTCALL && reg < 2) || (cc == CC_THISCALL && reg < 1))) w = reg++ ? c.edx : c.ecx;
        else if constexpr (inreg) { w = m32(sp + next); next += 4; }
        else { T v; memcpy(&v, gp(sp + next), sizeof(T)); next += (sizeof(T) + 3) & ~3u; return v; }
        if constexpr (std::is_pointer_v<T>) return (T)(uintptr_t)w; else if constexpr (std::is_same_v<T, bool>) return (w & 0xFF) != 0;   // the game may pass any byte, a bool of C++ must be 0 or 1
        else if constexpr (inreg) { T v; memcpy(&v, &w, sizeof(T)); return v; } else return T{}; }
    } };
// A structure the x64 convention hands over by address (size not 1, 2, 4, 8) is NOT copied: the function gets the caller's own stack words, as in 32 bits.
// LuaObject counts on it: it hangs in a list of its Lua state by its address. Only MSVC x64 passes such a structure as a hidden pointer; g++ / SysV
// (the Ubuntu harness) copies it onto the stack, so there the function would read garbage (damageByDistance 16/12). Hence:
//  - rows of our own C++ (game::entryOf: GAME_MEMBER, GAME_REGISTERS, GAME_STDCALL, GAME_CDECL) must take such a structure by reference: build error;
//  - the rows of BSP_Source (X64_ABI, X64_GUI_ROW: vendor code, frozen) keep the hidden pointer, and only build where it is the convention.
template <class T> constexpr bool by_address = std::is_class_v<T> && sizeof(T) != 1 && sizeof(T) != 2 && sizeof(T) != 4 && sizeof(T) != 8;
template <class T> using Passed = std::conditional_t<by_address<T>, T&, T>;
template <class F> struct FnT;
template <class R, class... P> struct FnT<R (*)(P...)> {
    static constexpr bool kStructByValue = (by_address<P> || ...);
    template <Conv CC> static constexpr u32 stack_bytes() { u32 reg = CC == CC_FASTCALL ? 2 : CC == CC_THISCALL ? 1 : 0, n = 0; ((reg && !std::is_floating_point_v<P> && !std::is_class_v<P> && !std::is_reference_v<P> && (std::is_pointer_v<P> || sizeof(P) <= 4) ? (void)--reg : (void)(n += ((std::is_pointer_v<P> ? 4 : sizeof(P)) + 3) & ~3u)), ...); return n; }
    template <Conv CC, auto F> static void adapt(Cpu& c) {
#if defined(BSP_LIST_STRUCTS_BY_VALUE)   // /DBSP_LIST_STRUCTS_BY_VALUE lists the vendor rows that rely on it
        static_assert(!kStructByValue, "a structure larger than 8 bytes by value: only MSVC x64 hands it over by address (see by_address)");
#elif !(defined(_MSC_VER) && defined(_M_X64))   // g++ (Linux host): a plain structure is copied from the guest's argument words; one with its own copy or end is refused
        static_assert(((!by_address<P> || std::is_trivially_copyable_v<P>) && ...), "a structure larger than 8 bytes by value that is not a plain copy: only MSVC x64 hands it over by address (see by_address)");
#endif
        const u32 sp = c.esp, ecx = c.ecx, edx = c.edx; ArgReader a{c, CC, sp + 4};
        std::tuple<Passed<P>...> v{a.template get<Passed<P>>()...};                            // braces: left to right
        const auto run = [&]() -> R {
#if defined(_MSC_VER) && defined(_M_X64)
            if constexpr ((by_address<P> || ...)) { R (*volatile f)(Passed<P>...) = (R (*)(Passed<P>...))(void*)F; return std::apply((R (*)(Passed<P>...))f, v); }   // same registers, see by_address
            else
#endif
            return std::apply(F, v); };
        if constexpr (std::is_void_v<R>) run();
        else { R r = run();
            if constexpr (std::is_floating_point_v<R>) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = (double)r; }
            else if constexpr (std::is_pointer_v<R>) c.eax = (u32)(uintptr_t)r;
            else if constexpr (sizeof(R) == 8) { u64 q; memcpy(&q, &r, 8); c.eax = (u32)q; c.ecx = ecx; c.edx = (u32)(q >> 32); c.esp = sp + 4 + (CC == CC_CDECL ? 0 : stack_bytes<CC>()); return; }
            else { u32 w = 0; memcpy(&w, &r, sizeof(R)); if constexpr (std::is_signed_v<R> && sizeof(R) < 4) w = (u32)(s32)r; c.eax = w; } }
        c.ecx = ecx; c.edx = edx; c.esp = sp + 4 + (CC == CC_CDECL ? 0 : stack_bytes<CC>());   // ecx / edx as at entry: some callers count on it (keepregs)
    }
};
struct Abi { const void* entry; Fn fn; u32 pop; };
#define X64_ABI(cc, f) {(const void*)(f), &x32::FnT<decltype(&f)>::adapt<x32::cc, &f>, x32::cc == x32::CC_CDECL ? 0u : x32::FnT<decltype(&f)>::stack_bytes<x32::cc>()}
void abi_add(const Abi* a, int n);
// one row of a module's site table. pop < 0 = the table does not know it. Rows without a known entry are counted and listed (clean_report).
void reg_site(const char* module, u32 va, const void* entry, int pop, const char* name);
void reg_fn(const char* module, u32 va, Fn fn, const char* name);
void clean_report();
}
