#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5d0050_types.h"

namespace game::h5d0050 {
constexpr u32 kText_SwapPlayer1 = 0xCF1A74;   // "SwapPlayer1"
constexpr u32 kText_SwapPlayer2 = 0xCF1A68;   // "SwapPlayer2"
constexpr u32 kText_globals_joinmessage = 0xCF1A40;   // "globals.joinmessage"
constexpr u32 kText_globals_leftmessage = 0xCF1A2C;   // "globals.leftmessage"
constexpr u32 kText_globals_swapmessage = 0xCF1A54;   // "globals.swapmessage"
constexpr u32 kText_ingame_multi_notsurrender = 0xCF19F8;   // "ingame.multi_notsurrender"
constexpr u32 kText_ingame_multi_surrender = 0xCF1A14;   // "ingame.multi_surrender"
constexpr u32 kText_lostunitplayername = 0xCF19E4;   // "lostunitplayername"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(0xF8BC4C);
namespace exe {
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return call<s32>(0xA9FAD0, self, {a1, a2}); }
inline s32 LuaObject_SetString(Word self, Word a1, Word a2) { return call<s32>(0xB67630, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, 0x436430, self); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(0x436630, self, {a1}); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, 0x4C53E0, self, {a1, a2}); }
inline s32 WideString_Assign(Word self, Word a1) { return callVia<s32>(k3_004C5E20, 0x4C5E20, self, {a1}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return call<s32>(0x4C5E60, self, {a1}); }
inline s32 STL_ChatOverlayList_DestroyNodeValue(Word self) { return call<s32>(0x5CF0F0, self); }
inline s32 STL_ChatHistoryList_DestroyNodeValue(Word self) { return call<s32>(0x5CF180, self); }
inline s32 function_5CF6C0(Word self, Word a1) { return call<s32>(0x5CF6C0, self, {a1}); }
inline s32 function_5CF760(Word self, Word a1) { return call<s32>(0x5CF760, self, {a1}); }
inline s32 STL_ChatOverlayList_Erase(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5CF8A0, self, {a1, a2, a3}); }
inline s32 STL_ChatHistoryList_Erase(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5CF9B0, self, {a1, a2, a3}); }
inline Object_11* STL_ChatOverlayList_BuyNode(Word a1, Word a2, Word a3) { return call<Object_11*>(0x5CFA40, 0, {a1, a2, a3}); }
inline Object_11* STL_ChatHistoryList_BuyNode(Word a1, Word a2, Word a3) { return call<Object_11*>(0x5CFAE0, 0, {a1, a2, a3}); }
inline s32 WarningManager_DispatchChatChannel(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x985F30, self, {a1, a2, a3}); }
}
}
