#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9481a0_types.h"

namespace game::h9481a0 {
constexpr u32 kText_enemyHorizontal = 0xD19958;   // "enemyHorizontal"
constexpr u32 kText_enemyVertical = 0xD1993C;   // "enemyVertical"
constexpr u32 kText_formationHorizontal = 0xD19928;   // "formationHorizontal"
constexpr u32 kText_ownHorizontal = 0xD19968;   // "ownHorizontal"
constexpr u32 kText_ownVertical = 0xD1994C;   // "ownVertical"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBD68D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
}
}
