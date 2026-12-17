// by hand: fix_scene, 15.12.2026; the judge: proven
#include "command_queue_draw_world_labels_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_command_queue_draw_world_labels {
namespace {
// B1EF60
// texts that stand at a place of the world, for a screen of 1024 x 768; every text lives one picture
void RenderCommandQueue_DrawWorldLabels(RenderCommandQueue* self, Camera* camera) {
    for (s32 i = 0; camera && i < self->labels.count; ++i) {
        const WorldLabel& label = self->labels.items[i];
        Vec4 place{label.place.x, label.place.y, label.place.z, 1.0f};
        Vec4 seen{};
        exe::Vector4f_Transform(&place, &seen, exe::Camera_GetViewProjectionMatrix(camera));
        const bool visible = seen.x >= -seen.w && seen.w >= seen.x && seen.y >= -seen.w && seen.w >= seen.y && seen.z >= 0.0f && seen.w >= seen.z;
        if (!visible) continue;
        const float x = float(seen.x / seen.w) * 0.5f + 0.5f;
        const float y = 0.5f - float(seen.y / seen.w) * 0.5f;
        const u32 text = label.text.characters ? label.text.characters.address : game::exe::var::data::data_F8D448;
        exe::DiagnosticSink_Print(exe::DiagnosticSink_GetOrCreate(), float(u32(x * 1024.0f)), float(u32(y * 768.0f)), s32(game::exe::var::rdata::rdata_CE3A30) /* "%s" */, text);
    }
    exe::RenderQueueRows_Resize(&self->labels, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RenderCommandQueue_DrawWorldLabels), "render_command_queue_draw_world_labels", "RenderCommandQueue_DrawWorldLabels", GAME_MEMBER(RenderCommandQueue_DrawWorldLabels)},
};
extern "C" const x32::Fn k3a_00B1EF60 = GAME_MEMBER(RenderCommandQueue_DrawWorldLabels); extern "C" void k3_00B1EF60(x32::Cpu& c) { k3a_00B1EF60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
