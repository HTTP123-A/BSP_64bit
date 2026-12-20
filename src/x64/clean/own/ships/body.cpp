// body.cpp - the hull in the physics: what it collides with, the parts that come off, the spray where a wreck goes down.
#include "../shared/owners.h"
#include "ship_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
// ---- collisions
template <class F> void forShapes(const HullBody* body, F&& action) {
    for (Shape* shape = firstShape(body); shape; shape = shape->next.get()) action(shape);
}
// collision group bits of the physics, one per kind of ship
enum CollisionGroup : u32 {
    kBattleshipGroup = 1u << 4, kMotherShipGroup = 1u << 5, kDestroyerGroup = 1u << 6, kTorpedoBoatGroup = 1u << 7, kLandingShipGroup = 1u << 8, kSecondLandingShipGroup = 1u << 9,
    kCargoGroup = 1u << 10, kCruiserGroup = 1u << 11, kHeavyCruiserGroup = 1u << 12, kSubmarineGroup = 1u << 13,
};
u32 groupsOf(const Ship* ship) {                                             // one bit per kind of ship, some kinds have two
    const auto* const unitClass = ship->shipClass.get();
    const bool second = reinterpret_cast<const u8*>(unitClass)[0x808] != 0;  // ? depends on the kind; heavy cruiser for cruisers
    switch (vcall<s32, exe::slot::unitClass::kindNumber>(unitClass)) {
    case 7: return kDestroyerGroup;
    case 8: return kSubmarineGroup;
    case 9: return kMotherShipGroup;
    case 10: return second ? kHeavyCruiserGroup : kCruiserGroup;
    case 11: return kCargoGroup;
    case 12: return second ? kSecondLandingShipGroup : kLandingShipGroup;
    case 13: return kBattleshipGroup;
    case 14: return kTorpedoBoatGroup;
    default: return 0;
    }
}
void setSolid(HullBody* body, u8 isSolid) {
    body->isSolid = isSolid;
    const u32 groups = groupsOf(body->ship.get());
    forShapes(body, [=](Shape* shape) { isSolid ? addGroups(shape, groups) : removeGroups(shape, groups); });
}
void clearShape(HullBody* body) {                                            // ? a sunk hull touches nothing
    if (!body->physics) return;
    forShapes(body, [](Shape* shape) {
        thiscall<void, ::game::exe::fn::ship::clearShape>(shape, 0);
        thiscall<void, ::game::exe::fn::shape::setFlag>(shape, 0);
    });
}
void releaseBody(HullBody* body) {
    if (body->physics) thiscall<void, ::game::exe::fn::ship::releaseBody>(reinterpret_cast<const Ref<void>*>(reinterpret_cast<const u8*>(owners::game<Ref<Game>>().get()) + 0x18)->get(), body->physics.get());
    body->physics.address = 0;
}
Vec3* velocity(const HullBody* body, Vec3* out) {
    Vec3 room;
    *out = *thiscall<const Vec3*, ::game::exe::fn::ship::velocity>(body->physics.get(), &room);
    return out;
}

// ---- parts
void detachAll(HullBody* body) {
    constexpr float kIsOff = -10000.0f;
    const auto count = [body] { return body->partStrength ? (body->partStrengthEnd.address - body->partStrength.address) >> 2 : 0u; };   // read again each step
    for (u32 i = 0; i < count(); ++i) {                                  // by index, as the game: a part that goes may change the list
        float& strength = body->partStrength.get()[i];
        if (strength > 0.0f) {
            strength = kIsOff;
            detachPart(body, static_cast<s32>(i), {});
        }
    }
}
void breakPeriscopeOf(HullBody* body) {
    if (!body->periscopeJoint) return;
    Submarine* const ship = body->ship.get();
    showNode(ship->periscopeNode.get(), 0.0f);
    ship->periscopeState = kPeriscopeBroken;
    ship->periscopeBrokenSeconds = 0.0f;
    ship->periscopeSeconds = gameTime();
    ship->periscopeMendTime = gameTime() + settings().periscopeMendSeconds;
    thiscall<void, ::game::exe::fn::ship::breakPeriscopeOf>(body->periscopeJoint.get(), 2);                 // ? it holds no longer
}
struct SeenBy { union { FIELD(0x6B8, s32, contactStep); }; };                // below 0: never
bool heardLately(const SeenBy* unit) { return unit->contactStep >= 0 && thiscall<float, ::game::exe::fn::unit::contactAgeSeconds>(unit) < 3.0f; }

// ---- a wreck under water: bubbles and foam above it, now and then
struct BodyPose { Vec3 right, up, forward, place; };
Vec3 onSurface(const HullBody* wreck, float x, float z, float& height) {
    const auto* const pose = thiscall<const BodyPose*, ::game::exe::fn::object::fieldAt8Accessor>(wreck->wreck.get());
    const Vec3 at = plus(plus(pose->place, pose->right, x), pose->forward, z);
    height = at.y;
    return {at.x, 0.0f, at.z};
}
void startOnce(CountedObject* description, const Vec3& place) {
    EffectHolder effect;
    startInWorld(effect, description, standingAt(place));
    if (effect) stateOf(effect.get()).isOver = 1;                            // ? it ends by itself
}
void sprayAbove(const HullBody* wreck) {
    if (randomBits(1) % 10 != 0) return;
    Vec3 low, high;
    thiscall<void, ::game::exe::fn::ship::sprayAbove>(wreck->wreck.get(), &low, &high);
    const float x = randomBetween(low.x, high.x), z = randomBetween(low.z, high.z);
    float height;
    const Vec3 place = onSurface(wreck, x, z, height);
    if (height < 0.0f) startOnce(settings().wreckBubbles.get(), place);
}
void sprayBeside(const HullBody* wreck) {
    if (randomBits(1) % 100 != 0) return;
    Vec3 low, high;
    thiscall<void, ::game::exe::fn::ship::sprayAbove>(wreck->wreck.get(), &low, &high);
    const float choice = randomBetween(-1.0f, 1.0f), side = choice < 0.0f ? -1.0f : choice > 0.0f ? 1.0f : 0.0f;
    const float x = side * (high.x - low.x) * 0.5f, z = randomBetween(low.z, high.z);
    float height;
    const Vec3 place = onSurface(wreck, x, z, height);
    startOnce(settings().wreckFoam.get(), place);
}

x32::Rep rows[] = {
    {0x92BD70, "ship_body", "setSolid", GAME_MEMBER(setSolid)},
    {0x92BD30, "ship_body", "clearShape", GAME_MEMBER(clearShape)},
    {0x92CFD0, "ship_body", "releaseBody", GAME_MEMBER(releaseBody)},
    {0x92D6A0, "ship_body", "velocity", GAME_MEMBER(velocity)},
    {0x935C70, "ship_body", "detachAll", GAME_MEMBER(detachAll)},
    {0x9373C0, "ship_body", "breakPeriscopeOf", GAME_MEMBER(breakPeriscopeOf)},
    {0x92CE70, "ship_body", "heardLately", GAME_MEMBER(heardLately)},
    {0x92A6D0, "ship_body", "sprayAbove", GAME_MEMBER(sprayAbove)},
    {0x92A8C0, "ship_body", "sprayBeside", GAME_MEMBER(sprayBeside)},
};
extern "C" const x32::Fn k3a_0092A6D0 = GAME_MEMBER(sprayAbove); extern "C" void k3_0092A6D0(x32::Cpu& c) { k3a_0092A6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092A8C0 = GAME_MEMBER(sprayBeside); extern "C" void k3_0092A8C0(x32::Cpu& c) { k3a_0092A8C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092BD30 = GAME_MEMBER(clearShape); extern "C" void k3_0092BD30(x32::Cpu& c) { k3a_0092BD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092BD70 = GAME_MEMBER(setSolid); extern "C" void k3_0092BD70(x32::Cpu& c) { k3a_0092BD70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092D6A0 = GAME_MEMBER(velocity); extern "C" void k3_0092D6A0(x32::Cpu& c) { k3a_0092D6A0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
