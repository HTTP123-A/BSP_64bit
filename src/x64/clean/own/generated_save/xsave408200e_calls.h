// xsave408200e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave408200e_types.h"

namespace game::xsave408200e {
constexpr u32 kText_x = game::exe::var::rdata::rdata_CE438C;   // ",\n"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_D68364;   // "] = "
constexpr u32 kText_x__ = game::exe::var::rdata::rdata_CF8284;   // " = "
inline Ref<SaveStorage>& g_109CECC = global<Ref<SaveStorage>>(game::exe::var::mission::storage);
inline s32& g_109CEE0 = global<s32>(game::exe::var::data::data_109CEE0);
inline u8& g_109CEE4 = global<u8>(game::exe::var::mission::scrambled);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 SaveStorage_AppendArchiveBytes(Word self, Word a1) { return callVia<s32>(k3_00BD49B0, game::exe::fn::mission::appendText, self, {a1}); }
inline s32 ArchiveTextWriter_EmitCompactEncoded(Word a1, Word a2) { return callVia<s32>(k3_00BD6100, game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::mission::writeToFile, 0, {a1, a2, a3, a4}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 Grid_StepDirection8(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00412010, game::exe::fn::other::BSP_Grid_StepDirection8, self, edx_, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_AppendInt(Word self, Word a1) { return callVia<s32>(k3_004CACA0, game::exe::fn::other::BSP_NativeString_AppendInt, self, {a1}); }
inline s32 NativeString_AppendFloat(Word self, Word a1) { return callVia<s32>(k3_00781740, game::exe::fn::other::BSP_NativeString_AppendFloat, self, {a1}); }
}
}
