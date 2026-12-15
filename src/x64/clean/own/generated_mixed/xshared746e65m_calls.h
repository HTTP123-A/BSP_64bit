// xshared746e65m_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshared746e65m_types.h"

namespace game::xshared746e65m {
constexpr u32 kText_kemeny = 0xCFFD90;   // "kemeny"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return call<s32>(0x408720, self, {a1, a2}); }
inline Object_4* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return call<Object_4*>(0x718870, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return call<s32>(0x74D190, self, {a1}); }
inline s32 VehicleClass_BindModelData(Word self) { return call<s32>(0x95F500, self); }
}
}
