#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5e0db0_types.h"

namespace game::h5e0db0 {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen = 0xCF23E4;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen_ = 0xCF23D0;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen__ = 0xCF23B0;   // table of functions
inline Ref<Object_3>& g_E198B4 = global<Ref<Object_3>>(0xE198B4);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 function_AA83F0(Word self) { return callVia<s32>(k3_00AA83F0, 0xAA83F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 MultiChatScreen_ClearLogs(Word self) { return callVia<s32>(k3_005CFB80, 0x5CFB80, self); }
inline s32 LobbyMapEntry_Destruct(Word self) { return callVia<s32>(k3_005DACA0, 0x5DACA0, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
