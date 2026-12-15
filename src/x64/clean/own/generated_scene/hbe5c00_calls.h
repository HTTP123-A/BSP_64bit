#pragma once
#include "hbe5c00_types.h"

namespace game::hbe5c00 {

namespace exe {
inline s32 FileStore_FindNativeName(Word self, Word a1, Word a2) { return call<s32>(0xBE5A50, self, {a1, a2}); }
}
}
