// xeffectsb05400_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb05400_types.h"

namespace game::xeffectsb05400 {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline float ParticleCurve_EvaluateLinear(Word self, Word a1) { return callFloatVia(k3_00AFFA70, game::exe::fn::script::BSP_ParticleCurve_EvaluateLinear, self, {a1}); }
inline float ParticleCurve_EvaluateCubic(Word self, Word a1) { return callFloatVia(k3_00AFFAE0, game::exe::fn::script::BSP_ParticleCurve_EvaluateCubic, self, {a1}); }
inline s32 RendererRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00B13180, game::exe::fn::render::BSP_RendererRecord_Assign, self, {a1}); }
inline s32 MaterialRecords_AssignBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B13310, game::exe::fn::render::BSP_MaterialRecords_AssignBackward, 0, {a1, a2, a3}); }
inline Object_8* Vector4f_Transform(Word self, Word a1, Word a2) { return callVia<Object_8*>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
}
}
