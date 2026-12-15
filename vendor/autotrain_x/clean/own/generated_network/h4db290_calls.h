#pragma once
#include "h4db290_types.h"

namespace game::h4db290 {
constexpr u32 kFunction_PromptResult_CloseHostedGame = 0x4DB260;
constexpr u32 kFunction_PromptResult_SetPresence = 0x4DB240;
constexpr u32 kText_FE_crossplatform_notsupported = 0xCE7BF8;   // "FE.crossplatform_notsupported"
constexpr u32 kText_FE_xbox_xsm_inviteotherplayer = 0xCE7B4C;   // "FE_xbox.xsm_inviteotherplayer"
constexpr u32 kText_FE_xbox_xsm_invitesameconsole = 0xCE7BD8;   // "FE_xbox.xsm_invitesameconsole"
constexpr u32 kText_FE_xbox_xsm_invitewarning = 0xCE7BB8;   // "FE_xbox.xsm_invitewarning|.\n|"
constexpr u32 kText_FE_xbox_xsm_joinotherplayer = 0xCE7B30;   // "FE_xbox.xsm_joinotherplayer"
constexpr u32 kText_FE_xbox_xsm_joinwarning = 0xCE7B9C;   // "FE_xbox.xsm_joinwarning|.\n|"
constexpr u32 kText_FE_xbox_xsm_profilechanged = 0xCE7C38;   // "FE_xbox.xsm_profilechanged"
constexpr u32 kText_FE_xbox_xsm_storageremovedauto = 0xCE7C18;   // "FE_xbox.xsm_storageremovedauto"
constexpr u32 kText_globals_areyousure = 0xCE7B6C;   // "globals.areyousure"
constexpr u32 kText_globals_willendsession = 0xCE7B80;   // "globals.willendsession|.\n|"
inline u8& g_E188AE = global<u8>(0xE188AE);
inline Ref<XLiveSystem>& g_F8A2FC = global<Ref<XLiveSystem>>(0xF8A2FC);
inline Ref<XLiveSystem>& g_F8ABE8 = global<Ref<XLiveSystem>>(0xF8ABE8);
inline Ref<StorageOperation>& g_109CECC = global<Ref<StorageOperation>>(0x109CECC);
namespace exe {
inline bool XenonSystemManager_IsProfileChangePending(Word self) { return call<bool>(0xA3E3B0, self); }
inline bool XenonSystemManager_TakeStorageRemoved(Word self, Word a1) { return call<bool>(0xA3E420, self, {a1}); }
inline bool XenonSystemManager_TakeInviteAccepted(Word self, Word a1) { return call<bool>(0xA3E440, self, {a1}); }
inline Object_7* XenonSystemManager_GetAcceptedInviteInfo(Word self) { return call<Object_7*>(0xA3E460, self); }
inline String* XenonSystemManager_FindSlotForInvitee(Word self) { return call<String*>(0xA3E470, self); }
inline s32 XenonSystemManager_FindSlotForInviter(Word self) { return call<s32>(0xA3E4B0, self); }
inline String* XenonSystemManager_GetActiveUserSlot(Word self) { return call<String*>(0xA3EAC0, self); }
inline s32 XLiveSystem_Pump(Word self, Word edi_) { return callWith<s32>(0xA409F0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline Object_9* XLiveSystem_GetCurrentSessionInfo(Word self) { return call<Object_9*>(0xA43560, self); }
inline s32 function_A4D434(Word a1, Word a2) { return call<s32>(0xA4D434, 0, {a1, a2}); }
inline s32 StorageOperation_ResetAvailability(Word self) { return call<s32>(0xBD3450, self); }
inline s32 NativeString_DestroyStorage(Word self) { return call<s32>(0x41DD20, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return call<s32>(0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return call<s32>(0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 NativeString_Append(Word self, Word a1) { return call<s32>(0x425E10, self, {a1}); }
inline bool XenonSystemManager_IsSignedIntoLive(Word self) { return call<bool>(0x4B44F0, self); }
inline bool Game_SessionLocalSideCheck(Word self) { return call<bool>(0x4BB8A0, self); }
inline s32 Game_OnInitTitle(Word self) { return call<s32>(0x4C9A70, self); }
inline s32 Game_LeaveSession(Word self) { return call<s32>(0x4CCCC0, self); }
inline s32 Game_SetPausedByPlatform(Word self) { return call<s32>(0x4CEB40, self); }
inline s32 Game_RequestReturnToTitle(Word self) { return call<s32>(0x4D7F90, self); }
inline s32 Game_SetUserPresenceContextForMode(Word self) { return call<s32>(0x4D8000, self); }
inline s32 Game_SetHintPause(Word self, Word a1) { return call<s32>(0x4D94F0, self, {a1}); }
inline s32 Game_SetSystemPause(Word self, Word a1) { return call<s32>(0x4D95F0, self, {a1}); }
inline s32 FrontEnd_TeardownForSession(Word self) { return call<s32>(0x4DB190, self); }
inline s32 MenuPromptScreen_DismissAll(Word self) { return call<s32>(0x530650, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return call<s32>(0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
}
}
