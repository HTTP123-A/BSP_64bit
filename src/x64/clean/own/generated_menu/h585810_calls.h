#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h585810_types.h"

namespace game::h585810 {
constexpr u32 kText_FE_pc_xsm_requireslive = 0xCE7CF0;   // "FE_pc.xsm_requireslive"
constexpr u32 kText_FE_pc_xsm_requiresmembership = 0xCEF84C;   // "FE_pc.xsm_requiresmembership"
constexpr u32 kText_FE_pc_xsm_requiresmultiprivilege = 0xCEF86C;   // "FE_pc.xsm_requiresmultiprivilege"
constexpr u32 kText_FE_xbox_xsm_requiresprofile = 0xCEF830;   // "FE_xbox.xsm_requiresprofile"
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline bool XenonSystemManager_IsLiveEnabledAccount(Word self) { return callVia<bool>(k3_00A3E520, 0xA3E520, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, 0xA3EAD0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline bool Platform_SelectedUserLiveByte() { return call<bool>(0x4BB600, 0); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
}
}
