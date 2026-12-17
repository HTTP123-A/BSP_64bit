#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb24510_types.h"

namespace game::hb24510 {
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
namespace exe {
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, game::exe::fn::renderer::enterOptionalGuard, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return callVia<s32>(k3_00B33B00, game::exe::fn::renderer::leaveOptionalGuard, self, {a1}); }
}
}
