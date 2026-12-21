#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "wide_string_substring_types.h"

namespace game::shared_strings_wide_string_substring {

namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 wcsncpy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BFAEEF, game::exe::fn::other::wcsncpy, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
inline s32 WideString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004C8DD0, game::exe::fn::menu::copyWide, self, {a1}); }
}
}
