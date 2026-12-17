#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h585810_types.h"

namespace game::h585810 {
constexpr u32 kText_FE_pc_xsm_requireslive = game::exe::var::text::FE_pc_xsm_requireslive;   // "FE_pc.xsm_requireslive"
constexpr u32 kText_FE_pc_xsm_requiresmembership = game::exe::var::text::FE_pc_xsm_requiresmembership;   // "FE_pc.xsm_requiresmembership"
constexpr u32 kText_FE_pc_xsm_requiresmultiprivilege = game::exe::var::text::FE_pc_xsm_requiresmultiprivilege;   // "FE_pc.xsm_requiresmultiprivilege"
constexpr u32 kText_FE_xbox_xsm_requiresprofile = game::exe::var::text::FE_xbox_xsm_requiresprofile;   // "FE_xbox.xsm_requiresprofile"
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline bool XenonSystemManager_IsLiveEnabledAccount(Word self) { return callVia<bool>(k3_00A3E520, game::exe::fn::other::BSP_XenonSystemManager_IsLiveEnabledAccount, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline bool Platform_SelectedUserLiveByte() { return callVia<bool>(k3_004BB600, game::exe::fn::other::BSP_Platform_SelectedUserLiveByte, 0); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
}
}
