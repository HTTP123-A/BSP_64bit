// by hand: fix_ai, 15.12.2026; the judge: proven
#include "ship_ai_path_search_probe_edge_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_ship_ai_path_search_probe_edge {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


// 9E3040
// one step of the path search: does a zone lie on the straight way? Then up to two new nodes, round its left and its right corner
bool ShipAiPathSearch_ProbeEdge(ShipAiPathSearch* self, s32 edge, Ref<ShipAiPathNode>* leftNode, Ref<ShipAiPathNode>* rightNode, float radius) {
    const auto* from = edge == -1 ? self->field_20.get() : self->field_24.get();
    const auto* start = &self->field_18;
    const auto* end = &from->field_18;
    Ref<AvoidZone> zone{};
    s32 hit{};
    auto* zones = exe::AvoidZoneManager_GetSingleton(0);
    if (!exe::AvoidZoneManager_SegmentHit(zones, self->field_40, start, end, &zone, &hit)) return false;
    s32 left = -1, right = -1;
    Object_2 leftPoint{9999.0f, 9999.0f}, rightPoint{9999.0f, 9999.0f};
    const s32 side = from->avoidZone_8.get() == zone.get() ? from->field_14 : 0;
    const s32 corner = self->avoidZone_8.get() == zone.get() ? self->field_C : -1;
    const s32 free = exe::AvoidZone_TangentCorners(zone, end->field_0, end->field_4, hit, corner, side, radius, &leftPoint, &rightPoint, &left, &right);
    const float straight = headingOf(end->field_0 - start->field_0, end->field_4 - start->field_4);
    const auto outside = [](const Object_2& point) {
        const Vec3 place{point.field_0, 0.0f, point.field_4};
        return exe::Game_PointOutsideMapBounds(g_E188A8, &place);
    };
    const auto turn = [start, straight](const Object_2& point) {
        const Object_2 way{point.field_0 - start->field_0, point.field_4 - start->field_4};
        return exe::Math_SubtractWrappedAngle(straight, exe::Geometry_HeadingAngle(&way));
    };
    if (left >= 0 && (outside(leftPoint) || 0.0f > turn(leftPoint))) left = -1;
    if (right >= 0 && (outside(rightPoint) || turn(rightPoint) > 0.0f)) right = -1;
    const auto addNode = [self, &zone](Ref<ShipAiPathNode>& node, const Object_2& point, s32 atCorner, u8 atSide) {
        auto* memory = as<ShipAiPathNode>(allocate(sizeof(ShipAiPathNode)));
        node.address = memory ? addressOf(exe::ShipAiPathNode_Init(memory, &point, self->field_40)) : 0;
        node->zone = zone;
        node->corner = atCorner;
        node->side = atSide;
        exe::ShipAiPathNode_AttachCornerRecord(node);
    };
    const bool addLeft = free <= 0 && left >= 0, addRight = free >= 0 && right >= 0;
    if (addLeft) addNode(*leftNode, leftPoint, left, 255);
    if (addRight) addNode(*rightNode, rightPoint, right, 1);
    if (!addLeft && !addRight) self->field_30 = 1;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAiPathSearch_ProbeEdge), "ai_ship_ai_path_search_probe_edge", "ShipAiPathSearch_ProbeEdge", GAME_MEMBER(ShipAiPathSearch_ProbeEdge)},
};
extern "C" const x32::Fn k3a_009E3040 = GAME_MEMBER(ShipAiPathSearch_ProbeEdge); extern "C" void k3_009E3040(x32::Cpu& c) { k3a_009E3040(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
