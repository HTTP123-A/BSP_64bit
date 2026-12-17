// xsavebb4db0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsavebb4db0e_types.h"

namespace game::xsavebb4db0e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_PakArchiveRegistry = game::exe::var::rdata::rdata_D64188;   // table of functions
constexpr u32 kTable_PakArchiveRegistry_ = game::exe::var::rdata::rdata_D64190;   // table of functions
constexpr u32 kTable_PakArchiveRegistry__ = game::exe::var::rdata::rdata_D6418C;   // table of functions
namespace exe {
inline s32 PakArchiveRegistry_ScalarDeletingDestructor(Word self, Word a1) { return callVia<s32>(k3_00BB5410, game::exe::fn::files::BSP_PakArchiveRegistry_ScalarDeletingDestructor, self, {a1}); }
inline s32 MPKG_ReadFixedHeaderFields(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB8850, game::exe::fn::other::BSP_MPKG_ReadFixedHeaderFields, 0, {a1, a2, a3}); }
inline String* MPKG_ReadEntryName(Word self, Word a1, Word a2) { return callVia<String*>(k3_00BB9090, game::exe::fn::other::BSP_MPKG_ReadEntryName, self, {a1, a2}); }
inline MPKG* MPKG_CopyEntryRecord(Word self, Word a1) { return callVia<MPKG*>(k3_00BB9330, game::exe::fn::other::BSP_MPKG_CopyEntryRecord, self, {a1}); }
inline s32 NativeMpkgEntries_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BB93A0, game::exe::fn::other::BSP_NativeMpkgEntries_Reserve, self, {a1}); }
inline s32 MPKG_AppendEntryRecord(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_MPKG_AppendEntryRecord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MPKG_ParseDirectoryEntry(Word self, Word a1) { return callVia<s32>(k3_00BB95B0, game::exe::fn::other::BSP_MPKG_ParseDirectoryEntry, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
