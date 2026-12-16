// xscenebb68f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebb68f0e_types.h"

namespace game::xscenebb68f0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_MpakProvider = 0xD641F8;   // table of functions
constexpr u32 kText_PAK = 0xD641F0;   // "-PAK"
constexpr u32 kText_PAK_begin_s = 0xD64244;   // "+PAK begin %s"
constexpr u32 kText_mpak = 0xCEBA84;   // ".mpak"
inline Ref<MpakProvider>& g_10904DC = global<Ref<MpakProvider>>(0x10904DC);
inline Ref<Object_15>& g_10904E0 = global<Ref<Object_15>>(0x10904E0);
inline Ref<Object_16>& g_109CEEC = global<Ref<Object_16>>(0x109CEEC);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 STL_Vector_Size(Word self) { return call<s32>(0xBB40E0, self); }
inline s32 STL_Vector_Size_BB41E0(Word self) { return call<s32>(0xBB41E0, self); }
inline String* function_BB4400(Word self) { return call<String*>(0xBB4400, self); }
inline MpakDirectoryRecord* function_BB4460(Word self) { return call<MpakDirectoryRecord*>(0xBB4460, self); }
inline String* MpakDirectoryVector_FindMember(Word self, Word edx_, Word eax_, Word a1) { return callWith<String*>(0xBB4F40, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 FileProviderBase_Destroy(Word self) { return callVia<s32>(k3_00BB5380, 0xBB5380, self); }
inline s32 FileProviderBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00BB5590, 0xBB5590, self, {a1}); }
inline s32 function_BB5D20() { return callVia<s32>(k3_00BB5D20, 0xBB5D20, 0); }
inline s32 function_BB5D90() { return callVia<s32>(k3_00BB5D90, 0xBB5D90, 0); }
inline s32 STL_MpakFileRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xBB6220, self, edx_, {a1, a2}); }
inline s32 function_BB6280(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB6280, 0xBB6280, 0, {a1, a2, a3}); }
inline s32 function_BB6310(Word self, Word a1) { return callVia<s32>(k3_00BB6310, 0xBB6310, self, {a1}); }
inline s32 MpakDirectoryRecord_Destroy(Word self, Word ebx_) { return callWith<s32>(0xBB6500, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MpakFileRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BB65A0, 0xBB65A0, self, {a1}); }
inline s32 MpakDirectoryRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BB6630, 0xBB6630, self, {a1}); }
inline s32 function_BB6A20(Word a1, Word a2, Word a3) { return call<s32>(0xBB6A20, 0, {a1, a2, a3}); }
inline s32 function_BB6A50(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB6A50, 0xBB6A50, 0, {a1, a2, a3}); }
inline String* function_BB6BD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<String*>(0xBB6BD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_BB6CD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xBB6CD0, self, edx_, {a1, a2, a3, a4}); }
inline MpakDirectoryRecord* function_BB6DD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<MpakDirectoryRecord*>(0xBB6DD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_BB6ED0(Word a1, Word a2, Word a3) { return call<s32>(0xBB6ED0, 0, {a1, a2, a3}); }
inline s32 function_BB6F00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xBB6F00, self, edx_, {a1, a2, a3, a4}); }
inline String* function_BB7020(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00BB7020, 0xBB7020, self, {a1, a2, a3}); }
inline MpakDirectoryRecord* function_BB7120(Word self, Word a1, Word a2, Word a3) { return callVia<MpakDirectoryRecord*>(k3_00BB7120, 0xBB7120, self, {a1, a2, a3}); }
inline s32 function_BB7160(Word a1, Word a2) { return call<s32>(0xBB7160, 0, {a1, a2}); }
inline String* function_BB7190(Word self, Word a1, Word a2, Word a3) { return call<String*>(0xBB7190, self, {a1, a2, a3}); }
inline s32 STL_MpakDirectoryVector_Destroy(Word self) { return call<s32>(0xBB71F0, self); }
inline MpakDirectoryRecord* function_BB7550(Word self, Word a1, Word a2, Word a3) { return call<MpakDirectoryRecord*>(0xBB7550, self, {a1, a2, a3}); }
inline s32 MpakProvider_LoadDirectory(Word self) { return call<s32>(0xBB7C50, self); }
inline MpakProvider* MpakProvider_Construct(Word self, Word a1) { return callVia<MpakProvider*>(k3_00BB8240, 0xBB8240, self, {a1}); }
inline s32 MpakProvider_ReplaceCached(Word self) { return callVia<s32>(k3_00BB82F0, 0xBB82F0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return call<String*>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline Object_14* PakArchiveRegistry_GetSingleton(Word self) { return callVia<Object_14*>(k3_00736C30, 0x736C30, self); }
}
}
