// vfsa_common.h - shared exe children / helpers of the vfs/asset port (port_vfs_asset_1211, 11/12/2026). CHUA THU game.
// Addresses read with capstone from bsp_vanilla.exe (== bsp_hybrid.exe for every function here, tools/fdis.py).
#pragma once
#include "vfsa_env.h"

namespace vfsa {

// ---- exe children that stay in the exe (called through Env::call)
constexpr u32 kStrResize = 0x41DD40;     // BSP_NativeString_Resize      thiscall(str, len, 1) ret 8
constexpr u32 kStrAssign = 0x41E870;     // BSP_NativeString_Assign      thiscall(str, cstr) ret 4
constexpr u32 kStrSubstring = 0x469840;  // BSP_NativeString_Substring   thiscall(str, out, pos, n) ret 0Ch -> EAX
constexpr u32 kStrEqualsI = 0x435C40;    // BSP_NativeString_EqualsInsensitive thiscall(str, other) ret 4 -> AL
constexpr u32 kStrLower = 0x4BCC00;      // BSP_String_LowercaseAscii    thiscall(str) ret
constexpr u32 kPoolGet = 0x419CC0;       // BSP_SizedStoragePool_GetSingleton () -> EAX
constexpr u32 kPoolReturn = 0xBD1510;    // BSP_SizedStoragePool_ReturnBlock thiscall(pool, ptr, size, 1) ret 0Ch
constexpr u32 kFree = 0xBF65AC;          // _free cdecl(p)
constexpr u32 kNew = 0xBF681B;           // operator new cdecl(n) -> EAX
constexpr u32 kLogPrintf = 0x4254B0;     // empty debug printf (cdecl, plain ret)
constexpr u32 kGuardEnter = 0xB33AD0;    // BSP_Renderer_EnterOptionalGuard thiscall(r) ret -> AL
constexpr u32 kGuardLeave = 0xB33B00;    // BSP_Renderer_LeaveOptionalGuard thiscall(r, dword(AL + stack garbage)) ret 4
constexpr u32 kGuardFlag = 0x108D6DC;    // u8: renderer guard enabled
constexpr u32 kRenderer = 0xF8D394;      // u32: renderer singleton
// ---- kernel32 imports (IAT slots of bsp_vanilla.exe, stdcall)
constexpr u32 kIatGetFileSize = 0xCE2114, kIatLeaveCS = 0xCE2210, kIatEnterCS = 0xCE2218;
constexpr u32 kIatInterlockedInc = 0xCE221C, kIatInterlockedDec = 0xCE2220;

template <class E>
inline u32 iat_call(E& e, u32 slot, std::initializer_list<u32> a, u32 ecx = 0) {
    return e.call(e.r32(slot), ecx, a.begin(), (int)a.size(), RET_EAX).eax;
}

// NativeString = {u32 len; u32 ptr}. Free = pool return of (ptr, len + 1, 1) when ptr != 0 (inline everywhere in exe).
template <class E>
inline void str_free(E& e, u32 s) {
    const u32 p = e.r32(s + 4);
    if (!p) return;
    const u32 n = e.r32(s);
    const u32 pool = call_i(e, kPoolGet, 0, {});
    call_v(e, kPoolReturn, pool, {p, n + 1, 1});
}
// Inline copy-construct pattern (BDF4C0, BDD440 ...): if (dst != src) { Resize(dst, src.len, 1); if (src.len)
// memcpy(dst.ptr, src.ptr, dst.len); } - every field re-read after Resize like the exe. Caller zeroes dst first.
template <class E>
inline void str_copy(E& e, u32 dst, u32 src) {
    if (dst == src) return;
    call_v(e, kStrResize, dst, {e.r32(src), 1});
    if (e.r32(src) != 0) {
        const u32 n = e.r32(dst), sp = e.r32(src + 4), dp = e.r32(dst + 4);
        crt_memcpy(e, dp, sp, n);
    }
}

// Renderer optional guard (B4B1E0, B49B60, B49C70, B4B6F0): enter if [108D6DC] at entry, leave if [108D6DC] at exit.
// Exe keeps the renderer pointer and AL in stack slots; when the flag was 0 at entry they are stack garbage (we use 0).
struct Guard {
    u32 obj = 0, al = 0;
};
template <class E>
inline Guard guard_enter(E& e) {
    Guard g;
    if (e.r8(kGuardFlag)) {
        g.obj = e.r32(kRenderer);
        g.al = call_i(e, kGuardEnter, g.obj, {}) & 0xFFu;
    }
    return g;
}
template <class E>
inline void guard_leave(E& e, const Guard& g) {
    if (e.r8(kGuardFlag)) call_v(e, kGuardLeave, g.obj, {g.al});
}

// Critical section "lock holder" (BF3770 / BF5190): EnterCS(cs), [cs+18h] += 1 ... [cs+18h] -= 1, LeaveCS(cs).
template <class E>
inline void cs_enter(E& e, u32 cs) {
    iat_call(e, kIatEnterCS, {cs});
    e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
}
template <class E>
inline void cs_leave(E& e, u32 cs) {
    e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
    iat_call(e, kIatLeaveCS, {cs});
}

}  // namespace vfsa
