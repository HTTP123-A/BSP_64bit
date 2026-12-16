#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8d8a70_types.h"

namespace game::h8d8a70 {
inline s32& g_E0C940 = global<s32>(0xE0C940);
namespace exe {
inline s32 strchr(Word a1, Word a2) { return call<s32>(0xBF86F0, 0, {a1, a2}); }
inline s32 strncat(Word a1, Word a2, Word a3) { return call<s32>(0xBFB7B0, 0, {a1, a2, a3}); }
inline char SceneTokenizer_PeekByte(Word self) { return callVia<char>(k3_008D8900, 0x8D8900, self); }
inline s32 SceneTokenizer_AdvanceByte(Word self) { return callVia<s32>(k3_008D8A50, 0x8D8A50, self); }
}
}
