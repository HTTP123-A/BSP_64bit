#pragma once
#include "h535320_types.h"

namespace game::h535320 {
inline Ref<Object_3>& g_F8D394 = global<Ref<Object_3>>(0xF8D394);
namespace exe {
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline s32 Material_ConstructWithEffect(Word self, Word a1) { return call<s32>(0xB18900, self, {a1}); }
}
}
