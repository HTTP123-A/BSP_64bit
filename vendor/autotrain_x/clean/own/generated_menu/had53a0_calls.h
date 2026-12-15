#pragma once
#include "had53a0_types.h"

namespace game::had53a0 {
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 function_AD40D0(Word self) { return call<s32>(0xAD40D0, self); }
inline s32 function_AD4B60(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xAD4B60, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
