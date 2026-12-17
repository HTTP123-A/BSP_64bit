#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "traffic_config_load_party_pairs_types.h"

namespace game::scene_traffic_config_load_party_pairs {
namespace exe {
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline const char* LuaObject_GetString(Word self) { return callVia<const char*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline void LuaStateOwner_Close(Word self) { callVia<u32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline void LuaStateOwner_Construct(Word self) { callVia<u32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline void LuaObject_IterateFirst(Word self, Word a1, Word a2) { callVia<u32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline void LuaObject_IterateNext(Word self, Word a1, Word a2) { callVia<u32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline void LuaObject_Assign(Word self, Word a1) { callVia<u32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline void LuaObject_Destruct(Word self) { callVia<u32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByName(Word self, Word result, Word name) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {result, name}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline void LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { callVia<u32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline void LuaStateOwner_Open(Word self, Word a1) { callVia<u32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 STL_TrafficGroupList_AllocateSentinel() { return callVia<s32>(k3_00485270, game::exe::fn::other::STL_TrafficGroupList_AllocateSentinel, 0); }
inline String* TrafficPairMap_LookupOrInsert(Word self, Word name) { return callVia<String*>(k3_0049C9C0, game::exe::fn::other::BSP_TrafficPairMap_LookupOrInsert, self, {name}); }
}
}
