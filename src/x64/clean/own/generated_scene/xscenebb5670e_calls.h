// xscenebb5670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebb5670e_types.h"

namespace game::xscenebb5670e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_PAK_open_s_deviceid_d = game::exe::var::text::PAK_open_s_deviceid_d;   // ">PAK open %s deviceid:%d"
constexpr u32 kText__0000 = game::exe::var::rdata::rdata_D641E8;   // "_0000"
constexpr u32 kText_mpak = game::exe::var::text::mpak;   // ".mpak"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_5>& g_10904E8 = global<Ref<Object_5>>(game::exe::var::data::data_10904E8);
inline Ref<VfsProviderManager>& g_109CEEC = global<Ref<VfsProviderManager>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 function_A3F750(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A3F750, game::exe::fn::shared::fn_A3F750, self, {a1, a2, a3}); }
inline s32 function_A3FD20(Word self) { return callVia<s32>(k3_00A3FD20, game::exe::fn::shared::fn_A3FD20, self); }
inline bool function_A40B40(Word self, Word a1) { return callVia<bool>(k3_00A40B40, game::exe::fn::shared::fn_A40B40, self, {a1}); }
inline String* STL_MpakFileVector_At(Word self, Word a1) { return callVia<String*>(k3_00BB4140, game::exe::fn::files::STL_MpakFileVector_At_00bb4140, self, {a1}); }
inline s32 PakArchiveRegistrySlots_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BB46F0, game::exe::fn::files::BSP_PakArchiveRegistrySlots_Reserve, self, {a1}); }
inline s32 MpakProvider_FindFileIndex(Word self, Word a1) { return callVia<s32>(k3_00BB4A60, game::exe::fn::files::BSP_MpakProvider_FindFileIndex, self, {a1}); }
inline s32 function_BB4D60(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB4D60, game::exe::fn::shared::fn_BB4D60, self, {a1, a2, a3}); }
inline s32 MpakProvider_MaterializeEntry(Word self, Word a1) { return callVia<s32>(k3_00BB5080, game::exe::fn::render::BSP_MpakProvider_MaterializeEntry, self, {a1}); }
inline PakRegistry* PakRegistry_ConstructBlockPackageName(Word self, Word edx_, Word ebx_) { return callWith<PakRegistry*>(game::exe::fn::files::BSP_PakRegistry_ConstructBlockPackageName, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_DwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00BB6180, game::exe::fn::other::STL_DwordVector_CopyConstruct_00bb6180, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VfsProviderManager_SetBlockActiveByte(Word self, Word a1) { return callVia<s32>(k3_00BD9210, game::exe::fn::files::BSP_VfsProviderManager_SetBlockActiveByte, self, {a1}); }
inline s32 VfsProviderManager_RecomputeBlockActiveByte(Word self) { return callVia<s32>(k3_00BD9220, game::exe::fn::files::BSP_VfsProviderManager_RecomputeBlockActiveByte, self); }
inline s32 VfsProviderManager_IncrementBlockCount(Word self) { return callVia<s32>(k3_00BD9FA0, game::exe::fn::files::BSP_VfsProviderManager_IncrementBlockCount, self); }
inline s32 VFS_SelectDeviceInMounts(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BDD850, game::exe::fn::files::BSP_VFS_SelectDeviceInMounts, self, {a1, a2}); }
inline u8 VFS_ResolveExistingName(Word self, Word a1) { return callVia<u8>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline s32 VFS_MountSystemPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE1890, game::exe::fn::files::BSP_VFS_MountSystemPath, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeStringVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00426520, game::exe::fn::stringArray::reserve, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 NativeStringVector_CopyContents(Word self, Word a1) { return callVia<s32>(k3_00543E50, game::exe::fn::other::BSP_NativeStringVector_CopyContents, self, {a1}); }
}
}
