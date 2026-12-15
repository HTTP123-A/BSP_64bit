// xsceneb92440e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsceneb92440e_types.h"

namespace game::xsceneb92440e {

namespace exe {
inline s32 ReserveNativeAnimationValues(Word self, Word a1) { return call<s32>(0xB92440, self, {a1}); }
inline AssignNativeAnimationValues_2* AssignNativeAnimationValues(Word self, Word a1) { return call<AssignNativeAnimationValues_2*>(0xB926E0, self, {a1}); }
inline s32 DestroyNativeAnimationRecord(Word self) { return call<s32>(0xB928B0, self); }
inline CopyNativeAnimationRecord_2* CopyNativeAnimationRecord(Word self, Word a1) { return call<CopyNativeAnimationRecord_2*>(0xB92A50, self, {a1}); }
inline s32 ReserveNativeAnimationRecords(Word self, Word a1) { return call<s32>(0xB92AE0, self, {a1}); }
inline s32 Vector14_Reserve(Word self, Word a1) { return call<s32>(0xB974B0, self, {a1}); }
inline s32 Vector14_Resize(Word self, Word a1) { return call<s32>(0xB97560, self, {a1}); }
inline Vector14* Vector14_Assign(Word self, Word a1) { return call<Vector14*>(0xB976A0, self, {a1}); }
inline s32 Vector20_Reserve(Word self, Word a1) { return call<s32>(0xB985D0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
