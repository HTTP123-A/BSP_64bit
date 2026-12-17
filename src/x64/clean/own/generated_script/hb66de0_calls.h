#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb66de0_types.h"

namespace game::hb66de0 {

namespace exe {
inline s32 function_A673D0(Word self) { return callVia<s32>(k3_00A673D0, game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A673E0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A673E0, game::exe::fn::other::fn_A673E0, self, edx_); }
inline s32 function_A67430(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A67430, game::exe::fn::other::fn_A67430, self, edx_); }
}
}
