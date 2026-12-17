// by hand: fix_scene, 15.12.2026; the judge: proven
#include "landscape_tick_terrain_calls.h"

namespace game::scene_landscape_tick_terrain {
namespace {
// 880000
void Landscape_TickTerrain(Landscape* self, float seconds) {
    const float time = seconds + self->time;
    self->time = time;
    if (self->coastMesh != 0) exe::CoastMesh_SetTime(self->coastMesh, time);
    if (self->coastline != 0) exe::Coastline_SetTime(self->coastline, self->time);
    exe::Landscape_TickTerrainNoOp(self->terrain, g_E188A8->field_19FC);
    if (self->field_3CC != 0) callVirtual(pointer<void>(self->field_3CC), 14, {&self->field_74});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Landscape_TickTerrain), "scene_landscape_tick_terrain", "Landscape_TickTerrain", GAME_MEMBER(Landscape_TickTerrain)},
};
const bool installed = install(rows);
}  // namespace
}
