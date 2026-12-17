#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "shake_channel_shift_and_redraw_keys_types.h"

namespace game::render_shake_channel_shift_and_redraw_keys {

namespace exe {
inline float Random_UniformFloatRange(Word self, float low, float high) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {low, high}); }
}
}
