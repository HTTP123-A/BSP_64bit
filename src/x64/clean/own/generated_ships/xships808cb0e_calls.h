// xships808cb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships808cb0e_types.h"

namespace game::xships808cb0e {
constexpr u32 kFunction_SensorTableRow_Construct = 0x808200;
constexpr u32 kFunction_SensorTableRow_Destruct = 0x808230;
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_SensorClassTable = 0xD08FEC;   // table of functions
namespace exe {
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
}
}
