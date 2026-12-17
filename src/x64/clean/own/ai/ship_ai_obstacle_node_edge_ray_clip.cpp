// by hand: fix_ai, 15.12.2026; the judge: proven
#include "ship_ai_obstacle_node_edge_ray_clip_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_ship_ai_obstacle_node_edge_ray_clip {
namespace {
// 9D8210
// does the ray cross the edge a-b before ioRange? ioRange becomes the distance
bool ShipAi_ObstacleNodeEdgeRayClip(ShipAi* self, Object_2* a, Object_3* b, Object_4* origin, Object_5* dir, float* ioRange) {
    if (self->field_68 != 0 || self->field_69 != 0) return false;
    const float ax = a->field_0 - origin->field_0, az = a->field_4 - origin->field_4;
    const float bx = b->field_0 - origin->field_0, bz = b->field_4 - origin->field_4;
    const double dirX = dir->field_0, dirZ = dir->field_4;
    const float alongA = dirZ * az + dirX * ax, alongB = dirZ * bz + dirX * bx;
    if (0.0f >= alongA && 0.0f > alongB) return false;
    const float range = *ioRange;
    if (alongA >= range && alongB >= range) return false;
    const float sideA = ax * dirZ - az * dirX, sideB = bx * dirZ - bz * dirX;
    if (!(0.0 > double(sideB) * sideA)) return false;
    const float share = std::fabs(sideA) / float(std::fabs(sideB) + std::fabs(sideA));
    const float hitX = a->field_0 + share * (b->field_0 - a->field_0), hitZ = a->field_4 + share * (b->field_4 - a->field_4);
    const float distance = dirX * float(hitX - origin->field_0) + dirZ * float(hitZ - origin->field_4);
    if (!(distance > 0.0f && range > distance)) return false;
    *ioRange = distance;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleNodeEdgeRayClip), "ai_ship_ai_obstacle_node_edge_ray_clip", "ShipAi_ObstacleNodeEdgeRayClip", GAME_MEMBER(ShipAi_ObstacleNodeEdgeRayClip)},
};
extern "C" const x32::Fn k3a_009D8210 = GAME_MEMBER(ShipAi_ObstacleNodeEdgeRayClip); extern "C" void k3_009D8210(x32::Cpu& c) { k3a_009D8210(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
