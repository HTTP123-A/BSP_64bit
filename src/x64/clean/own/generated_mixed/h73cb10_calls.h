#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h73cb10_types.h"

namespace game::h73cb10 {
inline Ref<void>& g_109CEEC = global<Ref<void>>(game::exe::var::mission::fileSystem);
constexpr u32 kEmptyText = game::exe::var::data::data_E1AE9C;
namespace exe {
inline s32 VFS_FindMountedSystemName(Word self, Word a1) { return callVia<s32>(k3_00BDB120, game::exe::fn::files::BSP_VFS_FindMountedSystemName, self, {a1}); }
inline s32 VFS_EnumerateResources(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BDD990, game::exe::fn::files::BSP_VFS_EnumerateResources, self, {a1, a2, a3, a4}); }
inline s32 VFS_MountSystemPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE1890, game::exe::fn::files::BSP_VFS_MountSystemPath, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 atoi(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 strnicmp(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BFAE6B, game::exe::fn::other::fn_BFAE6B, 0, {a1, a2, a3}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline u32 PooledStringList_AllocateSentinel() { return callVia<u32>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 PooledStringList_PopFront(Word self, Word a1) { return callVia<s32>(k3_00557A90, game::exe::fn::other::BSP_PooledStringList_PopFront, self, {a1}); }
}
}
