#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "had7b90_types.h"

namespace game::had7b90 {
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
namespace exe {
inline void FoliageRefObject_Destroy_Provisional(Word self) { callVia<u32>(k3_00AD7880, game::exe::fn::ocean::BSP_FoliageRefObject_Destroy_Provisional, self); }
inline void BushGroup_Destruct(Word self) { callVia<u32>(k3_00AE1C80, game::exe::fn::other::BSP_BushGroup_Destruct, self); }
inline void BushGroup_Remove(Word self, Word a1) { callVia<u32>(k3_00AE1E00, game::exe::fn::scene::fn_AE1E00, self, {a1}); }
inline void TreeGroup_Destruct(Word self) { callVia<u32>(k3_00AE4C20, game::exe::fn::other::BSP_TreeGroup_Destruct, self); }
inline void TreeGroup_Remove(Word self, Word a1) { callVia<u32>(k3_00AE4F30, game::exe::fn::scene::fn_AE4F30, self, {a1}); }
inline void TextureAtlas_Unload(Word self, Word a1) { callVia<u32>(k3_00AEFA30, game::exe::fn::scene::unloadAtlas, self, {a1}); }
inline void free(Word a1) { call(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline void memmove_s(Word a1, Word a2, Word a3, Word a4) { callVia<u32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
