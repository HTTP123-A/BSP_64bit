// xai479bc0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai479bc0_types.h"

namespace game::xai479bc0 {
constexpr u32 kTable_SessionMessage = 0xCFDE8C;   // table of functions
inline Ref<Object_35>& g_E188A8 = global<Ref<Object_35>>(0xE188A8);
namespace exe {
inline s32 MaterialSamplerStates_Reserve(Word self, Word a1) { return call<s32>(0xB40BE0, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline s32 TracerParameterCurve_ReserveRecords(Word self, Word a1) { return call<s32>(0xBABFE0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline Object_7* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<Object_7*>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline s32 function_5804B0(Word self) { return call<s32>(0x5804B0, self); }
inline s32 function_589620() { return callVia<s32>(k3_00589620, 0x589620, 0); }
inline s32 Math_WrapAngleInPlace_Provisional(Word self) { return call<s32>(0x605070, self); }
inline s32 ProjectileShot_Destruct(Word self) { return call<s32>(0x6E25A0, self); }
inline s32 STL_FillWords(Word a1, Word a2, Word a3) { return call<s32>(0x724840, 0, {a1, a2, a3}); }
inline s32 STL_MoveWordsBackward(Word a1, Word a2, Word a3) { return call<s32>(0x724860, 0, {a1, a2, a3}); }
inline s32 STL_MoveWords(Word a1, Word a2, Word a3) { return call<s32>(0x725230, 0, {a1, a2, a3}); }
inline s32 STL_FillNWords(Word a1, Word a2, Word a3) { return call<s32>(0x7259B0, 0, {a1, a2, a3}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 function_827FF0(Word self) { return call<s32>(0x827FF0, self); }
inline s32 function_8286F0(Word self) { return call<s32>(0x8286F0, self); }
inline s32 STL_Fill24(Word a1, Word a2, Word a3) { return call<s32>(0x829880, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopy24(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x829C30, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82AAF0(Word a1, Word a2, Word a3) { return call<s32>(0x82AAF0, 0, {a1, a2, a3}); }
inline s32 function_82AED0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082AED0, 0x82AED0, self, {a1, a2, a3}); }
inline s32 function_82B320(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x82B320, self, {a1, a2, a3}); }
inline s32 function_82B7B0() { return callVia<s32>(k3_0082B7B0, 0x82B7B0, 0); }
inline s32 Shipyard_CollectLiveHangarObjects(Word self, Word a1) { return callVia<s32>(k3_00848410, 0x848410, self, {a1}); }
inline s32 UnitTickElement_Destruct(Word self) { return call<s32>(0x875490, self); }
inline Object_42* STL_DamageableCrewTree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_42*>(0x87B260, self, {a1, a2, a3, a4}); }
inline s32 Entity_DestructBase(Word self) { return call<s32>(0x925780, self); }
}
}
