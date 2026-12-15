#pragma once
#include "h5c3870_types.h"

namespace game::h5c3870 {
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
}
}
