#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "resource_cache_load_or_clone_provisional_types.h"

namespace game::sound_resource_cache_load_or_clone_provisional {
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
inline Ref<Win32Platform>& g_109CF04 = global<Ref<Win32Platform>>(game::exe::var::application);
namespace exe {
inline s32 SoundResourceCacheRecord_DestroyStorage_Provisional(Word self) { return callVia<s32>(k3_00A842E0, game::exe::fn::files::BSP_SoundResourceCacheRecord_DestroyStorage_Prov, self); }
inline s32 SoundResourceCacheRecord_Append_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A84530, game::exe::fn::files::BSP_SoundResourceCacheRecord_Append_Provisional, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline Object_15* VFS_GetFileDate(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_00BDD340, game::exe::fn::effects::fileDate, self, {a1, a2}); }
inline s32 Win32Platform_PumpLoadMessages(Word self) { return callVia<s32>(k3_00BECCD0, game::exe::fn::effects::pumpMessages, self); }
inline s32 Path_NormalizeResourceName(Word self, Word edi_) { return callWith<s32>(game::exe::fn::effects::normalizePath, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_13* PooledStringList_AllocateSentinel() { return callVia<Object_13*>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline Object_12* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<Object_12*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
}
}
