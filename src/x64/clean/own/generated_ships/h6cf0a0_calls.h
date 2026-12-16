#pragma once
#include "h6cf0a0_types.h"

namespace game::h6cf0a0 {

namespace exe {
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::entity::watchEnds, self, edx_); }
}
}
