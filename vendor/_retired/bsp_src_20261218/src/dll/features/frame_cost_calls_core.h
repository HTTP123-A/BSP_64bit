// frame_cost_calls_core.h - [frame_cost] calls_p1 (calls_p2 reserved): hot exe functions that still went through a module's general bridge (lifted body
// behind rl32/rr32/fx32/ma32 run_lift, or a port entry with PcScope) get a direct entry with a short plain C++ body, like [last46]
// (claude2 frame_cost_1312, 13/12/2026). CHUA THU trong game.
// Shared by the DLL (frame_cost_calls.cpp) and the offline test (agents\claude2\frame_cost_1312\test). No dependency on the DLL.
// Row: X(ID, va, len, (b0, .., b[len]), body, pops, flags, check, "name")  - same as last46_core.h, but the byte list has len + 1 bytes: the
// last one is the vanilla byte right after the replaced instructions (va + len). The installer takes over an address that another module
// already hooks only when that byte is still vanilla (the other hook did not overwrite more than `len` bytes), so the trampoline
// (vanilla bytes + jump to va + len) runs the exe's ORIGINAL code, never the other module's hook.
//   thiscall -> __fastcall body(u32 self, u32 edx, args...) ; stdcall -> __stdcall ; cdecl -> __cdecl ; same ret N as the exe.
// Naked entries only where callers keep a register (keepregs.inc) - they are the exe's own few instructions (x87 identical: bit-exact at PC24
// and PC53).
#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>
#include "hitch_probe.h"   // hitch_1412 DRAFT_1 (CHUA THU): HITCH_STAGE (no-op outside bsp_ultra, e.g. the offline test)

namespace fcc {
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
template <class T> __forceinline T& M(u32 a) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(a)); }
template <class T> __forceinline u32 A(T* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
// FLD dword + FSTP dword copy of a float's bits: exact except a signalling NaN comes out quiet (the exe passes floats through x87)
__forceinline u32 X87Copy(u32 b) { return ((b & 0x7F800000u) == 0x7F800000u && (b & 0x007FFFFFu) && !(b & 0x00400000u)) ? (b | 0x00400000u) : b; }

enum : u32 {
    F_FLOAT = 1,    // result in st0 (float)
    F_EAXKEEP = 2,  // callers read EAX of a void function (ret_bad.inc): the body gives back the same EAX
};
// mode 2: what the compare entry hands to a row's check function (same as l46::Frame)
struct Frame {
    u32 ecx, edx, eax;
    const u32* a;
    float fres;
    int id;
    bool ok;
};
}  // namespace fcc

#include "frame_cost_calls_fx_rows.inc"
#include "frame_cost_calls_rr_rows.inc"
#include "frame_cost_calls_ac_rows.inc"
#include "frame_cost_calls_p2_rows.inc"   // frame_cost2_1312: calls_p2
#include "frame_cost_calls_p3_rows.inc"   // frame_cost2_1312: calls_p3
#define FCC_ALL_ROWS(X) FCC_ROWS_FX(X) FCC_ROWS_RR(X) FCC_ROWS_AC(X) FCC_ROWS_P2(X) FCC_ROWS_P3(X)

namespace fcc {
#define FCC_ENUM(ID, ...) ID,
enum Id : int { FCC_ALL_ROWS(FCC_ENUM) FCC_COUNT };
#undef FCC_ENUM
}  // namespace fcc
extern "C" uint32_t fcc_orig[fcc::FCC_COUNT + 1];            // trampolines (the exe's original code), filled at install
extern "C" volatile long fcc_fallback[fcc::FCC_COUNT + 1];   // rare paths sent to the exe code (statistics only)

namespace fcc {
template <class R, class... T> __forceinline R OldThis(int id, u32 self, u32 edx, T... a) {
    return reinterpret_cast<R(__fastcall*)(u32, u32, T...)>(static_cast<uintptr_t>(fcc_orig[id]))(self, edx, a...);
}
template <class R, class... T> __forceinline R OldStd(int id, T... a) {
    return reinterpret_cast<R(__stdcall*)(T...)>(static_cast<uintptr_t>(fcc_orig[id]))(a...);
}
template <class R, class... T> __forceinline R VCall(u32 self, u32 off, T... a) {
    return reinterpret_cast<R(__fastcall*)(u32, u32, T...)>(static_cast<uintptr_t>(M<u32>(M<u32>(self) + off)))(self, 0, a...);
}
template <class R, class... T> __forceinline R ExeThis(u32 va, u32 self, T... a) {
    return reinterpret_cast<R(__fastcall*)(u32, u32, T...)>(static_cast<uintptr_t>(va))(self, 0, a...);
}
template <class R, class... T> __forceinline R ExeCdecl(u32 va, T... a) { return reinterpret_cast<R(__cdecl*)(T...)>(static_cast<uintptr_t>(va))(a...); }
}  // namespace fcc

#include "frame_cost_calls_fx.h"
#include "frame_cost_calls_rr.h"
#include "frame_cost_calls_ac.h"
#include "frame_cost_calls_p2.h"
#include "frame_cost_calls_p3.h"
