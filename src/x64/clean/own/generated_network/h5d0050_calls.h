#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5d0050_types.h"

namespace game::h5d0050 {
constexpr u32 kText_SwapPlayer1 = game::exe::var::text::SwapPlayer1;   // "SwapPlayer1"
constexpr u32 kText_SwapPlayer2 = game::exe::var::text::SwapPlayer2;   // "SwapPlayer2"
constexpr u32 kText_globals_joinmessage = game::exe::var::text::globals_joinmessage;   // "globals.joinmessage"
constexpr u32 kText_globals_leftmessage = game::exe::var::text::globals_leftmessage;   // "globals.leftmessage"
constexpr u32 kText_globals_swapmessage = game::exe::var::text::globals_swapmessage;   // "globals.swapmessage"
constexpr u32 kText_ingame_multi_notsurrender = game::exe::var::text::ingame_multi_notsurrender;   // "ingame.multi_notsurrender"
constexpr u32 kText_ingame_multi_surrender = game::exe::var::text::ingame_multi_surrender;   // "ingame.multi_surrender"
constexpr u32 kText_lostunitplayername = game::exe::var::text::lostunitplayername;   // "lostunitplayername"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(game::exe::var::mission::translator);
namespace exe {
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9FAD0, game::exe::fn::mission::translate, self, {a1, a2}); }
inline s32 LuaObject_SetString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67630, game::exe::fn::luaObject::setString, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, game::exe::fn::other::BSP_WideString_Destruct, self); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<s32>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
inline s32 WideString_Assign(Word self, Word a1) { return callVia<s32>(k3_004C5E20, game::exe::fn::menu::assignWide, self, {a1}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline s32 STL_ChatOverlayList_DestroyNodeValue(Word self) { return callVia<s32>(k3_005CF0F0, game::exe::fn::other::STL_ChatOverlayList_DestroyNodeValue, self); }
inline s32 STL_ChatHistoryList_DestroyNodeValue(Word self) { return callVia<s32>(k3_005CF180, game::exe::fn::other::STL_ChatHistoryList_DestroyNodeValue, self); }
inline s32 function_5CF6C0(Word self, Word a1) { return callVia<s32>(k3_005CF6C0, game::exe::fn::other::fn_5CF6C0, self, {a1}); }
inline s32 function_5CF760(Word self, Word a1) { return callVia<s32>(k3_005CF760, game::exe::fn::other::fn_5CF760, self, {a1}); }
inline s32 STL_ChatOverlayList_Erase(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005CF8A0, game::exe::fn::other::STL_ChatOverlayList_Erase, self, {a1, a2, a3}); }
inline s32 STL_ChatHistoryList_Erase(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005CF9B0, game::exe::fn::other::STL_ChatHistoryList_Erase, self, {a1, a2, a3}); }
inline Object_11* STL_ChatOverlayList_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_11*>(k3_005CFA40, game::exe::fn::other::STL_ChatOverlayList_BuyNode, 0, {a1, a2, a3}); }
inline Object_11* STL_ChatHistoryList_BuyNode(Word a1, Word a2, Word a3) { return callVia<Object_11*>(k3_005CFAE0, game::exe::fn::other::STL_ChatHistoryList_BuyNode, 0, {a1, a2, a3}); }
inline s32 WarningManager_DispatchChatChannel(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00985F30, game::exe::fn::other::BSP_WarningManager_DispatchChatChannel, self, {a1, a2, a3}); }
}
}
