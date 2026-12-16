#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbef100_types.h"

namespace game::hbef100 {
constexpr u32 kText_d = 0xCE3A34;   // "%d"
namespace exe {
inline s32 TextScanner_PeekToken(Word self) { return callVia<s32>(k3_00BEE8E0, 0xBEE8E0, self); }
inline s32 TextScanner_SkipWhitespace(Word self) { return callVia<s32>(k3_00BEEDB0, 0xBEEDB0, self); }
template <class... A> s32 FID_conflict__sscanf(A... a) { return call<s32>(0xBF7533, 0, {Word(a)...}); }
}
}
