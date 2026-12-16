#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h535320_types.h"

namespace game::h535320 {
inline Ref<Object_3>& g_F8D394 = global<Ref<Object_3>>(0xF8D394);
namespace exe {
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline s32 Material_ConstructWithEffect(Word self, Word a1) { return callVia<s32>(k3_00B18900, 0xB18900, self, {a1}); }
}
}
