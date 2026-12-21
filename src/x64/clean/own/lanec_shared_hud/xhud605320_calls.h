#pragma once
#include "../lanec_shared_layouts/xlayout605320_calls.h"

namespace game::xlayout605320::exe {
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline Object_9* Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<Object_9*>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
}
