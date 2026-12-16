// xships808cb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships808cb0e_types.h"

namespace game::xships808cb0e {
constexpr u32 kFunction_SensorTableRow_Construct = game::exe::fn::other::BSP_SensorTableRow_Construct;
constexpr u32 kFunction_SensorTableRow_Destruct = game::exe::fn::other::BSP_SensorTableRow_Destruct_00808230;
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_SensorClassTable = game::exe::var::rdata::rdata_D08FEC;   // table of functions
namespace exe {
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
}
}
