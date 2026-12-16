#pragma once
#include "hb66de0_types.h"

namespace game::hb66de0 {

namespace exe {
inline s32 function_A673D0(Word self) { return call<s32>(game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A673E0(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A673E0, self, edx_); }
inline s32 function_A67430(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::other::fn_A67430, self, edx_); }
}
}
