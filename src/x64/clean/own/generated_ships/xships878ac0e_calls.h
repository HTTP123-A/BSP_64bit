// xships878ac0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships878ac0e_types.h"

namespace game::xships878ac0e {
constexpr u32 kTable_DamageableSection = 0xD0DF04;   // table of functions
namespace exe {
inline s32 DamageableSection_Assign(Word self, Word a1) { return call<s32>(0x878790, self, {a1}); }
inline DamageableSection* DamageableSection_CopyConstruct(Word self, Word a1) { return call<DamageableSection*>(0x878B40, self, {a1}); }
inline s32 DamageableSection_UninitializedFill(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x8798F0, self, edx_, {a1, a2, a3, a4}); }
}
}
