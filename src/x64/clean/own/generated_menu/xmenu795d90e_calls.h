// xmenu795d90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu795d90e_types.h"

namespace game::xmenu795d90e {

namespace exe {
inline Vec3* Vector3f_TransformAffinePointViaScratch(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_00414D10, 0x414D10, self, edx_, {a1}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline Vec3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return call<Vec3*>(0x427C90, self, {a1, a2}); }
inline s32 EntityPose_GetWorldMatrix(Word self) { return call<s32>(0x42D7E0, self); }
inline s32 MovieKeyframe_Tick(Word self, Word a1) { return callVia<s32>(k3_0078E630, 0x78E630, self, {a1}); }
inline Object_19* function_793400(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_00793400, 0x793400, self, {a1, a2}); }
inline Ref<MovieKeyframe>* function_796610(Word self) { return call<Ref<MovieKeyframe>*>(0x796610, self); }
inline s32 function_796680(Word self, Word a1, Word a2) { return call<s32>(0x796680, self, {a1, a2}); }
}
}
