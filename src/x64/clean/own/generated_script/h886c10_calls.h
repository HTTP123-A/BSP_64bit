#pragma once
#include "h886c10_types.h"

namespace game::h886c10 {

namespace exe {
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return call<s32>(0x426060, self, {a1}); }
inline s32 MissionLuaVariant_InitializeHeader(Word self) { return call<s32>(0x6EEAF0, self); }
inline s32 MissionLuaVariant_InitTag6(Word self) { return call<s32>(0x74FB30, self); }
inline s32 function_781F20(Word self, Word a1) { return call<s32>(0x781F20, self, {a1}); }
inline s32 variant_clear(Word self) { return call<s32>(0x886920, self); }
}
}
