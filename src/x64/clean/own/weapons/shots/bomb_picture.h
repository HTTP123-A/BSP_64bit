// bomb_picture.h - a bomb, a depth charge, a torpedo or a rocket between two fixed steps: where it is drawn, and its trails (row 6E1060 in flight.cpp).
#pragma once
#include "own/weapons/shots/shots_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/weapons/missiles/missile_look_game.h"

namespace weapons::shots {
using game::callVia;
struct StepPart { u32 table; };                                           // gets the fixed steps and the pictures; those functions are called with its address
struct Model { u8 unknown00[0xC]; Ref<Node> node; };
struct Bomb : Entity {
    u8 unknown150[0x310 - 0x150];
    Flight flight;
    StepPart step;
    u8 unknown3E8[0x410 - 0x3E8];
    float waitsInRack;                                                    // ? below 0: does not move yet
    u32 unknown414;
    Matrix settled;                                                       // at the end of the last fixed step
    u8 hasLeftRack, isVisible, unknown45A[0xA];                           // ?
    Ref<Model> model;
};
FIELD_AT(Bomb, flight, 0x310); FIELD_AT(Bomb, step, 0x3E4); FIELD_AT(Bomb, waitsInRack, 0x410); FIELD_AT(Bomb, settled, 0x418); FIELD_AT(Bomb, hasLeftRack, 0x458); FIELD_AT(Bomb, model, 0x464);
inline Bomb* bombOf(StepPart* step) { return reinterpret_cast<Bomb*>(reinterpret_cast<u8*>(step) - offsetof(Bomb, step)); }

// ---- the trails
struct TrailNode { u8 unknown00[0x110]; Ref<Node> end; };
FIELD_AT(TrailNode, end, 0x110);
inline Vec3 trailEnd(const Effect* trail) { return positionOf(reinterpret_cast<const TrailNode*>(trail)->end.get()); }
inline void moveTrail(Effect* trail, const Vec3& place) { callVia<u32>(k3_004842C0, exe::fn::shot::touchWater, trail, {&place}); }

// bubbles leave the shot where its class says, on the back of a torpedo for example
inline void showWaterTrail(const Flight& flight) {
    Effect* const trail = flight.waterTrail.get();
    if (!trail) return;
    const Matrix& world = worldOf(flight.entity.get());
    moveTrail(trail, turned(flight.trailPlace, world) + world.place);
}
// the trail in the air follows the shot; once it has moved, the trail is also turned so that it lies along the way since the last puff
inline void showAirTrail(Bomb* bomb) {
    constexpr float kLeastWaySquared = 1e-4f;                             // m^2: 1 cm
    Effect* const trail = bomb->flight.airTrail.get();
    if (!trail) return;
    const Vec3 end = trailEnd(trail);
    const Matrix& world = worldOf(bomb);
    const Vec3 way = world.place - end;
    moveTrail(trail, world.place);
    if (!(dot(way, way) > kLeastWaySquared)) return;
    Matrix along = world;
    along.forward = way;
    callVia<u32>(k3_0085DC80, exe::fn::math::makeSquare, &along);
    callVia<u32>(k3_0053D9C0, exe::fn::shot::splash, trail, {&along});
}

// ---- the picture: the shot is moved on by the time since the last fixed step (faster for shells that fly a long way in less time), then its trails and
// its model follow
inline void showBomb(StepPart* step, float seconds) {
    constexpr int kMoveInAir = 101, kMoveInWater = 102, kSetWorldMatrix = 13;   // functions of the shot, of a node of the model
    Bomb* const bomb = bombOf(step);
    const Flight& flight = bomb->flight;
    if (bomb->waitsInRack >= 0.0f) {
        if (bomb->hasLeftRack) callVirtual(bomb, flight.swims() ? kMoveInWater : kMoveInAir, {seconds * flight.cls->timeScale});
        if (flight.swims()) showWaterTrail(flight);
        else showAirTrail(bomb);
    }
    constexpr float kFixedStep = 0.05f;                                   // the wave of the fixed step calls this too, with a whole step; a picture has the part that is left
    if (seconds < kFixedStep) missile::look::shown(game::addressOf(bomb));
    const Model* const model = bomb->model.get();
    if (!bomb->hasLeftRack || !model) return;
    Matrix world = worldOf(bomb);
    world.w0 = world.w1 = world.w2 = 0.0f;
    world.w3 = 1.0f;
    callVirtual(model->node.get(), kSetWorldMatrix, {&world});
}
}  // namespace weapons::shots
