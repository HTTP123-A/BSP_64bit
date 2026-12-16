// xeffectsb05400_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsb05400_types.h"

namespace game::xeffectsb05400 {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline float ParticleCurve_EvaluateLinear(Word self, Word a1) { return callFloat(0xAFFA70, self, {a1}); }
inline float ParticleCurve_EvaluateCubic(Word self, Word a1) { return callFloat(0xAFFAE0, self, {a1}); }
inline s32 RendererRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00B13180, 0xB13180, self, {a1}); }
inline s32 MaterialRecords_AssignBackward(Word a1, Word a2, Word a3) { return call<s32>(0xB13310, 0, {a1, a2, a3}); }
inline Object_8* Vector4f_Transform(Word self, Word a1, Word a2) { return call<Object_8*>(0xB62D10, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
}
}
