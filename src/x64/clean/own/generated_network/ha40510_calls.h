#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha40510_types.h"

namespace game::ha40510 {
constexpr u32 kText_FE_xbox_xsm_SignIn_Question = 0xD242B4;   // "FE_xbox.xsm_SignIn_Question"
constexpr u32 kText_FE_xbox_xsm_SignIn_Title = 0xD242D0;   // "FE_xbox.xsm_SignIn_Title"
constexpr u32 kText_FE_xbox_xsm_signin_continuewithoutsignin = 0xD24260;   // "FE_xbox.xsm_signin_continuewithoutsigningin_pc"
constexpr u32 kText_FE_xbox_xsm_signin_signinuser_pc = 0xD24290;   // "FE_xbox.xsm_signin_signinuser_pc"
constexpr u32 kText_XenonSystemManager_ChangeState_To_d = 0xD240B0;   // " ...   XenonSystemManager  ChangeState To %d"
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(0xF8BC4C);
namespace exe {
inline s32 XLiveSystem_ResetUiSlots(Word self) { return callVia<s32>(k3_00A3E700, 0xA3E700, self); }
inline s32 XLiveSystem_BuildStoragePath(Word self) { return callVia<s32>(k3_00A3ED10, 0xA3ED10, self); }
inline s32 XenonSystemManager_ResetSignInState(Word self) { return callVia<s32>(k3_00A40020, 0xA40020, self); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return call<s32>(0xA4D42E, 0, {a1, a2, a3}); }
inline s32 XUserGetSigninInfo(Word a1, Word a2, Word a3) { return call<s32>(0xA4D560, 0, {a1, a2, a3}); }
inline s32 XShowSigninUI(Word a1, Word a2) { return call<s32>(0xA4D5BA, 0, {a1, a2}); }
inline s32 XShowMessageBoxUI(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return call<s32>(0xA4D5C0, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return call<s32>(0xA9FAD0, self, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word a1, Word a2) { return call<s32>(0x4254B0, 0, {a1, a2}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, 0x436430, self); }
}
}
