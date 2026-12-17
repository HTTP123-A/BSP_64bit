// xships665cc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships665cc0e_types.h"

namespace game::xships665cc0e {
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_7* Manager21D0_CountEntryEvent(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_0048CA60, game::exe::fn::other::BSP_Manager21D0_CountEntryEvent, self, {a1, a2}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_004D8A50, game::exe::fn::camera::BSP_GameInputContexts_PushLevel_004d8a50, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 STL_TagDispatch(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00664940, game::exe::fn::other::STL_TagDispatch_00664940, 0, {a1, a2, a3}); }
inline Object_2* function_6680B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_2*>(k3_006680B0, game::exe::fn::ships::fn_6680B0, self, {a1, a2, a3, a4, a5}); }
inline s32 CameraPath_DeriveKnots(Word self) { return callVia<s32>(k3_007AF150, game::exe::fn::camera::BSP_CameraPath_DeriveKnots, self); }
}
}
