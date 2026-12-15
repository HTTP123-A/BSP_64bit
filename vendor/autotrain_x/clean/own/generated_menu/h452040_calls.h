#pragma once
#include "h452040_types.h"

namespace game::h452040 {
constexpr u32 kText_E = 0xCE4BC0;   // " 'E"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 PanelPalette_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x44E150, self, {a1, a2, a3, a4, a5}); }
inline s32 PanelCharacterMap_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x44F0A0, self, {a1, a2, a3, a4, a5}); }
inline s32 PanelSequenceMap_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4517E0, self, {a1, a2, a3, a4, a5}); }
}
}
