#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_6fb9b0_types.h"

namespace game::shared_function_6fb9b0 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 UnitDebugInspector_Destruct(Word self) { return callVia<s32>(k3_006FB9F0, game::exe::fn::other::BSP_UnitDebugInspector_Destruct, self); }
}
}
