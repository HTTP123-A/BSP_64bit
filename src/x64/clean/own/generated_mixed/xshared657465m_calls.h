// xshared657465m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshared657465m_types.h"

namespace game::xshared657465m {

namespace exe {
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::entity::watchEnds, self, edx_); }
}
}
