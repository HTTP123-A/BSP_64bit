#pragma once
#include "native_vector_10_push_back_types.h"

namespace game::planes_native_vector_10_push_back {

namespace exe {
inline Object_3* operator_new(Word a1) { return call<Object_3*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
