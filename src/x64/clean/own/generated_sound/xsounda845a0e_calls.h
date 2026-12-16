// xsounda845a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda845a0e_types.h"

namespace game::xsounda845a0e {
constexpr u32 kTable_SoundResource = 0xD5B118;   // table of functions
constexpr u32 kTable_SoundResourceOwner = 0xD5B210;   // table of functions
constexpr u32 kText_Out_of_sounjd_memory = 0xD5AB94;   // "Out of sounjd memory:"
constexpr u32 kText_SOUND_s_mem_d = 0xD5B1FC;   // "-SOUND <%s> mem %d"
constexpr u32 kText_WARNING_Resource_not_in_container_s = 0xD0DB14;   // "  WARNING: Resource not in container: %s"
constexpr u32 kText_removing_s = 0xD0DB04;   // "  removing %s"
constexpr u32 kText_sound_gui_error_fsb = 0xD19880;   // "sound/gui/error.fsb"
inline Ref<SoundSystem>& g_F8BBD8 = global<Ref<SoundSystem>>(0xF8BBD8);
inline s32& g_F8BBE4 = global<s32>(0xF8BBE4);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline SoundResourceCache* SoundSystem_GetResourceOwner(Word self) { return callVia<SoundResourceCache*>(k3_00A79910, 0xA79910, self); }
inline s32 SoundSystem_SampleFmodMemoryStats(Word a1) { return callVia<s32>(k3_00A7A460, 0xA7A460, 0, {a1}); }
inline s32 SoundResourceCacheRecord_DestroyStorage_Provisional(Word self) { return callVia<s32>(k3_00A842E0, 0xA842E0, self); }
inline s32 SoundResourceCacheRecords_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A84450, 0xA84450, self, {a1}); }
inline s32 SoundResourceCache_ResizeRecords_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A845A0, 0xA845A0, self, {a1}); }
inline s32 SoundResourceCacheRecord_Assign_Provisional(Word self, Word a1) { return call<s32>(0xA84680, self, {a1}); }
inline Object_14* SoundResourceCache_LoadOrClone_Provisional(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_14*>(k3_00A84740, 0xA84740, self, {a1, a2, a3, a4}); }
inline s32 SoundResourceOwner_DestroyBase(Word self) { return call<s32>(0xA85500, self); }
inline s32 SoundResourceCache_RemoveByAlias_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A85560, 0xA85560, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 NativeResourcePath_CopyConstructNormalized(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BEE780, 0xBEE780, self, edx_); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* stricmp(Word a1, Word a2) { return call<char*>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_C2DDEE(Word a1, Word a2) { return call<s32>(0xC2DDEE, 0, {a1, a2}); }
inline s32 function_C2DEC6(Word a1) { return call<s32>(0xC2DEC6, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 PooledStringList_AllocateSentinel() { return call<s32>(0x4C3020, 0); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return call<s32>(0x93F950, self, {a1}); }
}
}
