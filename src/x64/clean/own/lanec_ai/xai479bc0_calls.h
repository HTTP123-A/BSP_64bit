// xai479bc0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai479bc0_types.h"

namespace game::xai479bc0 {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CFDE8C;   // table of functions
inline Ref<Object_35>& g_E188A8 = global<Ref<Object_35>>(game::exe::var::theGame);
namespace exe {
inline s32 MaterialSamplerStates_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B40BE0, game::exe::fn::render::BSP_MaterialSamplerStates_Reserve, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 TracerParameterCurve_ReserveRecords(Word self, Word a1) { return callVia<s32>(k3_00BABFE0, game::exe::fn::effects::BSP_TracerParameterCurve_ReserveRecords, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline Object_7* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 function_5804B0(Word self) { return callVia<s32>(k3_005804B0, game::exe::fn::scene::fn_5804B0, self); }
inline s32 function_589620() { return callVia<s32>(k3_00589620, game::exe::fn::scene::fn_589620, 0); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return callVia<s32>(k3_00605070, game::exe::fn::other::BSP_Math_WrapAngleInPlace_Provisional, self); }
inline s32 ProjectileShot_Destruct(Word self) { return callVia<s32>(k3_006E25A0, game::exe::fn::other::BSP_ProjectileShot_Destruct, self); }
inline s32 STL_FillWords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00724840, game::exe::fn::other::STL_FillWords_00724840, 0, {a1, a2, a3}); }
inline s32 STL_MoveWordsBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00724860, game::exe::fn::other::STL_MoveWordsBackward_00724860, 0, {a1, a2, a3}); }
inline s32 STL_MoveWords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00725230, game::exe::fn::other::STL_MoveWords_00725230, 0, {a1, a2, a3}); }
inline s32 STL_FillNWords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007259B0, game::exe::fn::other::STL_FillNWords_007259b0, 0, {a1, a2, a3}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 function_827FF0(Word self) { return callVia<s32>(k3_00827FF0, game::exe::fn::other::fn_827FF0, self); }
inline s32 function_8286F0(Word self) { return callVia<s32>(k3_008286F0, game::exe::fn::other::fn_8286F0, self); }
inline s32 STL_Fill24(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00829880, game::exe::fn::other::STL_Fill24_00829880, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopy24(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00829C30, game::exe::fn::app::STL_UninitializedCopy24_00829C30, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82AAF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082AAF0, game::exe::fn::other::fn_82AAF0, 0, {a1, a2, a3}); }
inline s32 function_82AED0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082AED0, game::exe::fn::ships::fn_82AED0, self, {a1, a2, a3}); }
inline s32 function_82B320(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082B320, game::exe::fn::other::fn_82B320, self, {a1, a2, a3}); }
inline s32 function_82B7B0() { return callVia<s32>(k3_0082B7B0, game::exe::fn::ships::fn_82B7B0, 0); }
inline s32 Shipyard_CollectLiveHangarObjects(Word self, Word a1) { return callVia<s32>(k3_00848410, game::exe::fn::ships::BSP_Shipyard_CollectLiveHangarObjects, self, {a1}); }
inline s32 UnitTickElement_Destruct(Word self) { return callVia<s32>(k3_00875490, game::exe::fn::other::BSP_UnitTickElement_Destruct, self); }
inline Object_42* STL_DamageableCrewTree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_42*>(k3_0087B260, game::exe::fn::other::STL_DamageableCrewTree_InsertHint_0087B260, self, {a1, a2, a3, a4}); }
inline s32 Entity_DestructBase(Word self) { return callVia<s32>(k3_00925780, game::exe::fn::ship::destructProp, self); }
}
}
