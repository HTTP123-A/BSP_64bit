#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb437f0_types.h"

namespace game::hb437f0 {

namespace exe {
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, 0xB65F50, self); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, 0xB66380, self, {a1}); }
inline bool LuaObject_IsUnbound(Word self) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {self}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline void LuaObject_IterateFirst(Word self, Word a1, Word a2) { callVia<u32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline void LuaObject_IterateNext(Word self, Word a1, Word a2) { call(0xB67190, self, {a1, a2}); }
inline void LuaObject_Destruct(Word self) { call(0xB67700, self); }
inline String* LuaObject_ConstructStringOrDefault(Word self, Word result, Word other) { return call<String*>(0xB685C0, self, {result, other}); }
}
}
