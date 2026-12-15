#pragma once
#include "h700770_types.h"

namespace game::h700770 {

namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline float function_B6DC90(Word self, Word a1) { return callFloat(0xB6DC90, self, {a1}); }
inline s32 UnitInstance_UpdateTimers(Word self, Word a1) { return call<s32>(0x956600, self, {a1}); }
}
}
