// xmenua4c920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenua4c920e_types.h"

namespace game::xmenua4c920e {
constexpr u32 kImport_BinkGoto_12 = game::exe::var::import::binkw32_BinkGoto_12;   // import
constexpr u32 kImport_BinkOpen_8 = game::exe::var::import::binkw32_BinkOpen_8;   // import
constexpr u32 kImport_BinkPause_8 = game::exe::var::import::binkw32_BinkPause_8;   // import
constexpr u32 kImport_BinkSetSoundTrack_8 = game::exe::var::import::binkw32_BinkSetSoundTrack_8;   // import
constexpr u32 kImport_BinkSetVolume_12 = game::exe::var::import::binkw32_BinkSetVolume_12;   // import
constexpr u32 kTable_MovieFileBase = game::exe::var::rdata::rdata_D24DF0;   // table of functions
inline s32& g_CE23C8 = global<s32>(game::exe::var::import::binkw32_BinkSetVolume_12);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline Object_3* MovieDecoder_ApplyVolume(Word self, Word a1) { return callVia<Object_3*>(k3_00A4C980, game::exe::fn::other::BSP_MovieDecoder_ApplyVolume, self, {a1}); }
inline bool MovieDecoder_Open(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00A4CA40, game::exe::fn::other::BSP_MovieDecoder_Open, self, {a1, a2, a3}); }
inline s32 MovieDecoder_EnsureFrameSeconds(Word self) { return callVia<s32>(k3_00A4CC10, game::exe::fn::app::BSP_MovieDecoder_EnsureFrameSeconds, self); }
inline s32 MovieDecoder_DestructState(Word self) { return callVia<s32>(k3_00A4CF30, game::exe::fn::other::BSP_MovieDecoder_DestructState, self); }
inline bool MovieDecoder_BeginOpen(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00A4CFB0, game::exe::fn::other::BSP_MovieDecoder_BeginOpen, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool VFS_ProbeAndReplaceFileName(Word self, Word a1) { return callVia<bool>(k3_00BDD600, game::exe::fn::files::BSP_VFS_ProbeAndReplaceFileName, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
}
}
