#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbe5c00_types.h"

namespace game::hbe5c00 {

namespace exe {
inline s32 FileStore_FindNativeName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE5A50, game::exe::fn::files::BSP_FileStore_FindNativeName, self, {a1, a2}); }
}
}
