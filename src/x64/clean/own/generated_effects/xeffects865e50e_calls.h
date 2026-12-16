// xeffects865e50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects865e50e_types.h"

namespace game::xeffects865e50e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_ParticleResourceCache = 0xD0DB54;   // table of functions
constexpr u32 kTable_ParticleResourceCache_ = 0xD0DB40;   // table of functions
inline s32& g_CE221C = global<s32>(0xCE221C);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(0xE188A8);
inline Ref<Object_13>& g_F87668 = global<Ref<Object_13>>(0xF87668);
namespace exe {
inline bool LightningStorm_Update(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00BC0510, 0xBC0510, self, {a1, a2, a3}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_8* operator_new(Word a1) { return call<Object_8*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline s32 EffectNamedRecord14_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0086CDB0, 0x86CDB0, self, {a1}); }
inline s32 EffectComponentReferenceArray_Reserve(Word self, Word a1) { return call<s32>(0x86E770, self, {a1}); }
}
}
