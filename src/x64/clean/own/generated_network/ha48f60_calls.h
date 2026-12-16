#pragma once
#include "ha48f60_types.h"

namespace game::ha48f60 {

namespace exe {
inline s32 XUserMuteListQuery(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::XUserMuteListQuery, 0, {a1, a2, a3, a4}); }
}
}
