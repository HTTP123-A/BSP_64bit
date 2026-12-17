#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h440e10_types.h"

namespace game::h440e10 {
constexpr u32 kText_Class = game::exe::var::text::Class;   // "Class"
constexpr u32 kText_DeviceClass = game::exe::var::text::DeviceClass;   // "DeviceClass"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_SetObject(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B675D0, game::exe::fn::mission::setValueAtName, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 UnitTickableEntity_SEntityInitSlotA4(Word self) { return callVia<s32>(k3_0087BF80, game::exe::fn::app::BSP_UnitTickableEntity_SEntityInitSlotA4, self); }
inline LuaObject* MissionEntity_LuaSelfObject(Word self, Word a1) { return callVia<LuaObject*>(k3_00927B40, game::exe::fn::scriptArgs::thisTableOf, self, {a1}); }
}
}
