#pragma once
#include "own/shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "platform_events_types.h"

namespace game::h4db290 {
inline u8& g_E188AE = global<u8>(game::exe::var::mission::windowIsAway);
inline Ref<XLiveSystem>& g_F8ABE8 = global<Ref<XLiveSystem>>(game::exe::var::users);
inline Ref<StorageOperation>& g_109CECC = owners::storage<Ref<StorageOperation>>();
namespace exe {
inline bool XenonSystemManager_IsProfileChangePending(Word self) { return callVia<bool>(k3_00A3E3B0, game::exe::fn::other::BSP_XenonSystemManager_IsProfileChangePending, self); }
inline bool XenonSystemManager_TakeStorageRemoved(Word self, Word a1) { return callVia<bool>(k3_00A3E420, game::exe::fn::other::BSP_XenonSystemManager_TakeStorageRemoved, self, {a1}); }
inline bool XenonSystemManager_TakeInviteAccepted(Word self, Word a1) { return callVia<bool>(k3_00A3E440, game::exe::fn::other::BSP_XenonSystemManager_TakeInviteAccepted, self, {a1}); }
inline s32 XLiveSystem_Pump(Word self, Word edi_) { return callWith<s32>(game::exe::fn::network::BSP_XLiveSystem_Pump, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 StorageOperation_ResetAvailability(Word self) { return callVia<s32>(k3_00BD3450, game::exe::fn::mission::storageCheckAgain, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 Game_OnInitTitle(Word self) { return callVia<s32>(k3_004C9A70, game::exe::fn::mission::showTitle, self); }
inline s32 Game_LeaveSession(Word self) { return callVia<s32>(k3_004CCCC0, game::exe::fn::mission::leaveSession, self); }
inline s32 Game_SetPausedByPlatform(Word self) { return callVia<s32>(k3_004CEB40, game::exe::fn::other::BSP_Game_SetPausedByPlatform, self); }
inline s32 Game_RequestReturnToTitle(Word self) { return callVia<s32>(k3_004D7F90, game::exe::fn::other::BSP_Game_RequestReturnToTitle, self); }
inline s32 Game_SetHintPause(Word self, Word a1) { return callVia<s32>(k3_004D94F0, game::exe::fn::game::setHintPause, self, {a1}); }
inline s32 Game_SetSystemPause(Word self, Word a1) { return callVia<s32>(k3_004D95F0, game::exe::fn::game::setPause, self, {a1}); }
inline s32 FrontEnd_TeardownForSession(Word self) { return callVia<s32>(k3_004DB190, game::exe::fn::mission::closeMenus, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
}
}
