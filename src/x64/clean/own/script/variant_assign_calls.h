#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "variant_assign_types.h"

namespace game::script_variant_assign {

namespace exe {
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 MissionLuaVariant_InitializeHeader(Word self) { return callVia<s32>(k3_006EEAF0, game::exe::fn::script::BSP_MissionLuaVariant_InitializeHeader, self); }
inline s32 MissionLuaVariant_InitTag6(Word self) { return callVia<s32>(k3_0074FB30, game::exe::fn::script::BSP_MissionLuaVariant_InitTag6, self); }
inline s32 function_781F20(Word self, Word a1) { return callVia<s32>(k3_00781F20, game::exe::fn::script::fn_781F20, self, {a1}); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, game::exe::fn::other::variant_clear_00886920, self); }
}
}
