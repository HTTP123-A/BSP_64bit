// xships749000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships749000e_types.h"

namespace game::xships749000e {
constexpr u32 kTable_VehicleClassCFF790 = 0xCFF790;   // table of functions
constexpr u32 kTable_VehicleClassCFF790_ = 0xCFF78C;   // table of functions
constexpr u32 kText_MLandFort = 0xCFF7BC;   // "MLandFort"
namespace exe {
inline s32 VehicleClass_ConstructBase(Word self) { return call<s32>(0x749050, self); }
}
}
