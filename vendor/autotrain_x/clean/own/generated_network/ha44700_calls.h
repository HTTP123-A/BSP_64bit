#pragma once
#include "ha44700_types.h"

namespace game::ha44700 {

namespace exe {
inline s32 function_98E340(Word self, Word a1, Word a2) { return call<s32>(0x98E340, self, {a1, a2}); }
inline s32 LegacySboString_Erase(Word self, Word a1, Word a2) { return call<s32>(0x4087F0, self, {a1, a2}); }
}
}
