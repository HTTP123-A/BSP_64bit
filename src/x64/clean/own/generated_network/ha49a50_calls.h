#pragma once
#include "ha49a50_types.h"

namespace game::ha49a50 {

namespace exe {
inline s32 function_A4D422(Word a1) { return call<s32>(game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 XSessionArbitrationRegister(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(game::exe::fn::network::XSessionArbitrationRegister, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
