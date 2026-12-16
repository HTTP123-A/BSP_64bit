#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "had7b90_types.h"

namespace game::had7b90 {
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
namespace exe {
inline void FoliageRefObject_Destroy_Provisional(Word self) { callVia<u32>(k3_00AD7880, 0xAD7880, self); }
inline void BushGroup_Destruct(Word self) { call(0xAE1C80, self); }
inline void BushGroup_Remove(Word self, Word a1) { callVia<u32>(k3_00AE1E00, 0xAE1E00, self, {a1}); }
inline void TreeGroup_Destruct(Word self) { callVia<u32>(k3_00AE4C20, 0xAE4C20, self); }
inline void TreeGroup_Remove(Word self, Word a1) { callVia<u32>(k3_00AE4F30, 0xAE4F30, self, {a1}); }
inline void TextureAtlas_Unload(Word self, Word a1) { call(0xAEFA30, self, {a1}); }
inline void free(Word a1) { call(0xBF65AC, 0, {a1}); }
inline void memmove_s(Word a1, Word a2, Word a3, Word a4) { call(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
}
}
