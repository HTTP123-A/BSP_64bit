#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5e2320_types.h"

namespace game::h5e2320 {
constexpr u32 kText_FE_unknown_mapname = game::exe::var::text::FE_unknown_mapname;   // "FE.unknown_mapname"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<LobbySettings>* const table_E1955C = &global<Ref<LobbySettings>>(game::exe::var::data::data_E1955C);
inline s32& g_E19594 = global<s32>(game::exe::var::data::data_E19594);
namespace exe {
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<s32>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline u32 Game_GetEffectiveGameMode(Word self) { return callVia<u32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline Object_7* LinkedList_NthNode(Word self, Word a1) { return callVia<Object_7*>(k3_004BE940, game::exe::fn::other::BSP_LinkedList_NthNode, self, {a1}); }
inline s32* function_5732C0(Word self, Word a1) { return callVia<s32*>(k3_005732C0, game::exe::fn::network::fn_5732C0, self, {a1}); }
inline s32* function_573410(Word self, Word a1) { return callVia<s32*>(k3_00573410, game::exe::fn::network::fn_573410, self, {a1}); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, game::exe::fn::network::fn_575E80, self, {a1}); }
inline s32 function_575FD0(Word self, Word a1) { return callVia<s32>(k3_00575FD0, game::exe::fn::network::fn_575FD0, self, {a1}); }
inline s32 MultiLobbyOptionRegistry_GetSingleton(Word self) { return callVia<s32>(k3_00576B10, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, self); }
inline u8* function_5C49C0(Word self, Word a1) { return callVia<u8*>(k3_005C49C0, game::exe::fn::network::fn_5C49C0, self, {a1}); }
inline s32 function_5C6850(Word self, Word a1) { return callVia<s32>(k3_005C6850, game::exe::fn::network::fn_5C6850, self, {a1}); }
inline s32 LobbySettings_GetOptionTable() { return callVia<s32>(k3_005E1990, game::exe::fn::network::BSP_LobbySettings_GetOptionTable, 0); }
inline s32 LobbySettings_StepOption(Word self) { return callVia<s32>(k3_005E21B0, game::exe::fn::network::BSP_LobbySettings_StepOption, self); }
}
}
