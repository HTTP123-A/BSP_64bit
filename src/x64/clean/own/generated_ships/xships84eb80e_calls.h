// xships84eb80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships84eb80e_types.h"

namespace game::xships84eb80e {
inline Ref<Ref<Object_2>>& g_F87560 = global<Ref<Ref<Object_2>>>(0xF87560);
inline s32& g_F87564 = global<s32>(0xF87564);
namespace exe {
inline float HitRecord_HullDamage(Word self, Word a1) { return callFloat(0x470510, self, {a1}); }
inline float HitRecord_WorstPart(Word self, Word a1, Word a2) { return callFloat(0x4706D0, self, {a1, a2}); }
inline s32 Stationary_CheckDestroyed(Word self) { return call<s32>(0x84EB80, self); }
}
}
