// xscenebb68f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebb68f0e_types.h"

namespace game::xscenebb68f0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_MpakProvider = game::exe::var::rdata::rdata_D641F8;   // table of functions
constexpr u32 kText_PAK = game::exe::var::text::PAK;   // "-PAK"
constexpr u32 kText_PAK_begin_s = game::exe::var::text::PAK_begin_s;   // "+PAK begin %s"
constexpr u32 kText_mpak = game::exe::var::text::mpak;   // ".mpak"
inline Ref<MpakProvider>& g_10904DC = global<Ref<MpakProvider>>(game::exe::var::data::data_10904DC);
inline Ref<Object_15>& g_10904E0 = global<Ref<Object_15>>(game::exe::var::data::data_10904E0);
inline Ref<Object_16>& g_109CEEC = global<Ref<Object_16>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 STL_Vector_Size(Word self) { return callVia<s32>(k3_00BB40E0, game::exe::fn::other::STL_Vector_Size_00bb40e0, self); }
inline s32 STL_Vector_Size_BB41E0(Word self) { return callVia<s32>(k3_00BB41E0, game::exe::fn::other::STL_Vector_Size_00bb41e0, self); }
inline String* function_BB4400(Word self) { return callVia<String*>(k3_00BB4400, game::exe::fn::other::fn_BB4400, self); }
inline MpakDirectoryRecord* function_BB4460(Word self) { return callVia<MpakDirectoryRecord*>(k3_00BB4460, game::exe::fn::other::fn_BB4460, self); }
inline String* MpakDirectoryVector_FindMember(Word self, Word edx_, Word eax_, Word a1) { return callWith<String*>(game::exe::fn::files::BSP_MpakDirectoryVector_FindMember, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 FileProviderBase_Destroy(Word self) { return callVia<s32>(k3_00BB5380, game::exe::fn::other::BSP_FileProviderBase_Destroy, self); }
inline s32 FileProviderBase_Construct(Word self, Word a1) { return callVia<s32>(k3_00BB5590, game::exe::fn::other::BSP_FileProviderBase_Construct, self, {a1}); }
inline s32 function_BB5D20() { return callVia<s32>(k3_00BB5D20, game::exe::fn::scene::fn_BB5D20, 0); }
inline s32 function_BB5D90() { return callVia<s32>(k3_00BB5D90, game::exe::fn::scene::fn_BB5D90, 0); }
inline s32 STL_MpakFileRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BB6220, game::exe::fn::files::STL_MpakFileRange_Destroy_00bb6220, self, edx_, {a1, a2}); }
inline s32 function_BB6280(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB6280, game::exe::fn::scene::fn_BB6280, 0, {a1, a2, a3}); }
inline s32 function_BB6310(Word self, Word a1) { return callVia<s32>(k3_00BB6310, game::exe::fn::scene::fn_BB6310, self, {a1}); }
inline s32 MpakDirectoryRecord_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::files::BSP_MpakDirectoryRecord_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MpakFileRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BB65A0, game::exe::fn::files::BSP_MpakFileRecord_CopyConstruct, self, {a1}); }
inline s32 MpakDirectoryRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BB6630, game::exe::fn::files::BSP_MpakDirectoryRecord_CopyConstruct, self, {a1}); }
inline s32 function_BB6A20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB6A20, game::exe::fn::other::fn_BB6A20, 0, {a1, a2, a3}); }
inline s32 function_BB6A50(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB6A50, game::exe::fn::scene::fn_BB6A50, 0, {a1, a2, a3}); }
inline String* function_BB6BD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<String*>(k3_00BB6BD0, game::exe::fn::other::fn_BB6BD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_BB6CD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00BB6CD0, game::exe::fn::other::fn_BB6CD0, self, edx_, {a1, a2, a3, a4}); }
inline MpakDirectoryRecord* function_BB6DD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<MpakDirectoryRecord*>(k3_00BB6DD0, game::exe::fn::other::fn_BB6DD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_BB6ED0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB6ED0, game::exe::fn::other::fn_BB6ED0, 0, {a1, a2, a3}); }
inline s32 function_BB6F00(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00BB6F00, game::exe::fn::other::fn_BB6F00, self, edx_, {a1, a2, a3, a4}); }
inline String* function_BB7020(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00BB7020, game::exe::fn::scene::fn_BB7020, self, {a1, a2, a3}); }
inline MpakDirectoryRecord* function_BB7120(Word self, Word a1, Word a2, Word a3) { return callVia<MpakDirectoryRecord*>(k3_00BB7120, game::exe::fn::scene::fn_BB7120, self, {a1, a2, a3}); }
inline s32 function_BB7160(Word a1, Word a2) { return callVia<s32>(k3_00BB7160, game::exe::fn::scene::fn_BB7160, 0, {a1, a2}); }
inline String* function_BB7190(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00BB7190, game::exe::fn::other::fn_BB7190, self, {a1, a2, a3}); }
inline s32 STL_MpakDirectoryVector_Destroy(Word self) { return callVia<s32>(k3_00BB71F0, game::exe::fn::files::STL_MpakDirectoryVector_Destroy_00bb71f0, self); }
inline MpakDirectoryRecord* function_BB7550(Word self, Word a1, Word a2, Word a3) { return callVia<MpakDirectoryRecord*>(k3_00BB7550, game::exe::fn::other::fn_BB7550, self, {a1, a2, a3}); }
inline s32 MpakProvider_LoadDirectory(Word self) { return callVia<s32>(k3_00BB7C50, game::exe::fn::files::BSP_MpakProvider_LoadDirectory, self); }
inline MpakProvider* MpakProvider_Construct(Word self, Word a1) { return callVia<MpakProvider*>(k3_00BB8240, game::exe::fn::files::BSP_MpakProvider_Construct, self, {a1}); }
inline s32 MpakProvider_ReplaceCached(Word self) { return callVia<s32>(k3_00BB82F0, game::exe::fn::files::BSP_MpakProvider_ReplaceCached, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Resize(Word self, Word a1, Word a2) { return callVia<String*>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline Object_14* PakArchiveRegistry_GetSingleton(Word self) { return callVia<Object_14*>(k3_00736C30, game::exe::fn::files::BSP_PakArchiveRegistry_GetSingleton, self); }
}
}
