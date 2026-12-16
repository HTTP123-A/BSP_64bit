#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "haeafa0_types.h"

namespace game::haeafa0 {

namespace exe {
inline Object_4* function_ADEA70(Word self) { return callVia<Object_4*>(k3_00ADEA70, game::exe::fn::scene::fn_ADEA70, self); }
}
}
