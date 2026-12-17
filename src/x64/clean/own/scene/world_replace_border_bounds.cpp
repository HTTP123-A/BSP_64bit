// by hand: fix_scene, 15.12.2026; the judge: proven
#include "world_replace_border_bounds_calls.h"

namespace game::scene_world_replace_border_bounds {
namespace {
// 4CA760
// the border gets other corners; its zones become wider or narrower with it
void World_ReplaceBorderBounds(World* self, const Vec3* first, const Vec3* second) {
    const float widthFactor = (second->x - first->x) / (self->borderSecond.x - self->borderFirst.x);
    const float depthFactor = (first->z - second->z) / (self->borderFirst.z - self->borderSecond.z);
    for (s32 side = 0; side < 4; ++side) {
        const float factor = side == 0 || side == 2 ? widthFactor : depthFactor;
        ListNode* end = self->borderZones[side].end.get();
        for (ListNode* node = end->next.get(); node != end; node = node->next.get()) node->zone->width *= factor;
    }
    self->borderFirst = *first;
    self->borderSecond = *second;
    exe::World_LayoutBorderZoneRecords(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::world::replaceBorderBounds), "scene_world_replace_border_bounds", "World_ReplaceBorderBounds", GAME_MEMBER(World_ReplaceBorderBounds)},
};
const bool installed = install(rows);
}  // namespace
}
