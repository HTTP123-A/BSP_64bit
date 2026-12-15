#pragma once
#include "h6395e0_types.h"

namespace game::h6395e0 {

namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline HudMarker* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<HudMarker*>(0x4142E0, self, {a1, a2}); }
inline bool HudMarker_ProjectAndClip(Word self, Word edx_) { return callRegisters<bool>(0x638E50, self, edx_); }
}
}
