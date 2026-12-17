#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6395e0_types.h"

namespace game::h6395e0 {

namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline HudMarker* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<HudMarker*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline bool HudMarker_ProjectAndClip(Word self, Word edx_) { return callRegistersVia<bool>(k3_00638E50, game::exe::fn::hud::project, self, edx_); }
}
}
