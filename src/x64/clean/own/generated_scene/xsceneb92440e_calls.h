// xsceneb92440e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneb92440e_types.h"

namespace game::xsceneb92440e {

namespace exe {
inline s32 ReserveNativeAnimationValues(Word self, Word a1) { return callVia<s32>(k3_00B92440, 0xB92440, self, {a1}); }
inline AssignNativeAnimationValues_2* AssignNativeAnimationValues(Word self, Word a1) { return callVia<AssignNativeAnimationValues_2*>(k3_00B926E0, 0xB926E0, self, {a1}); }
inline s32 DestroyNativeAnimationRecord(Word self) { return callVia<s32>(k3_00B928B0, 0xB928B0, self); }
inline CopyNativeAnimationRecord_2* CopyNativeAnimationRecord(Word self, Word a1) { return callVia<CopyNativeAnimationRecord_2*>(k3_00B92A50, 0xB92A50, self, {a1}); }
inline s32 ReserveNativeAnimationRecords(Word self, Word a1) { return callVia<s32>(k3_00B92AE0, 0xB92AE0, self, {a1}); }
inline s32 Vector14_Reserve(Word self, Word a1) { return call<s32>(0xB974B0, self, {a1}); }
inline s32 Vector14_Resize(Word self, Word a1) { return call<s32>(0xB97560, self, {a1}); }
inline Vector14* Vector14_Assign(Word self, Word a1) { return callVia<Vector14*>(k3_00B976A0, 0xB976A0, self, {a1}); }
inline s32 Vector20_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B985D0, 0xB985D0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
