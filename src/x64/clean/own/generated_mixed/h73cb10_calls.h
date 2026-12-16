#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h73cb10_types.h"

namespace game::h73cb10 {
inline Ref<void>& g_109CEEC = global<Ref<void>>(0x109CEEC);
constexpr u32 kEmptyText = 0xE1AE9C;
namespace exe {
inline s32 VFS_FindMountedSystemName(Word self, Word a1) { return callVia<s32>(k3_00BDB120, 0xBDB120, self, {a1}); }
inline s32 VFS_EnumerateResources(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BDD990, 0xBDD990, self, {a1, a2, a3, a4}); }
inline s32 VFS_MountSystemPath(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BE1890, 0xBE1890, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 atoi(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 strnicmp(Word a1, Word a2, Word a3) { return call<s32>(0xBFAE6B, 0, {a1, a2, a3}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline u32 PooledStringList_AllocateSentinel() { return call<u32>(0x4C3020, 0); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 PooledStringList_PopFront(Word self, Word a1) { return callVia<s32>(k3_00557A90, 0x557A90, self, {a1}); }
}
}
