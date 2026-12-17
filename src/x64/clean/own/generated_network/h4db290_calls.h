#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4db290_types.h"

namespace game::h4db290 {
constexpr u32 kFunction_PromptResult_CloseHostedGame = game::exe::fn::other::BSP_PromptResult_CloseHostedGame;
constexpr u32 kFunction_PromptResult_SetPresence = game::exe::fn::other::BSP_PromptResult_SetPresence;
constexpr u32 kText_FE_crossplatform_notsupported = game::exe::var::text::FE_crossplatform_notsupported;   // "FE.crossplatform_notsupported"
constexpr u32 kText_FE_xbox_xsm_inviteotherplayer = game::exe::var::text::FE_xbox_xsm_inviteotherplayer;   // "FE_xbox.xsm_inviteotherplayer"
constexpr u32 kText_FE_xbox_xsm_invitesameconsole = game::exe::var::text::FE_xbox_xsm_invitesameconsole;   // "FE_xbox.xsm_invitesameconsole"
constexpr u32 kText_FE_xbox_xsm_invitewarning = game::exe::var::rdata::rdata_CE7BB8;   // "FE_xbox.xsm_invitewarning|.\n|"
constexpr u32 kText_FE_xbox_xsm_joinotherplayer = game::exe::var::text::FE_xbox_xsm_joinotherplayer;   // "FE_xbox.xsm_joinotherplayer"
constexpr u32 kText_FE_xbox_xsm_joinwarning = game::exe::var::rdata::rdata_CE7B9C;   // "FE_xbox.xsm_joinwarning|.\n|"
constexpr u32 kText_FE_xbox_xsm_profilechanged = game::exe::var::text::FE_xbox_xsm_profilechanged;   // "FE_xbox.xsm_profilechanged"
constexpr u32 kText_FE_xbox_xsm_storageremovedauto = game::exe::var::text::FE_xbox_xsm_storageremovedauto;   // "FE_xbox.xsm_storageremovedauto"
constexpr u32 kText_globals_areyousure = game::exe::var::text::globals_areyousure;   // "globals.areyousure"
constexpr u32 kText_globals_willendsession = game::exe::var::rdata::rdata_CE7B80;   // "globals.willendsession|.\n|"
inline u8& g_E188AE = global<u8>(game::exe::var::mission::windowIsAway);
inline Ref<XLiveSystem>& g_F8A2FC = global<Ref<XLiveSystem>>(game::exe::var::networkSession);
inline Ref<XLiveSystem>& g_F8ABE8 = global<Ref<XLiveSystem>>(game::exe::var::users);
inline Ref<StorageOperation>& g_109CECC = global<Ref<StorageOperation>>(game::exe::var::mission::storage);
namespace exe {
inline bool XenonSystemManager_IsProfileChangePending(Word self) { return callVia<bool>(k3_00A3E3B0, game::exe::fn::other::BSP_XenonSystemManager_IsProfileChangePending, self); }
inline bool XenonSystemManager_TakeStorageRemoved(Word self, Word a1) { return callVia<bool>(k3_00A3E420, game::exe::fn::other::BSP_XenonSystemManager_TakeStorageRemoved, self, {a1}); }
inline bool XenonSystemManager_TakeInviteAccepted(Word self, Word a1) { return callVia<bool>(k3_00A3E440, game::exe::fn::other::BSP_XenonSystemManager_TakeInviteAccepted, self, {a1}); }
inline Object_7* XenonSystemManager_GetAcceptedInviteInfo(Word self) { return callVia<Object_7*>(k3_00A3E460, game::exe::fn::other::BSP_XenonSystemManager_GetAcceptedInviteInfo, self); }
inline String* XenonSystemManager_FindSlotForInvitee(Word self) { return callVia<String*>(k3_00A3E470, game::exe::fn::other::BSP_XenonSystemManager_FindSlotForInvitee, self); }
inline s32 XenonSystemManager_FindSlotForInviter(Word self) { return callVia<s32>(k3_00A3E4B0, game::exe::fn::other::BSP_XenonSystemManager_FindSlotForInviter, self); }
inline String* XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<String*>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XLiveSystem_Pump(Word self, Word edi_) { return callWith<s32>(game::exe::fn::network::BSP_XLiveSystem_Pump, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline Object_9* XLiveSystem_GetCurrentSessionInfo(Word self) { return callVia<Object_9*>(k3_00A43560, game::exe::fn::network::BSP_XLiveSystem_GetCurrentSessionInfo, self); }
inline s32 function_A4D434(Word a1, Word a2) { return callVia<s32>(k3_00A4D434, game::exe::fn::network::fn_A4D434, 0, {a1, a2}); }
inline s32 StorageOperation_ResetAvailability(Word self) { return callVia<s32>(k3_00BD3450, game::exe::fn::mission::storageCheckAgain, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline bool XenonSystemManager_IsSignedIntoLive(Word self) { return callVia<bool>(k3_004B44F0, game::exe::fn::other::BSP_XenonSystemManager_IsSignedIntoLive, self); }
inline bool Game_SessionLocalSideCheck(Word self) { return callVia<bool>(k3_004BB8A0, game::exe::fn::network::BSP_Game_SessionLocalSideCheck, self); }
inline s32 Game_OnInitTitle(Word self) { return callVia<s32>(k3_004C9A70, game::exe::fn::mission::showTitle, self); }
inline s32 Game_LeaveSession(Word self) { return callVia<s32>(k3_004CCCC0, game::exe::fn::mission::leaveSession, self); }
inline s32 Game_SetPausedByPlatform(Word self) { return callVia<s32>(k3_004CEB40, game::exe::fn::other::BSP_Game_SetPausedByPlatform, self); }
inline s32 Game_RequestReturnToTitle(Word self) { return callVia<s32>(k3_004D7F90, game::exe::fn::other::BSP_Game_RequestReturnToTitle, self); }
inline s32 Game_SetUserPresenceContextForMode(Word self) { return callVia<s32>(k3_004D8000, game::exe::fn::hud::BSP_Game_SetUserPresenceContextForMode, self); }
inline s32 Game_SetHintPause(Word self, Word a1) { return callVia<s32>(k3_004D94F0, game::exe::fn::game::setHintPause, self, {a1}); }
inline s32 Game_SetSystemPause(Word self, Word a1) { return callVia<s32>(k3_004D95F0, game::exe::fn::game::setPause, self, {a1}); }
inline s32 FrontEnd_TeardownForSession(Word self) { return callVia<s32>(k3_004DB190, game::exe::fn::mission::closeMenus, self); }
inline s32 MenuPromptScreen_DismissAll(Word self) { return callVia<s32>(k3_00530650, game::exe::fn::hud::BSP_MenuPromptScreen_DismissAll, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
}
}
