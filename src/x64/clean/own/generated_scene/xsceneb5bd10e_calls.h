// xsceneb5bd10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb5bd10e_types.h"

namespace game::xsceneb5bd10e {
constexpr u32 kTable_vtable_D62B64 = 0xD62B64;   // table of functions
namespace exe {
inline s32 NativeShaderConstantRecord_CopyConstruct_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B38310, 0xB38310, self, {a1}); }
inline s32 NativeShaderConstantRecord_DefaultConstruct_Provisional(Word self) { return callVia<s32>(k3_00B5BB40, 0xB5BB40, self); }
inline s32 NativeSystemConstants_ReserveRecords_Provisional(Word self, Word a1) { return callVia<s32>(k3_00B5BD10, 0xB5BD10, self, {a1}); }
inline s32 Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegisters<s32>(0xB632D0, self, edx_); }
inline s32 NativeNodePool_ReturnRawSlot(Word self, Word a1) { return call<s32>(0xB6E490, self, {a1}); }
inline s32 Node_Destroy(Word self) { return call<s32>(0xB6F440, self); }
inline float AnimTrack_BezierValue(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00B75580, 0xB75580, 0, {a1, a2, a3, a4, a5}); }
inline s32 AnimTrack_BezierSolve(Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<s32>(0xB75610, 0, edx_, {a1, a2, a3, a4, a5}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_2* operator_new(Word a1) { return call<Object_2*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
}
}
