// xsavebb98f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsavebb98f0e_types.h"

namespace game::xsavebb98f0e {
constexpr u32 kTable_MsarProvider = 0xD643C4;   // table of functions
constexpr u32 kText_msar = 0xD643F0;   // ".msar"
inline Ref<SaveStorage>& g_109CECC = global<Ref<SaveStorage>>(0x109CECC);
inline s32& g_109CEE0 = global<s32>(0x109CEE0);
inline u8& g_109CEE4 = global<u8>(0x109CEE4);
inline Ref<Object_21>& g_109CEEC = global<Ref<Object_21>>(0x109CEEC);
namespace exe {
inline s32 FileProviderBase_Destroy(Word self) { return callVia<s32>(k3_00BB5380, 0xBB5380, self); }
inline s32 FileProviderBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00BB5590, 0xBB5590, self, {a1}); }
inline s32 MPKG_FindEndOfCentralDirectory(Word self) { return callVia<s32>(k3_00BB87A0, 0xBB87A0, self); }
inline s32 NativeMpkgEntries_Resize(Word self, Word ebx_, Word a1) { return callWith<s32>(0xBB94A0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MPKG_LoadDirectoryEntries(Word self) { return callVia<s32>(k3_00BB9700, 0xBB9700, self); }
inline s32 MpkgArchive_AppendFilteredNames(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBB97B0, self, {a1, a2, a3, a4}); }
inline s32 function_BBB020(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BBB020, 0xBBB020, self, edx_, {a1, a2}); }
inline MsarProvider* MsarProvider_Construct(Word self, Word a1) { return callVia<MsarProvider*>(k3_00BBB5B0, 0xBBB5B0, self, {a1}); }
inline s32 MsarProvider_Destroy(Word self) { return callVia<s32>(k3_00BBB660, 0xBBB660, self); }
inline s32 MsarProvider_ReadToc(Word self, Word edi_) { return callWith<s32>(0xBBB890, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline bool MsarProvider_VerifyChecksum(Word self, Word edi_) { return callWith<bool>(0xBBBAB0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline bool MsarProvider_ValidateArchive(Word self) { return call<bool>(0xBBBB90, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 SaveStorage_AppendArchiveBytes(Word self, Word a1) { return callVia<s32>(k3_00BD49B0, 0xBD49B0, self, {a1}); }
inline s32 ArchiveTextWriter_EmitCompactEncoded(Word a1, Word a2) { return call<s32>(0xBD6100, 0, {a1, a2}); }
inline u8* MemoryStream_GetData(Word self) { return callVia<u8*>(k3_00BEF610, 0xBEF610, self); }
inline Object_8* MemoryStream_CreateFromBacking(Word self) { return callVia<Object_8*>(k3_00BEF6D0, 0xBEF6D0, self); }
inline MemoryStream* Stream_ConvertToMemory(Word self) { return callVia<MemoryStream*>(k3_00BEF750, 0xBEF750, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBFB08B, 0, {a1, a2, a3, a4}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline String* MemoryBacking_Construct(Word self, Word a1) { return callVia<String*>(k3_008D43C0, 0x8D43C0, self, {a1}); }
}
}
