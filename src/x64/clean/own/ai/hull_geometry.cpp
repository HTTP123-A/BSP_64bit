// hull_geometry.cpp - where a ship that the computer steers lies on the map: the two ends of the way that it is about to run on, its directions and its turning circles.
#include "ship_navigation.h"
#include "ai_calls.h"

namespace game::ai {
namespace {
struct CollisionNode;
Point placeOnKeel(const Ship* ship, float ahead) {                           // metres from its middle, below 0 = astern
    positionOf(ship);                                                        // brings the matrix up to date
    const Vec3 fromMiddle{0.0f, 0.0f, ahead};
    Vec3 place;
    callVia<u32>(k3_004142E0, ::game::exe::fn::ship::showImpact, &fromMiddle, {&place, ship->axes});
    return mapPoint(place);
}
Point opposite(const Point& way) { return {-way.x, -way.y}; }

void layOutHull(Navigation* navigation) {
    const Ship* ship = navigation->ship.get();
    navigation->placeAhead = placeOnKeel(ship, navigation->keepsAway);
    navigation->placeAstern = placeOnKeel(ship, -navigation->keepsAway);
    navigation->place = mapPoint(positionOf(ship));

    const Point ahead = navigation->placeAhead - navigation->place;
    navigation->ahead = ahead * callFloatVia(k3_00419260, ::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, &ahead);
    navigation->right = {-navigation->ahead.y, navigation->ahead.x};
    navigation->left = opposite(navigation->right);
    const Point toCentre = navigation->right * navigation->circleRadius;
    navigation->turnCentres[0] = navigation->place + toCentre;
    navigation->turnCentres[1] = navigation->place - toCentre;

    navigation->mostHeight = 50.0f;                                          // metres, for a ship without a body to hit
    navigation->leastHeight = -10.0f;
    if (const auto* node = callVirtual<const CollisionNode*>(ship, 8)) {
        Vec3 least, most;
        callVia<u32>(k3_0098A8E0, ::game::exe::fn::other::BSP_CollisionNode_CopyCachedWorldBounds, node, {&least, &most});
        navigation->mostHeight = most.y;
        navigation->leastHeight = least.y;
    }
}

extern "C" const x32::Fn k3a_009DE2F0 = GAME_MEMBER(layOutHull); extern "C" void k3_009DE2F0(x32::Cpu& c) { k3a_009DE2F0(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_RebuildHullGeometry), "ai_ships", "layOutHull", k3a_009DE2F0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
