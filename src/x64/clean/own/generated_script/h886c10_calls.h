#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h886c10_types.h"

namespace game::h886c10 {

namespace exe {
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 MissionLuaVariant_InitializeHeader(Word self) { return callVia<s32>(k3_006EEAF0, 0x6EEAF0, self); }
inline s32 MissionLuaVariant_InitTag6(Word self) { return callVia<s32>(k3_0074FB30, 0x74FB30, self); }
inline s32 function_781F20(Word self, Word a1) { return callVia<s32>(k3_00781F20, 0x781F20, self, {a1}); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, 0x886920, self); }
}
}
