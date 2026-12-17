#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "command_queue_draw_world_labels_types.h"

namespace game::render_command_queue_draw_world_labels {

namespace exe {
inline void RenderQueueRows_Resize(Word self, Word a1) { callVia<u32>(k3_00B1E7F0, game::exe::fn::render::BSP_RenderQueueRows_Resize, self, {a1}); }
inline void Vector4f_Transform(Word self, Word a1, Word a2) { callVia<u32>(k3_00B62D10, game::exe::fn::other::BSP_Vector4f_Transform, self, {a1, a2}); }
inline s32 Camera_GetViewProjectionMatrix(Word self) { return callVia<s32>(k3_00B70490, game::exe::fn::planes::viewOfCamera, self); }
inline void DiagnosticSink_Print(Word sink, float x, float y, Word format, Word text) { callVia<u32>(k3_004B47E0, game::exe::fn::render::fn_4B47E0, 0, {sink, x, y, format, text}); }
inline s32 DiagnosticSink_GetOrCreate() { return callVia<s32>(k3_004C14C0, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, 0); }
}
}
