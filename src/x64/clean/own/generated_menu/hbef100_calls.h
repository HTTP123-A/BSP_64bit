#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbef100_types.h"

namespace game::hbef100 {
constexpr u32 kText_d = game::exe::var::rdata::rdata_CE3A34;   // "%d"
namespace exe {
inline s32 TextScanner_PeekToken(Word self) { return callVia<s32>(k3_00BEE8E0, game::exe::fn::mission::peekWord, self); }
inline s32 TextScanner_SkipWhitespace(Word self) { return callVia<s32>(k3_00BEEDB0, game::exe::fn::hud::BSP_TextScanner_SkipWhitespace, self); }
template <class... A> s32 FID_conflict__sscanf(A... a) { return callVia<s32>(k3_00BF7533, game::exe::fn::other::FID_conflict_sscanf, 0, {Word(a)...}); }
}
}
