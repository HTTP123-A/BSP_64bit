#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha48f60_types.h"

namespace game::ha48f60 {

namespace exe {
inline s32 XUserMuteListQuery(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D5E4, game::exe::fn::other::XUserMuteListQuery, 0, {a1, a2, a3, a4}); }
}
}
