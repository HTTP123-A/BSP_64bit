// xsounda77d10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda77d10e_types.h"

namespace game::xsounda77d10e {
constexpr u32 kTable_StreamedDialogLogical = 0xD58E5C;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 StreamedDialogConfiguration_Destroy(Word self) { return callVia<s32>(k3_00A77DD0, 0xA77DD0, self); }
inline s32 StreamedDialogRecord_Destroy(Word self) { return callVia<s32>(k3_004C87F0, 0x4C87F0, self); }
}
}
