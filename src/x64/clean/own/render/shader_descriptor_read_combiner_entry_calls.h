#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "shader_descriptor_read_combiner_entry_types.h"

namespace game::render_shader_descriptor_read_combiner_entry {

namespace exe {
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline bool LuaObject_IsUnbound(Word self) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {self}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline void LuaObject_IterateFirst(Word self, Word a1, Word a2) { callVia<u32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline void LuaObject_IterateNext(Word self, Word a1, Word a2) { callVia<u32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline void LuaObject_Destruct(Word self) { callVia<u32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline String* LuaObject_ConstructStringOrDefault(Word self, Word result, Word other) { return callVia<String*>(k3_00B685C0, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, self, {result, other}); }
}
}
