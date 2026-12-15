// xships42eb90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships42eb90e_types.h"

namespace game::xships42eb90e {

namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 SubmarineCamera_CopyStateIfSameTarget(Word self, Word a1) { return call<s32>(0x42DFD0, self, {a1}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Object_2* function_798D70(Word self) { return call<Object_2*>(0x798D70, self); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return call<s32>(0x923840, self); }
}
}
