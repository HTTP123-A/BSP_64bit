// xships84eb80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships84eb80e_types.h"

namespace game::xships84eb80e {
inline Ref<Ref<Object_2>>& g_F87560 = global<Ref<Ref<Object_2>>>(game::exe::var::data::data_F87560);
inline s32& g_F87564 = global<s32>(game::exe::var::data::data_F87564);
namespace exe {
inline float HitRecord_HullDamage(Word self, Word a1) { return callFloatVia(k3_00470510, game::exe::fn::ship::rollFromTorpedo, self, {a1}); }
inline float HitRecord_WorstPart(Word self, Word a1, Word a2) { return callFloatVia(k3_004706D0, game::exe::fn::units::worstPart, self, {a1, a2}); }
inline s32 Stationary_CheckDestroyed(Word self) { return callVia<s32>(k3_0084EB80, game::exe::fn::other::BSP_Stationary_CheckDestroyed, self); }
}
}
