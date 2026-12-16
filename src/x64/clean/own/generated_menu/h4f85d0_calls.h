#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4f85d0_types.h"

namespace game::h4f85d0 {
inline u8& g_E18CDC = global<u8>(0xE18CDC);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 FrontEndScreens_RecomputeRequests() { return call<s32>(0x4F7620, 0); }
inline s32 function_4F81D0(Word self, Word a1) { return callVia<s32>(k3_004F81D0, 0x4F81D0, self, {a1}); }
inline s32 function_4F8480(Word self, Word a1) { return call<s32>(0x4F8480, self, {a1}); }
}
}
