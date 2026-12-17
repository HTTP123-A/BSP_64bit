#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h452040_types.h"

namespace game::h452040 {
constexpr u32 kText_E = game::exe::var::rdata::rdata_CE4BC0;   // " 'E"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 PanelPalette_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0044E150, game::exe::fn::other::BSP_PanelPalette_EraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 PanelCharacterMap_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0044F0A0, game::exe::fn::other::BSP_PanelCharacterMap_EraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 PanelSequenceMap_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004517E0, game::exe::fn::other::BSP_PanelSequenceMap_EraseRange, self, {a1, a2, a3, a4, a5}); }
}
}
