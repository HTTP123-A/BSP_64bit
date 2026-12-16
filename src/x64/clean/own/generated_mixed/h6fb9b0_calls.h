#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6fb9b0_types.h"

namespace game::h6fb9b0 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 UnitDebugInspector_Destruct(Word self) { return callVia<s32>(k3_006FB9F0, 0x6FB9F0, self); }
}
}
