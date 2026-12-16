#pragma once
#include "h6395e0_types.h"

namespace game::h6395e0 {

namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(game::exe::fn::node::refreshWorld, self); }
inline HudMarker* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<HudMarker*>(game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline bool HudMarker_ProjectAndClip(Word self, Word edx_) { return callRegisters<bool>(game::exe::fn::hud::project, self, edx_); }
}
}
