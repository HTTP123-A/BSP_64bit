// xeffectsaffe20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsaffe20e_types.h"

namespace game::xeffectsaffe20e {
constexpr u32 kTable_RenderEffectBase = game::exe::var::rdata::rdata_D5E140;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 NamedPointerListArray_AddUnderName(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AFF290, game::exe::fn::other::BSP_NamedPointerListArray_AddUnderName, self, {a1, a2, a3}); }
inline s32 ParticleRows_SortDescending(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B05420, game::exe::fn::effects::BSP_ParticleRows_SortDescending, self, edx_, {a1}); }
inline Matrix* Node_GetLocalMatrix(Word self) { return callVia<Matrix*>(k3_00B6DB60, game::exe::fn::ship::movePeriscope, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline Object_9* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Object_9*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
}
}
