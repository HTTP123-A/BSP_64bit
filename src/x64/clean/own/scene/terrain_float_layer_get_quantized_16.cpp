// by hand: fix_network, 15.12.2026; the judge: proven
#include "terrain_float_layer_get_quantized_16_calls.h"

namespace game::scene_terrain_float_layer_get_quantized_16 {
namespace {
// AED730
void TerrainFloatLayer_GetQuantized16(TerrainFloatBlock* self, u16* to, s32 arg2, s32 arg3) {
    hold(self->field_8.get());
    auto* child_8 = self->field_8.get();
    const float x_14 = child_8->field_14;
    const float x_10 = child_8->field_10;
    float x = self->field_34.get()[self->field_2C * arg3 + arg2];
    if (x_10 > x) {
        x = x_10;
    }
    else if (x > x_14) x = x_14;
    const float x_102 = child_8->field_10;
    *to = u16(s32((x_102 + x) / (x_14 - x_102) * 65535.0f));
    letGo(child_8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::TerrainFloatLayer_GetQuantized16), "scene_terrain_float_layer_get_quantized_16", "TerrainFloatLayer_GetQuantized16", GAME_MEMBER(TerrainFloatLayer_GetQuantized16)},
};
const bool installed = install(rows);
}  // namespace
}
