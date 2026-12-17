#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9481a0_types.h"

namespace game::h9481a0 {
constexpr u32 kText_enemyHorizontal = game::exe::var::text::enemyHorizontal;   // "enemyHorizontal"
constexpr u32 kText_enemyVertical = game::exe::var::text::enemyVertical;   // "enemyVertical"
constexpr u32 kText_formationHorizontal = game::exe::var::text::formationHorizontal;   // "formationHorizontal"
constexpr u32 kText_ownHorizontal = game::exe::var::text::ownHorizontal;   // "ownHorizontal"
constexpr u32 kText_ownVertical = game::exe::var::text::ownVertical;   // "ownVertical"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BD68D0, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
}
}
