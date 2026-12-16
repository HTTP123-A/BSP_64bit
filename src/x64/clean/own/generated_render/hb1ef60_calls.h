#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb1ef60_types.h"

namespace game::hb1ef60 {

namespace exe {
inline void RenderQueueRows_Resize(Word self, Word a1) { callVia<u32>(k3_00B1E7F0, 0xB1E7F0, self, {a1}); }
inline void Vector4f_Transform(Word self, Word a1, Word a2) { call(0xB62D10, self, {a1, a2}); }
inline s32 Camera_GetViewProjectionMatrix(Word self) { return callVia<s32>(k3_00B70490, 0xB70490, self); }
inline void DiagnosticSink_Print(Word sink, float x, float y, Word format, Word text) { call(0x4B47E0, 0, {sink, x, y, format, text}); }
inline s32 DiagnosticSink_GetOrCreate() { return callVia<s32>(k3_004C14C0, 0x4C14C0, 0); }
}
}
