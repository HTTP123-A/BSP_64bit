// xsceneb5bd10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb5bd10e_types.h"

namespace game::xsceneb5bd10e {
constexpr u32 kTable_vtable_D62B64 = game::exe::var::rdata::rdata_D62B64;   // table of functions
namespace exe {
inline s32 NativeShaderConstantRecord_CopyConstruct_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B38310, game::exe::fn::render::BSP_NativeShaderConstantRecord_CopyConstruct_Pro, self, {a1}); }
inline s32 NativeShaderConstantRecord_DefaultConstruct_Provisional(Word self) { return callVia<s32>(k3_00B5BB40, game::exe::fn::render::BSP_NativeShaderConstantRecord_DefaultConstruct, self); }
inline s32 NativeSystemConstants_ReserveRecords_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B5BD10, game::exe::fn::other::BSP_NativeSystemConstants_ReserveRecords_Provisi, self, {a1}); }
inline s32 Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B632D0, game::exe::fn::cameraInput::inverse, self, edx_); }
inline s32 NativeNodePool_ReturnRawSlot(Word self, Word a1) { return callVia<s32>(k3_00B6E490, game::exe::fn::nativeNodePool::returnRawSlot, self, {a1}); }
inline s32 Node_Destroy(Word self) { return callVia<s32>(k3_00B6F440, game::exe::fn::render::endNode, self); }
inline float AnimTrack_BezierValue(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00B75580, game::exe::fn::models::BSP_AnimTrack_BezierValue, 0, {a1, a2, a3, a4, a5}); }
inline s32 AnimTrack_BezierSolve(Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_00B75610, game::exe::fn::models::BSP_AnimTrack_BezierSolve, 0, edx_, {a1, a2, a3, a4, a5}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_2* operator_new(Word a1) { return call<Object_2*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
}
}
