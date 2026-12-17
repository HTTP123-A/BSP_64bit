// xsounda82c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda82c60e_types.h"

namespace game::xsounda82c60e {
constexpr u32 kTable_SoundSample = game::exe::var::rdata::rdata_D5B074;   // table of functions
constexpr u32 kText_Out_of_sounjd_memory = game::exe::var::text::Out_of_sounjd_memory;   // "Out of sounjd memory:"
constexpr u32 kText_SOUND_s_mem_d = game::exe::var::text::SOUND_s_mem_d;   // "- SOUND <%s> mem %d "
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
namespace exe {
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 SoundSamplePointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7B3D0, game::exe::fn::sound::BSP_SoundSamplePointers_Resize, self, {a1}); }
inline s32 SoundSampleCache_RemoveByPointer(Word self, Word a1) { return callVia<s32>(k3_00A82B70, game::exe::fn::sound::BSP_SoundSampleCache_RemoveByPointer, self, {a1}); }
inline s32 STL_SoundSampleTree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A839C0, game::exe::fn::sound::STL_SoundSampleTree_EraseIterator, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_C2DDEE(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DDEE, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return callVia<s32>(k3_0093F950, game::exe::fn::sound::BSP_SoundSampleParameters_Resize, self, {a1}); }
}
}
