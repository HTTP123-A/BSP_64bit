// xships6dfd40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships6dfd40e_types.h"

namespace game::xships6dfd40e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
namespace exe {
inline u32 PointEffect_StopChildren(Word self) { return call<u32>(0x867B10, self); }
}
}
