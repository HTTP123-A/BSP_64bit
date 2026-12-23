// guestfn.h - a typed function pointer to a guest address. subst_guestfn.py puts x32::GuestFn<convention, R(A...)> where the 32-bit source casts a
// number to R(__fastcall*)(A...) and calls it: in x64 that cast would jump into the exe's x86 bytes. Four bytes like the pointer it stands for, so it
// can also be read from guest memory (vtables). A host address (our own function given as `old`) is called directly.
#pragma once
#include "entry.h"
#include <cstring>
#if defined(_WIN32)
extern "C" char __ImageBase;
#else
extern "C" char __executable_start, etext;                               // the Linux host (linux_sim.mk links at 0x70000000): its program text, guest pages lie below it
#endif
namespace x32 {
inline bool host_code(u32 a) {                                            // our own machine code. boot.exe starts at 0x3F0000 and holds the guest image, too: that part (to 0x1270000) is not ours
#if defined(_WIN32)
    static const u64 base = (u64)&__ImageBase; static const u64 size = *(const u32*)(base + *(const u32*)(base + 0x3C) + 24 + 56);   // SizeOfImage
#else
    static const u64 base = (u64)&__executable_start, size = (u64)&etext - base;
#endif
    return a - base < size && a - 0x400000u >= 0xE70000u;
}
template <Conv CC, class F> struct GuestFn;
template <class T> struct is_guest_fn : std::false_type {};
template <Conv CC, class F> struct is_guest_fn<GuestFn<CC, F>> : std::true_type {};
template <Conv CC, class R, class... P> struct GuestFn<CC, R(P...)> {
    u32 at;
    GuestFn() = default;
    GuestFn(std::nullptr_t) : at(0) {}
    template <class T> explicit GuestFn(T a) { if constexpr (std::is_pointer_v<T>) at = (u32)(uintptr_t)a; else at = (u32)a; }
    explicit operator bool() const { return at != 0; }
    bool operator==(const GuestFn& o) const { return at == o.at; }
    R operator()(P... p) const {
        static_assert(!std::is_class_v<R>, "result through a hidden pointer: write the call by hand");
        static_assert(((!std::is_class_v<P> || std::is_trivially_copyable_v<P>) && ...));
        if (host_code(at)) return ((R(*)(P...))(uintptr_t)at)(p...);
        u32 reg[2] = {0, 0}, st[(0 + ... + (int)(((std::is_pointer_v<P> ? 4 : sizeof(P)) + 3) / 4)) + 1]; int nr = 0, n = 0;
        const int regs = CC == CC_FASTCALL ? 2 : CC == CC_THISCALL ? 1 : 0;
        // 17/12 (B10.57): the game sees 32 bits. Host stacks of guest threads, our image and guest memory are below 4 GB; the host heap is not
        // (std::string text given to lua_pushstring was cut to 32 bits -> strlen fault). Text (const char*) from above 4 GB is copied onto the
        // guest stack for this call; any other pointer from there stops the game with the call named: nothing is cut silently.
        Cpu& gc = *cur(); const u32 keep = gc.esp;
        const auto low = [&](auto v) -> u32 { using E = std::remove_pointer_t<decltype(v)>;
            const uintptr_t a = (uintptr_t)v; if (!(a >> 32)) return (u32)a;
            if constexpr (std::is_same_v<E, const char>) {
                const u32 len = (u32)strlen((const char*)v) + 1; gc.esp = (gc.esp - len) & ~15u; memcpy(gp(gc.esp), (const void*)v, len); return gc.esp; }
            else gstop(&gc, "guest call %08X: host pointer %p above 4 GB given to the game", at, (const void*)v); };
        const auto put = [&](const auto& v) { using T = std::remove_cvref_t<decltype(v)>;
            if constexpr (std::is_pointer_v<T>) { const u32 w = low(v); if (nr < regs) reg[nr++] = w; else st[n++] = w; }
            else if constexpr (is_guest_fn<T>::value) { if (nr < regs) reg[nr++] = v.at; else st[n++] = v.at; }   // 17/12: a function pointer of the 32-bit source (lua_CFunction): a word in ecx/edx, not a struct on the stack
            else if constexpr (!std::is_floating_point_v<T> && !std::is_class_v<T> && sizeof(T) <= 4) {
                u32 w; if constexpr (std::is_signed_v<T>) w = (u32)(s32)v; else w = (u32)v;
                if (nr < regs) reg[nr++] = w; else st[n++] = w; }
            else { st[n + (sizeof(T) + 3) / 4 - 1] = 0; memcpy(st + n, &v, sizeof(T)); n += (sizeof(T) + 3) / 4; } };
        (put(p), ...);
        u32 a = 0, d = 0; double f = 0; s32 left = 0;
        asm_call(at, reg[0], reg[1], Regs{at}, st, n, std::is_floating_point_v<R> ? 2 : 1, a, d, f, left);
        gc.esp = keep;
        if constexpr (std::is_void_v<R>) return;
        else if constexpr (std::is_floating_point_v<R>) return (R)f;
        else if constexpr (std::is_same_v<R, bool>) return (a & 0xFF) != 0;
        else if constexpr (std::is_pointer_v<R>) return (R)(uintptr_t)a;
        else if constexpr (sizeof(R) == 8) return (R)(((u64)d << 32) | a);
        else return (R)a;
    }
};
template <class T, class V> inline T fn_cast(V v) { if constexpr (is_guest_fn<T>::value) return T(v); else if constexpr (std::is_integral_v<V> && sizeof(V) == 4) return reinterpret_cast<T>((uintptr_t)(u32)v); else return reinterpret_cast<T>(v); }
// ultra_x64.cpp. subst_guestfn.py writes port_protect for VirtualProtect: changes of the exe's code are logged, they do not reach the translation
#ifdef _WIN32
using ProtWord = unsigned long;                       // DWORD of VirtualProtect (_WIN32 only)   // lp64-ok: Windows branch, 4 bytes
#else
using ProtWord = unsigned int;                        // DWORD of the Linux host's windows.h (32 bits as on Windows; unsigned long is 64 there)
#endif
int port_protect(const char* file, int line, void* at, size_t n, ProtWord prot, ProtWord* old);
void at_install(void (*fn)(), int order = 251);       // order = line of dll\main.cpp
bool rep_switched_off(const char* module);             // replace.cpp: "module=0" written in clean\replace.ini
}
