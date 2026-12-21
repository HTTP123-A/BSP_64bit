// by hand: fix_scene, 15.12.2026; the judge: proven
#include "own/scene/map_edge.h"
#include "world_replace_border_bounds_calls.h"

namespace game::scene_world_replace_border_bounds {
namespace {
// 4CA760
// the border gets other corners; its zones become wider or narrower with it
void World_ReplaceBorderBounds(World* self, const Vec3* first, const Vec3* second) {
    ::map::Edge& edge = ::map::edgeOf(self);
    const float widthFactor = (second->x - first->x) / (edge.east - edge.west);
    const float depthFactor = (first->z - second->z) / (edge.north - edge.south);
    for (s32 side = 0; side < 4; ++side) {
        const float factor = side == 0 || side == 2 ? widthFactor : depthFactor;
        ListNode* end = self->borderZones[side].end.get();
        for (ListNode* node = end->next.get(); node != end; node = node->next.get()) node->zone->width *= factor;
    }
    edge = {first->x, first->y, first->z, second->x, second->y, second->z};
    exe::World_LayoutBorderZoneRecords(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::world::replaceBorderBounds), "scene_world_replace_border_bounds", "World_ReplaceBorderBounds", GAME_MEMBER(World_ReplaceBorderBounds)},
};
const bool installed = install(rows);
}  // namespace
}
