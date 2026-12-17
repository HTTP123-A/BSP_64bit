#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "haa06d0_types.h"

namespace game::haa06d0 {
constexpr u32 kText_lan = game::exe::var::text::lan;   // ".lan"
constexpr u32 kText_lockit = game::exe::var::text::lockit;   // "lockit/"
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 Localization_ParseTableFile(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::other::BSP_Localization_ParseTableFile, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return callVia<bool>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
}
}
