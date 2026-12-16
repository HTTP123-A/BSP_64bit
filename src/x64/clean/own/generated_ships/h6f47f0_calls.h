#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6f47f0_types.h"

namespace game::h6f47f0 {
constexpr u32 kText_destroyed = game::exe::var::text::destroyed;   // "destroyed"
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_4* GameSingleton_00e19a64_GetOrCreate(Word self) { return callVia<Object_4*>(k3_004C1D10, game::exe::fn::app::BSP_GameSingleton_00e19a64_GetOrCreate, self); }
inline s32 UnitInstance_SetHealth(Word self, Word a1) { return callVia<s32>(k3_00877B90, game::exe::fn::fort::setMasterHealth, self, {a1}); }
}
}
