#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "had4c30_types.h"

namespace game::had4c30 {
constexpr u32 kText_white_tga = 0xCE77A4;   // "white.tga"
inline Ref<TextureLoader>& g_F8D394 = global<Ref<TextureLoader>>(0xF8D394);
inline Ref<FileSystem>& g_109CEEC = global<Ref<FileSystem>>(0x109CEEC);
namespace exe {
inline GlyphPlace* STL_Tree_LboundU16(Word self, Word a1, Word a2) { return call<GlyphPlace*>(0xAD4540, self, {a1, a2}); }
inline s32 STL_Tree_InsertUnique(Word self, Word a1, Word a2) { return call<s32>(0xAD4AA0, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
}
}
