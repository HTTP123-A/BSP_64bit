// xships878ac0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships878ac0e_types.h"

namespace game::xships878ac0e {
constexpr u32 kTable_DamageableSection = game::exe::var::rdata::rdata_D0DF04;   // table of functions
namespace exe {
inline s32 DamageableSection_Assign(Word self, Word a1) { return callVia<s32>(k3_00878790, game::exe::fn::other::BSP_DamageableSection_Assign, self, {a1}); }
inline DamageableSection* DamageableSection_CopyConstruct(Word self, Word a1) { return callVia<DamageableSection*>(k3_00878B40, game::exe::fn::other::BSP_DamageableSection_CopyConstruct, self, {a1}); }
inline s32 DamageableSection_UninitializedFill(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_008798F0, game::exe::fn::app::BSP_DamageableSection_UninitializedFill, self, edx_, {a1, a2, a3, a4}); }
}
}
