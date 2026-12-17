// xeffects865e50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects865e50e_types.h"

namespace game::xeffects865e50e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_ParticleResourceCache = game::exe::var::rdata::rdata_D0DB54;   // table of functions
constexpr u32 kTable_ParticleResourceCache_ = game::exe::var::rdata::rdata_D0DB40;   // table of functions
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline Ref<Object_20>& g_E188A8 = global<Ref<Object_20>>(game::exe::var::theGame);
inline Ref<Object_13>& g_F87668 = global<Ref<Object_13>>(game::exe::var::effects::particleFilesObject);
namespace exe {
inline bool LightningStorm_Update(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00BC0510, game::exe::fn::render::BSP_LightningStorm_Update, self, {a1, a2, a3}); }
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_8* operator_new(Word a1) { return call<Object_8*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
inline s32 EffectNamedRecord14_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0086CDB0, game::exe::fn::other::BSP_EffectNamedRecord14_CopyConstruct, self, {a1}); }
inline s32 EffectComponentReferenceArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086E770, game::exe::fn::other::BSP_EffectComponentReferenceArray_Reserve, self, {a1}); }
}
}
