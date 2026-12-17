// xsounda845a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda845a0e_types.h"

namespace game::xsounda845a0e {
constexpr u32 kTable_SoundResource = game::exe::var::rdata::rdata_D5B118;   // table of functions
constexpr u32 kTable_SoundResourceOwner = game::exe::var::rdata::rdata_D5B210;   // table of functions
constexpr u32 kText_Out_of_sounjd_memory = game::exe::var::text::Out_of_sounjd_memory;   // "Out of sounjd memory:"
constexpr u32 kText_SOUND_s_mem_d = game::exe::var::text::SOUND_s_mem_d_D5B1FC;   // "-SOUND <%s> mem %d"
constexpr u32 kText_WARNING_Resource_not_in_container_s = game::exe::var::text::WARNING_Resource_not_in_container_s;   // "  WARNING: Resource not in container: %s"
constexpr u32 kText_removing_s = game::exe::var::text::removing_s;   // "  removing %s"
constexpr u32 kText_sound_gui_error_fsb = game::exe::var::text::sound_gui_error_fsb;   // "sound/gui/error.fsb"
inline Ref<SoundSystem>& g_F8BBD8 = global<Ref<SoundSystem>>(game::exe::var::mission::sounds);
inline s32& g_F8BBE4 = global<s32>(game::exe::var::data::data_F8BBE4);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline SoundResourceCache* SoundSystem_GetResourceOwner(Word self) { return callVia<SoundResourceCache*>(k3_00A79910, game::exe::fn::files::BSP_SoundSystem_GetResourceOwner, self); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, 0, {a1}); }
inline s32 SoundResourceCacheRecord_DestroyStorage_Provisional(Word self) { return callVia<s32>(k3_00A842E0, game::exe::fn::files::BSP_SoundResourceCacheRecord_DestroyStorage_Prov, self); }
inline s32 SoundResourceCacheRecords_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A84450, game::exe::fn::files::BSP_SoundResourceCacheRecords_Reserve, self, {a1}); }
inline s32 SoundResourceCache_ResizeRecords_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A845A0, game::exe::fn::files::BSP_SoundResourceCache_ResizeRecords_Provisional, self, {a1}); }
inline s32 SoundResourceCacheRecord_Assign_Provisional(Word self, Word a1) { return call<s32>(game::exe::fn::files::BSP_SoundResourceCacheRecord_Assign_Provisional, self, {a1}); }
inline Object_14* SoundResourceCache_LoadOrClone_Provisional(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_14*>(k3_00A84740, game::exe::fn::files::BSP_SoundResourceCache_LoadOrClone_Provisional, self, {a1, a2, a3, a4}); }
inline s32 SoundResourceOwner_DestroyBase(Word self) { return callVia<s32>(k3_00A85500, game::exe::fn::files::BSP_SoundResourceOwner_DestroyBase, self); }
inline s32 SoundResourceCache_RemoveByAlias_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A85560, game::exe::fn::files::BSP_SoundResourceCache_RemoveByAlias_Provisional, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 NativeResourcePath_CopyConstructNormalized(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE780, game::exe::fn::files::BSP_NativeResourcePath_CopyConstructNormalized, self, edx_); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* stricmp(Word a1, Word a2) { return callVia<char*>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_C2DDEE(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_C2DDEE, 0, {a1, a2}); }
inline s32 function_C2DEC6(Word a1) { return call<s32>(game::exe::fn::other::fn_C2DEC6, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 PooledStringList_AllocateSentinel() { return callVia<s32>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return callVia<s32>(k3_0093F950, game::exe::fn::sound::BSP_SoundSampleParameters_Resize, self, {a1}); }
}
}
