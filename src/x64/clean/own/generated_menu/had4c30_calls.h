#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "had4c30_types.h"

namespace game::had4c30 {
constexpr u32 kText_white_tga = game::exe::var::text::white_tga;   // "white.tga"
inline Ref<TextureLoader>& g_F8D394 = global<Ref<TextureLoader>>(game::exe::var::mission::renderer);
inline Ref<FileSystem>& g_109CEEC = global<Ref<FileSystem>>(game::exe::var::mission::fileSystem);
namespace exe {
inline GlyphPlace* STL_Tree_LboundU16(Word self, Word a1, Word a2) { return callVia<GlyphPlace*>(k3_00AD4540, game::exe::fn::other::STL_Tree_LboundU16_00ad4540, self, {a1, a2}); }
inline s32 STL_Tree_InsertUnique(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AD4AA0, game::exe::fn::other::STL_Tree_InsertUnique_00ad4aa0, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
}
}
