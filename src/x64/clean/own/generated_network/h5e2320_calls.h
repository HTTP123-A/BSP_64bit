#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5e2320_types.h"

namespace game::h5e2320 {
constexpr u32 kText_FE_unknown_mapname = 0xCEF1D8;   // "FE.unknown_mapname"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<LobbySettings>* const table_E1955C = &global<Ref<LobbySettings>>(0xE1955C);
inline s32& g_E19594 = global<s32>(0xE19594);
namespace exe {
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<s32>(0x4263B0, self, {a1, a2}); }
inline u32 Game_GetEffectiveGameMode(Word self) { return callVia<u32>(k3_004BCA50, 0x4BCA50, self); }
inline Object_7* LinkedList_NthNode(Word self, Word a1) { return callVia<Object_7*>(k3_004BE940, 0x4BE940, self, {a1}); }
inline s32* function_5732C0(Word self, Word a1) { return callVia<s32*>(k3_005732C0, 0x5732C0, self, {a1}); }
inline s32* function_573410(Word self, Word a1) { return callVia<s32*>(k3_00573410, 0x573410, self, {a1}); }
inline s32 function_575E80(Word self, Word a1) { return callVia<s32>(k3_00575E80, 0x575E80, self, {a1}); }
inline s32 function_575FD0(Word self, Word a1) { return callVia<s32>(k3_00575FD0, 0x575FD0, self, {a1}); }
inline s32 MultiLobbyOptionRegistry_GetSingleton(Word self) { return call<s32>(0x576B10, self); }
inline u8* function_5C49C0(Word self, Word a1) { return call<u8*>(0x5C49C0, self, {a1}); }
inline s32 function_5C6850(Word self, Word a1) { return call<s32>(0x5C6850, self, {a1}); }
inline s32 LobbySettings_GetOptionTable() { return callVia<s32>(k3_005E1990, 0x5E1990, 0); }
inline s32 LobbySettings_StepOption(Word self) { return callVia<s32>(k3_005E21B0, 0x5E21B0, self); }
}
}
