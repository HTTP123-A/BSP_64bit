#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha44700_types.h"

namespace game::ha44700 {

namespace exe {
inline s32 function_98E340(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098E340, game::exe::fn::network::fn_98E340, self, {a1, a2}); }
inline s32 LegacySboString_Erase(Word self, Word a1, Word a2) { return callVia<s32>(k3_004087F0, game::exe::fn::other::BSP_LegacySboString_Erase, self, {a1, a2}); }
}
}
