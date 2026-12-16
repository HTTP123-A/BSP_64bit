#pragma once
#include "h6d1b60_types.h"

namespace game::h6d1b60 {

namespace exe {
inline Object_3* operator_new(Word a1) { return call<Object_3*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
