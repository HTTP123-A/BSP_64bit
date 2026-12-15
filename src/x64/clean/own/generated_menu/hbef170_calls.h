#pragma once
#include "hbef170_types.h"

namespace game::hbef170 {
constexpr u32 kText_f = 0xCE4334;   // "%f"
namespace exe {
inline s32 TextScanner_PeekToken(Word self) { return call<s32>(0xBEE8E0, self); }
inline s32 TextScanner_SkipWhitespace(Word self) { return call<s32>(0xBEEDB0, self); }
template <class... A> s32 FID_conflict__sscanf(A... a) { return call<s32>(0xBF7533, 0, {Word(a)...}); }
}
}
