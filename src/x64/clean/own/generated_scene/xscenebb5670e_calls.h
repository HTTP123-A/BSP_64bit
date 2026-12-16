// xscenebb5670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebb5670e_types.h"

namespace game::xscenebb5670e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_PAK_open_s_deviceid_d = 0xD641CC;   // ">PAK open %s deviceid:%d"
constexpr u32 kText__0000 = 0xD641E8;   // "_0000"
constexpr u32 kText_mpak = 0xCEBA84;   // ".mpak"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_5>& g_10904E8 = global<Ref<Object_5>>(0x10904E8);
inline Ref<VfsProviderManager>& g_109CEEC = global<Ref<VfsProviderManager>>(0x109CEEC);
namespace exe {
inline s32 function_A3F750(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA3F750, self, {a1, a2, a3}); }
inline s32 function_A3FD20(Word self) { return call<s32>(0xA3FD20, self); }
inline bool function_A40B40(Word self, Word a1) { return call<bool>(0xA40B40, self, {a1}); }
inline String* STL_MpakFileVector_At(Word self, Word a1) { return call<String*>(0xBB4140, self, {a1}); }
inline s32 PakArchiveRegistrySlots_Reserve(Word self, Word a1) { return call<s32>(0xBB46F0, self, {a1}); }
inline s32 MpakProvider_FindFileIndex(Word self, Word a1) { return callVia<s32>(k3_00BB4A60, 0xBB4A60, self, {a1}); }
inline s32 function_BB4D60(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBB4D60, self, {a1, a2, a3}); }
inline s32 MpakProvider_MaterializeEntry(Word self, Word a1) { return call<s32>(0xBB5080, self, {a1}); }
inline PakRegistry* PakRegistry_ConstructBlockPackageName(Word self, Word edx_, Word ebx_) { return callWith<PakRegistry*>(0xBB5670, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_DwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0xBB6180, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VfsProviderManager_SetBlockActiveByte(Word self, Word a1) { return callVia<s32>(k3_00BD9210, 0xBD9210, self, {a1}); }
inline s32 VfsProviderManager_RecomputeBlockActiveByte(Word self) { return callVia<s32>(k3_00BD9220, 0xBD9220, self); }
inline s32 VfsProviderManager_IncrementBlockCount(Word self) { return call<s32>(0xBD9FA0, self); }
inline s32 VFS_SelectDeviceInMounts(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BDD850, 0xBDD850, self, {a1, a2}); }
inline u8 VFS_ResolveExistingName(Word self, Word a1) { return call<u8>(0xBDF4C0, self, {a1}); }
inline s32 VFS_MountSystemPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE1890, 0xBE1890, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 NativeStringVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00426520, 0x426520, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 NativeStringVector_CopyContents(Word self, Word a1) { return callVia<s32>(k3_00543E50, 0x543E50, self, {a1}); }
}
}
