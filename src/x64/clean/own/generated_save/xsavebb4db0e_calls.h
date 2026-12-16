// xsavebb4db0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsavebb4db0e_types.h"

namespace game::xsavebb4db0e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_PakArchiveRegistry = 0xD64188;   // table of functions
constexpr u32 kTable_PakArchiveRegistry_ = 0xD64190;   // table of functions
constexpr u32 kTable_PakArchiveRegistry__ = 0xD6418C;   // table of functions
namespace exe {
inline s32 PakArchiveRegistry_ScalarDeletingDestructor(Word self, Word a1) { return call<s32>(0xBB5410, self, {a1}); }
inline s32 MPKG_ReadFixedHeaderFields(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB8850, 0xBB8850, 0, {a1, a2, a3}); }
inline String* MPKG_ReadEntryName(Word self, Word a1, Word a2) { return callVia<String*>(k3_00BB9090, 0xBB9090, self, {a1, a2}); }
inline MPKG* MPKG_CopyEntryRecord(Word self, Word a1) { return callVia<MPKG*>(k3_00BB9330, 0xBB9330, self, {a1}); }
inline s32 NativeMpkgEntries_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BB93A0, 0xBB93A0, self, {a1}); }
inline s32 MPKG_AppendEntryRecord(Word self, Word ebx_, Word a1) { return callWith<s32>(0xBB9520, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 MPKG_ParseDirectoryEntry(Word self, Word a1) { return callVia<s32>(k3_00BB95B0, 0xBB95B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
