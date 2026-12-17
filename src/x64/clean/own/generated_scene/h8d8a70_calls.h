#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8d8a70_types.h"

namespace game::h8d8a70 {
inline s32& g_E0C940 = global<s32>(game::exe::var::data::data_E0C940);
namespace exe {
inline s32 strchr(Word a1, Word a2) { return callVia<s32>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
inline s32 strncat(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BFB7B0, game::exe::fn::other::fn_BFB7B0, 0, {a1, a2, a3}); }
inline char SceneTokenizer_PeekByte(Word self) { return callVia<char>(k3_008D8900, game::exe::fn::other::BSP_SceneTokenizer_PeekByte, self); }
inline s32 SceneTokenizer_AdvanceByte(Word self) { return callVia<s32>(k3_008D8A50, game::exe::fn::other::BSP_SceneTokenizer_AdvanceByte, self); }
}
}
