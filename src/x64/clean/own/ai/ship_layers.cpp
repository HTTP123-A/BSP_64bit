// ship_layers.cpp - for which depth of water the forbidden zones count while the computer steers a ship. The map has layers of zones: the higher the layer, the deeper
// the water that it leaves free. A ship keeps to the highest layer that its formation needs, and to a lower one where it is, or wants to go, into shallower water.
#include "ship_navigation.h"
#include "avoid_settings.h"
#include "ai_calls.h"
#include "own/ships/role_state.h"

namespace game::ai {
namespace {
// ---- the layers of the map
const void* layers() { return callVia<const void*>(k3_004218E0, ::game::exe::fn::zones::all, 0); }
s32 lowestLayer() { return callVia<s32>(k3_00412170, ::game::exe::fn::ai::BSP_AvoidZoneManager_FirstLayer, layers()); }
s32 highestLayer() { return callVia<s32>(k3_00412180, ::game::exe::fn::ai::BSP_AvoidZoneManager_LastLayer, layers()); }
s32 above(s32 layer) { return callVia<s32>(k3_004121B0, ::game::exe::fn::ai::BSP_AvoidZoneManager_NextLayerOrLast, layers(), {layer}); }                     // the highest: itself
s32 below(s32 layer) { return callVia<s32>(k3_00417D60, ::game::exe::fn::ai::BSP_AvoidZoneManager_PreviousLayerOrFirst, layers(), {layer}); }                 // the lowest: itself
struct Layer { u8 unknown00[0x10]; s32 number; };
const ForbiddenZones* zonesOf(s32 layer) { return callVia<const ForbiddenZones*>(k3_004120D0, ::game::exe::fn::zones::ofKind, layers(), {layer}); }            // of the next lower one if the map has no such layer
bool isForbidden(const Point& place, s32 layer) { return zoneAt(zonesOf(layer), place) != nullptr; }
Point freeWaterNear(const Point& place, s32 layer) {
    constexpr float kClearance = 3.0f;                                       // metres
    return nearestWater(zonesOf(layer), place, kClearance);
}
s32 onTheMap(s32 layer) {
    const s32 lowest = lowestLayer(), highest = highestLayer();
    return layer < lowest ? lowest : layer > highest ? highest : layer;
}
bool lowerUntilFree(s32& layer, const Point& place) {                        // false = it is free as it is
    if (!isForbidden(place, layer)) return false;
    for (s32 lower = below(layer); lower < layer; lower = below(layer)) {
        layer = lower;
        if (!isForbidden(place, layer)) break;
    }
    return true;
}
float pause(const AvoidSettings::Between& between) { return randomBetween(between.least, between.most); }

// ---- what the formation and the ship need
void findNeeds(Navigation* navigation) {
    const Ship* ship = navigation->ship.get();
    navigation->groupLayer = isLedByPlayer(ship) ? callVia<s32>(k3_0070E450, ::game::exe::fn::ships::BSP_ShipGroup_ControllerAreaKey, formationOf(ship)) : callVirtual<s32>(ship, 133);
    const bool goesAshore = isKind(ship, static_cast<UnitKind>(kLandingShip)) && callVirtual<bool>(ship, 67);              // ?
    navigation->classLayer = goesAshore ? 0 : ship->type->zoneLayer;
    navigation->groupLayer = onTheMap(navigation->groupLayer);
}

// ---- the water ahead
Point placeSoon(const Navigation* navigation) {                              // the faster, the farther ahead or astern
    const float speed = speedAhead(navigation->ship.get());
    const bool isAhead = speed >= 0.0f;
    const float share = isAhead ? ramp(speed / navigation->topSpeed, 0.1f, 0.0f, 0.5f, 1.5f) : ramp(-speed / navigation->topSpeed, 0.1f, 0.0f, 0.4f, 1.0f);
    return navigation->place + ((isAhead ? navigation->placeAhead : navigation->placeAstern) - navigation->place) * share;
}
bool hasMoved(const Point& place, const Point& lookedAt) {                   // more than a metre since the last look
    const Point way = place - lookedAt;
    return exactDot(way, way) > 1.0f;
}
bool lookAhead(Navigation* navigation) {                                     // true = another layer there
    const s32 before = navigation->layerHere;
    const Ship* ship = navigation->ship.get();
    navigation->untilDepthLook += pause(avoidSettings().depthLook);
    const float speed = speedAhead(ship);                                   // asked for first, as the exe does: inside one expression each compiler picks its own order
    const float share = std::fabs(speed / callFloatVia(k3_0080FC30, ::game::exe::fn::hullBody::referenceSpeed, ship));
    navigation->untilDepthLook *= ramp(share, 0.1f, 2.0f, 0.6f, 1.0f);       // a slow ship looks less often
    const Point place = placeSoon(navigation);
    if (!hasMoved(place, navigation->depthLookedAt)) return false;
    navigation->depthLookedAt = place;
    s32& layer = navigation->layerHere;
    layer = onTheMap(layer);
    if (!lowerUntilFree(layer, place) && layer < navigation->groupLayer) {   // the exe goes on above that of the formation, too
        for (s32 next = above(layer); next > layer && !isForbidden(place, next); next = above(layer)) layer = next;
    }
    return layer != before;
}

// ---- the water at the goal
bool lookAtGoal(Navigation* navigation) {                                    // true = another layer there
    const Steering& steering = steeringOf(navigation);
    if (steering.mode != kGoToPoint && steering.mode != kGoToPointDirectly) {
        constexpr float kNowhere = 1e10f;
        navigation->goalLayer = navigation->layerHere;
        navigation->goalLookedAt = {kNowhere, kNowhere};
        return false;
    }
    navigation->untilGoalLook += pause(avoidSettings().goalLook);
    s32& layer = navigation->goalLayer;
    const s32 before = layer;
    const Point goal = steering.goal;
    if (hasMoved(goal, navigation->goalLookedAt)) {
        navigation->goalLookedAt = goal;
        layer = navigation->groupLayer;
        lowerUntilFree(layer, goal);
    }
    const bool isOther = layer != before;
    layer = std::max(layer, navigation->classLayer);
    return isOther;
}

// ---- the choice
// The goal lies in shallower water than the formation needs: near the goal its layer counts, farther off the highest one that is free within the ship's full circle.
s32 layerForGoal(const Navigation* navigation) {
    const Point goal = steeringOf(navigation).goal;
    const float reach = navigation->turnWidth * navigation->turnWidth;
    const auto isNear = [&](const Point& place) { return reach > exactDot(place - navigation->place, place - navigation->place); };
    if (isNear(goal)) return navigation->goalLayer;
    s32 layer = navigation->groupLayer;
    while (isNear(freeWaterNear(goal, layer))) {                             // ends only because the goal's layer is one of the map, never below its lowest
        layer = below(layer);
        if (layer <= navigation->goalLayer) break;
    }
    return layer;
}
// It stands in a zone of the next layer, which it needs: the way out into the deeper water, for ship_heading.cpp.
void keepOffShore(Navigation* navigation, s32 next) {
    navigation->isNearShore = 1;
    const Point way = freeWaterNear(navigation->place, next) - navigation->place;
    const float distance = exactLength(way);
    if (1.0f > distance) {
        navigation->shoreDistance = 1.0f;
        navigation->shoreDirection = {0.0f, 0.0f};
    } else {
        navigation->shoreDistance = distance;
        navigation->shoreDirection = {way.x / distance, way.y / distance};
    }
    if (next < navigation->layer || navigation->shoreDistance > navigation->fullTurnRadius) navigation->shoreDistance = navigation->fullTurnRadius;
}
void climbTo(Navigation* navigation, s32 wanted) {                           // up through the layers whose zones the ship is out of
    s32 next;
    do {
        next = above(navigation->layerHere);
        if (isForbidden(navigation->place, next)) {
            keepOffShore(navigation, next);
            return;
        }
        navigation->layerHere = next;
    } while (next < wanted);
}
s32 layerOfFormation(const Navigation* navigation) {                         // one that the map has
    const s32 needed = navigation->groupLayer;
    const auto* found = reinterpret_cast<const Layer*>(zonesOf(needed));
    if (!found) return needed;
    return found->number < needed ? above(found->number) : found->number;
}
void chooseLayer(Navigation* navigation) {
    navigation->untilLayerChoice = pause(avoidSettings().layerChoice);
    navigation->isNearShore = 0;
    navigation->layer = navigation->goalLayer < navigation->groupLayer ? layerForGoal(navigation) : navigation->groupLayer;
    if (navigation->layerHere >= navigation->layer) return;
    climbTo(navigation, navigation->layer);
    navigation->layer = std::min(navigation->layerHere, layerOfFormation(navigation));
}

void keepLayer(Navigation* navigation, float seconds) {
    if (!navigation->ship) return;
    findNeeds(navigation);
    navigation->untilDepthLook -= seconds;
    navigation->untilLayerChoice -= seconds;
    navigation->untilGoalLook -= seconds;
    bool isOther = false;
    if (0.0f >= navigation->untilDepthLook) isOther = lookAhead(navigation);
    else if (0.0f >= navigation->untilGoalLook) isOther = lookAtGoal(navigation);
    if (isOther || 0.0f > navigation->untilLayerChoice) chooseLayer(navigation);
}

extern "C" const x32::Fn k3a_009ECA20 = GAME_MEMBER(keepLayer); extern "C" void k3_009ECA20(x32::Cpu& c) { k3a_009ECA20(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_SelectNavigationLayer), "ai_ships", "keepLayer", k3a_009ECA20},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
