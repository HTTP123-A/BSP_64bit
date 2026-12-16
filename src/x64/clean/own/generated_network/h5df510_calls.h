#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5df510_types.h"

namespace game::h5df510 {
constexpr Ref<char> kEmptyText{0xE19605};
constexpr u32 kText_0 = 0xCE43BC;   // "0"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_UnlockDLCMinimum = 0xCEB170;   // "UnlockDLCMinimum"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Missions>& g_E198AC = global<Ref<Missions>>(0xE198AC);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline const char* LuaObject_GetString(Word self) { return call<const char*>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline String* LuaObject_ConstructStringOrDefault(Word self, Word out, Word other) { return call<String*>(0xB685C0, self, {out, other}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a, Word b) { return call<s32>(0xBF7FBF, 0, {a, b}); }
inline s32 atoi(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, 0x467CF0, self, {a1, a2}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline NameNode* PooledStringList_AllocateSentinel() { return call<NameNode*>(0x4C3020, 0); }
inline NameNode* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<NameNode*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 function_5DA670(Word self) { return callVia<s32>(k3_005DA670, 0x5DA670, self); }
inline s32 STL_List_Sort(Word self) { return call<s32>(0x5DF1A0, self); }
}
}
