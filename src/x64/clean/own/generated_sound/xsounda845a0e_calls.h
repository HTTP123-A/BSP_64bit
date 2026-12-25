// xsounda845a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda845a0e_types.h"

namespace game::xsounda845a0e {
constexpr u32 kTable_SoundResourceOwner = game::exe::var::rdata::rdata_D5B210;   // table of functions
constexpr u32 kText_sound_gui_error_fsb = game::exe::var::text::sound_gui_error_fsb;   // "sound/gui/error.fsb"
namespace exe {
inline s32 SoundResourceCacheRecord_DestroyStorage_Provisional(Word self) { return callVia<s32>(k3_00A842E0, game::exe::fn::files::BSP_SoundResourceCacheRecord_DestroyStorage_Prov, self); }
inline s32 SoundResourceCacheRecords_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A84450, game::exe::fn::files::BSP_SoundResourceCacheRecords_Reserve, self, {a1}); }
inline s32 SoundResourceCache_ResizeRecords_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A845A0, game::exe::fn::files::BSP_SoundResourceCache_ResizeRecords_Provisional, self, {a1}); }
inline Object_14* SoundResourceCache_LoadOrClone_Provisional(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_14*>(k3_00A84740, game::exe::fn::files::BSP_SoundResourceCache_LoadOrClone_Provisional, self, {a1, a2, a3, a4}); }
inline s32 SoundResourceOwner_DestroyBase(Word self) { return callVia<s32>(k3_00A85500, game::exe::fn::files::BSP_SoundResourceOwner_DestroyBase, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 PooledStringList_AllocateSentinel() { return callVia<s32>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 SoundSampleParameters_Resize(Word self, Word a1) { return callVia<s32>(k3_0093F950, game::exe::fn::sound::BSP_SoundSampleParameters_Resize, self, {a1}); }
}
}
