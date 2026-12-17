// xsavebb98f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsavebb98f0e_types.h"

namespace game::xsavebb98f0e {
constexpr u32 kTable_MsarProvider = game::exe::var::rdata::rdata_D643C4;   // table of functions
constexpr u32 kText_msar = game::exe::var::text::msar;   // ".msar"
inline Ref<SaveStorage>& g_109CECC = global<Ref<SaveStorage>>(game::exe::var::mission::storage);
inline s32& g_109CEE0 = global<s32>(game::exe::var::data::data_109CEE0);
inline u8& g_109CEE4 = global<u8>(game::exe::var::mission::scrambled);
inline Ref<Object_21>& g_109CEEC = global<Ref<Object_21>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 FileProviderBase_Destroy(Word self) { return callVia<s32>(k3_00BB5380, game::exe::fn::other::BSP_FileProviderBase_Destroy, self); }
inline s32 FileProviderBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00BB5590, game::exe::fn::other::BSP_FileProviderBase_Construct, self, {a1}); }
inline s32 MPKG_FindEndOfCentralDirectory(Word self) { return callVia<s32>(k3_00BB87A0, game::exe::fn::other::BSP_MPKG_FindEndOfCentralDirectory, self); }
inline s32 NativeMpkgEntries_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_NativeMpkgEntries_Resize, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MPKG_LoadDirectoryEntries(Word self) { return callVia<s32>(k3_00BB9700, game::exe::fn::other::BSP_MPKG_LoadDirectoryEntries, self); }
inline s32 MpkgArchive_AppendFilteredNames(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BB97B0, game::exe::fn::files::BSP_MpkgArchive_AppendFilteredNames, self, {a1, a2, a3, a4}); }
inline s32 function_BBB020(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BBB020, game::exe::fn::save::fn_BBB020, self, edx_, {a1, a2}); }
inline MsarProvider* MsarProvider_Construct(Word self, Word a1) { return callVia<MsarProvider*>(k3_00BBB5B0, game::exe::fn::other::BSP_MsarProvider_Construct, self, {a1}); }
inline s32 MsarProvider_Destroy(Word self) { return callVia<s32>(k3_00BBB660, game::exe::fn::other::BSP_MsarProvider_Destroy, self); }
inline s32 MsarProvider_ReadToc(Word self, Word edi_) { return callWith<s32>(game::exe::fn::other::BSP_MsarProvider_ReadToc, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline bool MsarProvider_VerifyChecksum(Word self, Word edi_) { return callWith<bool>(game::exe::fn::other::BSP_MsarProvider_VerifyChecksum, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline bool MsarProvider_ValidateArchive(Word self) { return callVia<bool>(k3_00BBBB90, game::exe::fn::files::BSP_MsarProvider_ValidateArchive, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 SaveStorage_AppendArchiveBytes(Word self, Word a1) { return callVia<s32>(k3_00BD49B0, game::exe::fn::mission::appendText, self, {a1}); }
inline s32 ArchiveTextWriter_EmitCompactEncoded(Word a1, Word a2) { return callVia<s32>(k3_00BD6100, game::exe::fn::files::BSP_ArchiveTextWriter_EmitCompactEncoded, 0, {a1, a2}); }
inline u8* MemoryStream_GetData(Word self) { return callVia<u8*>(k3_00BEF610, game::exe::fn::scene::content, self); }
inline Object_8* MemoryStream_CreateFromBacking(Word self) { return callVia<Object_8*>(k3_00BEF6D0, game::exe::fn::files::BSP_MemoryStream_CreateFromBacking, self); }
inline MemoryStream* Stream_ConvertToMemory(Word self) { return callVia<MemoryStream*>(k3_00BEF750, game::exe::fn::scene::toMemory, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::mission::writeToFile, 0, {a1, a2, a3, a4}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline String* MemoryBacking_Construct(Word self, Word a1) { return callVia<String*>(k3_008D43C0, game::exe::fn::other::BSP_MemoryBacking_Construct, self, {a1}); }
}
}
