#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "front_end_screens_set_level_3set_types.h"

namespace game::menu_front_end_screens_set_level_3set {
inline u8& g_E18CDC = global<u8>(game::exe::var::screens::tableEnd);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 FrontEndScreens_RecomputeRequests() { return callVia<s32>(k3_004F7620, game::exe::fn::frontEndScreens::recomputeRequests, 0); }
inline s32 function_4F81D0(Word self, Word a1) { return callVia<s32>(k3_004F81D0, game::exe::fn::screenList::assign, self, {a1}); }
inline s32 function_4F8480(Word self, Word a1) { return callVia<s32>(k3_004F8480, game::exe::fn::other::fn_4F8480, self, {a1}); }
}
}
