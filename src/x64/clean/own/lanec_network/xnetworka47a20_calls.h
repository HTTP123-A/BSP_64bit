#pragma once
#include "../lanec_shared_layouts/xlayouta47a20_calls.h"

namespace game::xlayouta47a20::exe {
inline bool function_A48F00() { return callVia<bool>(k3_00A48F00, game::exe::fn::network::fn_A48F00, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
