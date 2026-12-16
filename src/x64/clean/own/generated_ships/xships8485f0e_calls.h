// xships8485f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships8485f0e_types.h"

namespace game::xships8485f0e {
constexpr u32 kTable_ShipyardStockRecord = 0xCF69A8;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 function_8484A0(Word self, Word a1) { return callVia<s32>(k3_008484A0, 0x8484A0, self, {a1}); }
inline s32 String_SplitQuoted(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0094EDC0, 0x94EDC0, self, edx_, {a1}); }
}
}
