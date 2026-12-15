// xships809a80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships809a80e_types.h"

namespace game::xships809a80e {

namespace exe {
inline float Segment2f_PointDistance(Word self, Word edx_, Word a1) { return callFloatRegisters(0x419AB0, self, edx_, {a1}); }
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegisters<s32>(0x803510, self, edx_); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
