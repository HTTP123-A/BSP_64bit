// ll_core.h - quy uoc chung cua cac ham port (port_effect_1211).
// Moi ham port co CUNG mot chu ky:  template<int PC, class E> CallRet f_<va>(E& e, u32 ecx, u32 edx, const u32* a)
//   a[i] = doi so stack thu i (thu tu bo nho: a[0] = [esp+4] luc vao). Gia tri tra: eax (CallRet.eax) / st0 (double).
// -> cung mot ham chay o harness (ll_ref.cpp), thunk x86 (ll_game32.cpp) va native64 (Legacy32 env).
#pragma once
#include "ll_env.h"

namespace lua_lift {

// fld dword + fstp dword cua mot float (doi so chuyen tiep): chinh xac, tru SNaN -> QNaN (bit 22) nhu x87.
inline u32 fpass(u32 b) {
    if ((b & 0x7F800000u) == 0x7F800000u && (b & 0x007FFFFFu) && !(b & 0x00400000u)) return b | 0x00400000u;
    return b;
}
// movss load/store: khong doi bit.
inline u32 spass(u32 b) { return b; }

#define LL_FN(name) template <int PC, class E> CallRet name(E& e, u32 ecx, u32 edx, const u32* a)
#define LL_UNUSED (void)edx; (void)a; (void)ecx

}  // namespace lua_lift
