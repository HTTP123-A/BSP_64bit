// xmenu795d90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu795d90e_types.h"

namespace game::xmenu795d90e {

namespace exe {
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, self, edx_, {a1}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline Vec3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00427C90, game::exe::fn::other::BSP_Vector3f_SubtractTo, self, {a1, a2}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return callVia<s32>(k3_0042D7E0, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, self); }
inline s32 MovieKeyframe_Tick(Word self, Word a1) { return callVia<s32>(k3_0078E630, game::exe::fn::app::BSP_MovieKeyframe_Tick, self, {a1}); }
inline Object_19* function_793400(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_00793400, game::exe::fn::menu::fn_793400, self, {a1, a2}); }
inline Ref<MovieKeyframe>* function_796610(Word self) { return callVia<Ref<MovieKeyframe>*>(k3_00796610, game::exe::fn::menu::fn_796610, self); }
inline s32 function_796680(Word self, Word a1, Word a2) { return callVia<s32>(k3_00796680, game::exe::fn::menu::fn_796680, self, {a1, a2}); }
}
}
