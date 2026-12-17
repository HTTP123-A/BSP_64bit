#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "player_records_load_scoring_types.h"

namespace game::mission_player_records_load_scoring {
namespace exe {
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline char* LuaObject_GetString(Word self) { return callVia<char*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline bool LuaObject_IsUnbound(Word self, Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, self, {a1}); }
inline void LuaStateOwner_Close(Word self) { callVia<u32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline void LuaStateOwner_Construct(Word self) { callVia<u32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline void LuaObject_IterateFirst(Word self, Word a1, Word a2) { callVia<u32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline void LuaObject_IterateNext(Word self, Word a1, Word a2) { callVia<u32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline void LuaObject_Destruct(Word self) { callVia<u32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline void LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { callVia<u32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline void LuaStateOwner_Open(Word self, Word a1) { callVia<u32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 ReconCategory_IndexFromName(Word self) { return callVia<s32>(k3_0085BCE0, game::exe::fn::other::BSP_ReconCategory_IndexFromName, self); }
inline float* PointsByClass_At(Word self, Word a1) { return callVia<float*>(k3_0090E740, game::exe::fn::score::ofKind, self, {a1}); }
inline PointsByClass* PointsByPair_At(Word self, Word a1) { return callVia<PointsByClass*>(k3_009119E0, game::exe::fn::menu::fn_9119E0, self, {a1}); }
inline void MissionPlayerRecords_Reset(Word self) { callVia<u32>(k3_00916980, game::exe::fn::missionPlayerRecords::reset, self); }
}
}
