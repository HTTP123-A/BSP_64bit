#pragma once
#include "h6f47f0_types.h"

namespace game::h6f47f0 {
constexpr u32 kText_destroyed = 0xCE44D0;   // "destroyed"
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return call<s32>(0x41E870, self, {a1}); }
inline Object_4* GameSingleton_00e19a64_GetOrCreate(Word self) { return call<Object_4*>(0x4C1D10, self); }
inline s32 UnitInstance_SetHealth(Word self, Word a1) { return call<s32>(0x877B90, self, {a1}); }
}
}
