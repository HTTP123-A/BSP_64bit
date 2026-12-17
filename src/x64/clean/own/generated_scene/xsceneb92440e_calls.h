// xsceneb92440e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb92440e_types.h"

namespace game::xsceneb92440e {

namespace exe {
inline s32 ReserveNativeAnimationValues(Word self, Word a1) { return callVia<s32>(k3_00B92440, game::exe::fn::models::BSP_ReserveNativeAnimationValues_00b92440, self, {a1}); }
inline AssignNativeAnimationValues_2* AssignNativeAnimationValues(Word self, Word a1) { return callVia<AssignNativeAnimationValues_2*>(k3_00B926E0, game::exe::fn::models::BSP_AssignNativeAnimationValues_00b926e0, self, {a1}); }
inline s32 DestroyNativeAnimationRecord(Word self) { return callVia<s32>(k3_00B928B0, game::exe::fn::models::BSP_DestroyNativeAnimationRecord_00b928b0, self); }
inline CopyNativeAnimationRecord_2* CopyNativeAnimationRecord(Word self, Word a1) { return callVia<CopyNativeAnimationRecord_2*>(k3_00B92A50, game::exe::fn::models::BSP_CopyNativeAnimationRecord_00b92a50, self, {a1}); }
inline s32 ReserveNativeAnimationRecords(Word self, Word a1) { return callVia<s32>(k3_00B92AE0, game::exe::fn::models::BSP_ReserveNativeAnimationRecords_00b92ae0, self, {a1}); }
inline s32 Vector14_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B974B0, game::exe::fn::other::BSP_Vector14_Reserve, self, {a1}); }
inline s32 Vector14_Resize(Word self, Word a1) { return callVia<s32>(k3_00B97560, game::exe::fn::other::BSP_Vector14_Resize, self, {a1}); }
inline Vector14* Vector14_Assign(Word self, Word a1) { return callVia<Vector14*>(k3_00B976A0, game::exe::fn::other::BSP_Vector14_Assign, self, {a1}); }
inline s32 Vector20_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B985D0, game::exe::fn::other::BSP_Vector20_Reserve, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
