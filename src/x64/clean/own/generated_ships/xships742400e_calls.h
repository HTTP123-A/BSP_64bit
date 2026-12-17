// xships742400e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships742400e_types.h"

namespace game::xships742400e {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline float& g_F8758C = global<float>(game::exe::var::data::data_F8758C);
inline float& g_F87590 = global<float>(game::exe::var::data::data_F87590);
inline float& g_F87594 = global<float>(game::exe::var::data::data_F87594);
namespace exe {
inline Ref<Matrix>* operator_new(Word a1) { return call<Ref<Matrix>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 Entity_SetWorldPoseMatrix(Word self, Word a1) { return callVia<s32>(k3_00741E90, game::exe::fn::entity::setWorldPoseMatrix, self, {a1}); }
inline s32 LandFort_Destruct(Word self) { return callVia<s32>(k3_00745AA0, game::exe::fn::other::BSP_LandFort_Destruct, self); }
inline s32 CameraPath_SampleWorld(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B03C0, game::exe::fn::camera::BSP_CameraPath_SampleWorld, self, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline float Landscape_ForwardLocalHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0087FA20, game::exe::fn::ocean::BSP_Landscape_ForwardLocalHeight, self, {a1, a2}); }
inline Vec3* Landscape_ForwardLocalNormal(Word self, Word a1, Word a2, Word a3) { return callVia<Vec3*>(k3_0087FB90, game::exe::fn::ocean::BSP_Landscape_ForwardLocalNormal, self, {a1, a2, a3}); }
}
}
