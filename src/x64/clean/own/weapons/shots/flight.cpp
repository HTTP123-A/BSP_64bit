// flight.cpp - the way of bullets, bombs, torpedoes and rockets: the fixed steps, the places between two steps, trails and motors.
#include "own/ai/ranges.h"
#include "../own_functions.h"
#include "../../shared/owners.h"
#include <atomic>
#include <cstring>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "shots_types.h"
#include "../projectile/projectile.h"
#include "flat_fire.h"
#include "../scale_fire.h"
#include "../shell_trails_ini.h"
#include "../game_types.h"   // weapon_cpp::Game::camera
namespace effects { bool loadedEffect(void* kindSlot, int number); }   // own/effects/part_kinds.cpp: Effects[number] if this mission loaded it

namespace weapons::shots {
namespace {
struct StepPart { u32 table; };                                           // gets the fixed steps and the pictures; those functions are called with its address
struct Model { u8 unknown00[0xC]; Ref<Node> node; };

// ---- bullets: from the place of the last step along the speed, the gravity is added in between
struct Bullet : Entity {
    u8 unknown150[0x20];
    Flight flight;
    StepPart step;
    u8 unknown248[0x280 - 0x248];
    Ref<Model> model;
};
FIELD_AT(Bullet, flight, 0x170); FIELD_AT(Bullet, step, 0x244); FIELD_AT(Bullet, model, 0x280);
Bullet* bulletOf(StepPart* step) { return reinterpret_cast<Bullet*>(reinterpret_cast<u8*>(step) - 0x244); }

void placeBullet(Bullet* bullet, float seconds, bool falls) {
    Entity* entity = bullet->flight.entity.get();
    Vec3 place = bullet->flight.settledPlace + bullet->flight.velocity * seconds;
    if (falls) place.y -= kGravity * seconds * seconds * 0.5f;
    localOf(entity).place = place;
    forgetWorld(entity);
}
void placeFallingBullet(Bullet* bullet, float seconds) { placeBullet(bullet, seconds, !bullet->flight.cls->fliesStraight); }
void placeStraightBullet(Bullet* bullet, float seconds) { placeBullet(bullet, seconds, false); }
void slowDown(Bullet* bullet, float seconds) { projectile::of(&bullet->flight).drag(seconds); }                        // in water
float flightSpeed(const Flight* flight) { return projectile::of(flight).speed((game::cpu().cw & 0x300) != 0); }
float bulletSpeed(const Bullet* bullet) { return flightSpeed(&bullet->flight); }
void settleBullet(StepPart* step) {                                       // the end of a fixed step
    Flight& flight = bulletOf(step)->flight;
    flight.placeBefore = flight.settledPlace;
    flight.settledPlace = positionOf(flight.entity.get());
}
void showBullet(StepPart* step, float seconds) {                          // in every picture
    Bullet* bullet = bulletOf(step);
    callVirtual(bullet, bullet->flight.swims() ? 70 : 69, {seconds * bullet->flight.cls->timeScale});
    if (const Model* model = bullet->model.get()) callVirtual(model->node.get(), 13, {&worldOf(bullet)});
}

// ---- bombs, depth charges, torpedoes, rockets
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
Bomb* bombOf(StepPart* step) { return reinterpret_cast<Bomb*>(reinterpret_cast<u8*>(step) - 0x3E4); }

void setVisible(Bomb* bomb, u8 visible) {
    bomb->isVisible = visible;
    if (const Model* model = bomb->model.get()) call(exe::fn::node::setVisibility, model->node.get(), {visible ? 1.0f : 0.0f, 0});
}
void settleBomb(StepPart* step) {
    Bomb* bomb = bombOf(step);
    bomb->flight.placeBefore = bomb->flight.settledPlace;
    bomb->flight.settledPlace = bomb->settled.place;
    bomb->settled = worldOf(bomb);
}
void placeBomb(Bomb* bomb, float seconds) {
    localOf(bomb).place = bomb->settled.place + bomb->flight.velocity * seconds;
    forgetWorld(bomb);
}
void fall(Bomb* bomb, float seconds) {                                    // in the air
    Vec3& velocity = bomb->flight.velocity;
    if (!bomb->flight.cls->fliesStraight) {
        velocity.y -= kGravity * seconds;
        velocity = velocity + bomb->flight.push * seconds;
    }
    const float speed = std::sqrt(dot(velocity, velocity));
    Matrix& local = localOf(bomb);                                        // the nose follows the way slowly
    local.forward.y = local.forward.y * 0.9f + velocity.y * (speed > 0.0f ? 1.0f / speed : 0.0f) * 0.1f;
    call(exe::fn::math::makeSquare, &local);
}
float bombSpeed(const Bomb* bomb) { return flightSpeed(&bomb->flight); }
struct LaunchMessage { u8 unknown00[0xC]; s32 step; u8 unknown10[0x2C]; Vec3 velocity, push; };
FIELD_AT(LaunchMessage, velocity, 0x3C);
void launch(Bomb* bomb, const LaunchMessage* message) {                   // from another computer: runs the steps that passed on the way
    Matrix start;
    bomb->settled = *call<const Matrix*>(exe::fn::shot::launchMatrix, message, {&start});
    bomb->flight.velocity = message->velocity;
    bomb->flight.push = message->push;
    const s32 late = global<s32>(exe::var::stepNumber) - message->step;
    if (late <= 0) return;
    call(exe::fn::shot::runSteps, &bomb->step, {late});
    callVirtual(&bomb->step, 1, {global<float>(exe::var::stepSeconds)});
}

struct TrailNode { u8 unknown00[0x110]; Ref<Node> end; };
Vec3* trailEnd(const TrailNode* trail, Vec3* out) { *out = positionOf(trail->end.get()); return out; }
void showTrails(Bomb* bomb) {
    Flight& flight = bomb->flight;
    if (flight.swims()) {
        Effect* trail = flight.waterTrail.get();
        if (!trail) return;
        const Matrix& world = worldOf(flight.entity.get());
        const Vec3 place = turned(flight.trailPlace, world) + world.place;
        call(exe::fn::shot::touchWater, trail, {&place});
        return;
    }
    Effect* trail = flight.airTrail.get();
    if (!trail) return;
    Vec3 end;
    trailEnd(reinterpret_cast<const TrailNode*>(trail), &end);
    Matrix m = worldOf(bomb);
    const Vec3 place = m.place, way = place - end;
    call(exe::fn::shot::touchWater, trail, {&place});
    if (dot(way, way) <= 1e-4f) return;
    m.forward = way;                                                      // the puffs lie along the way
    call(exe::fn::math::makeSquare, &m);
    call(exe::fn::shot::splash, trail, {&m});
}
void showBomb(StepPart* step, float seconds) {
    Bomb* bomb = bombOf(step);
    if (bomb->waitsInRack >= 0.0f) {
        if (bomb->hasLeftRack) callVirtual(bomb, bomb->flight.swims() ? 102 : 101, {seconds * bomb->flight.cls->timeScale});
        showTrails(bomb);
    }
    const Model* model = bomb->model.get();
    if (!bomb->hasLeftRack || !model) return;
    Matrix m = worldOf(bomb);
    m.w0 = m.w1 = m.w2 = 0.0f;
    m.w3 = 1.0f;
    callVirtual(model->node.get(), 13, {&m});
}

// ---- trails and motors
Entity* entityOf(Flight* flight) { return reinterpret_cast<Entity*>(reinterpret_cast<u8*>(flight) - 0x310); }
void startEffect(Counted<Effect>& place, Effect* description, const Vec3& at) {
    if (!description) return;
    _InterlockedIncrement(reinterpret_cast<WinLong*>(&description->users));                                                             // the game lets go of it
    Counted<Effect> made{};
    callRegisters(exe::fn::effect::startAtPlace, &made, global<u32>(owners::game<u32>() + 0x19EC), {description, &at, 1, 0});
    place.set(made.get());
    made.set(nullptr);
}
void startMotor(Flight* flight) {
    const ShotClass* cls = flight->cls.get();
    if (!cls->airTrail && !cls->waterTrail) return;
    const Vec3 place = worldOf(entityOf(flight)).place;
    startEffect(flight->airTrail, cls->airTrail.get(), place);
    startEffect(flight->waterTrail, cls->waterTrail.get(), place);
    if (!cls->waterTrail || !flight->waterTrail) return;
    const float seconds = cls->kind == kTorpedoShot ? 1.0f / callVirtualFloat(cls, 7) : 1.0f / 30.0f;
    *reinterpret_cast<float*>(reinterpret_cast<u8*>(flight->waterTrail.get()) + 0x50) = seconds;                                     // ? time between two puffs
}
void leaveWater(Flight* flight, u32) {
    if (!flight->isInWater) return;
    flight->isInWater = 0;
    if (flight->airTrail) call(exe::fn::effect::stop, flight->airTrail.get());
    if (flight->waterTrail) call(exe::fn::pointEffect::stopAllParts, flight->waterTrail.get());
}
void ageOwner(Flight* flight, float seconds) {                            // after a while a shot can hit the one who fired it
    if (projectile::of(flight).graceExpired(seconds)) watch(&flight->owner, nullptr);
}

// ---- torpedoes
constexpr float kPropellerTurns = 26.1799393f;                            // radians per second: 250 turns a minute
struct Torpedo : Bomb {
    u8 unknown468[0x4A0 - 0x468];
    Ref<Entity> propeller;
    Matrix propellerSettled;
};
FIELD_AT(Torpedo, propellerSettled, 0x4A4);
void settleTorpedo(StepPart* step) {
    settleBomb(step);
    auto* torpedo = static_cast<Torpedo*>(bombOf(step));
    if (torpedo->propeller) torpedo->propellerSettled = localOf(torpedo->propeller.get());
}
void placeTorpedo(Torpedo* torpedo, float seconds) {
    placeBomb(torpedo, seconds);
    if (!torpedo->propeller) return;
    Matrix& local = localOf(torpedo->propeller.get());
    local = torpedo->propellerSettled;
    const Vec3 axis = torpedo->propellerSettled.forward;
    const float angle = seconds * kPropellerTurns;
    local.forward = turnedAround(local.forward, axis, angle);              // forward and up go around the axis, right follows from them
    local.up = turnedAround(local.up, axis, angle);
    call(exe::fn::math::makeSquare, &local);
}

// ---- rockets
// Seconds to a place that far away: faster and faster up to the top speed, then evenly
float secondsToRange(const Bomb* rocket, float range) {
    const float speed = rocket->parent ? callVirtualFloat(rocket->parent.get(), 14) : lengthOf(rocket->flight.velocity);
    const ShotClass* cls = rocket->flight.cls.get();
    const float top = cls->topSpeed, gain = cls->acceleration;
    if (speed >= top) return range / speed;
    const float untilTop = (top * top - speed * speed) / (2.0f * gain);
    if (range > untilTop) return (top - speed) / gain + (range - untilTop) / top;
    const float head = speed / gain;                                      // as if it had started from rest, that much earlier
    return std::sqrt(2.0f * (range + speed * head * 0.5f) / gain) - head;
}
struct Homing { Watcher target; Vec3 place; float seconds; };
FIELD_AT(Homing, place, 0x18);
void setHomingTarget(Homing* homing, Entity* target, const Vec3* place, float seconds) {
    constexpr s32 kUnitKind = kinds::kUnit;
    if (target && target->isKindOf(kUnitKind)) {
        watch(&homing->target, target);
        homing->place = *place;
        homing->seconds = seconds;
    } else {
        watch(&homing->target, nullptr);
        homing->place = global<Vec3>(exe::var::nowhere);
        homing->seconds = 0.0f;
    }
}

// ---- how far a shot gets: worked out once, when its class is loaded
s32 deriveRange(ShotClass* cls) {
    if (cls->rangeIsKnown) return 1;
    cls->rangeIsKnown = 1;
    const s32 kind = cls->kind;
    constexpr float kMediumShellDamage = 75.0f, kHeavyShellDamage = 150.0f;   // the larger of least damage and least armour damage
    constexpr float kDepthChargeRange = 240.0f, kOtherRange = ::game::ai::ranges::fightMetres;  // metres
    if (kind >= kArtilleryShell && kind <= kHeavyShell) {                 // shells: the game throws them at 45 degrees so that they get exactly that far;
        const flat_fire::Derived d = flat_fire::shellFlight(cls->speed, cls->givenRange, scale_fire::settings().flat);   // ours [scale_fire] flat=1: real V0, low arc
        cls->range = d.range;
        cls->timeScale = d.timeScale;
        cls->speed = d.speed;
    } else if (kind == kMachineGunShot || kind == kMachineGunShotAgainstShips || kind == kMachineGunShotAgainstPlanes || kind == kFlakShot) {
        if (cls->givenRange > 0.0f) cls->seconds = cls->givenRange / cls->speed;
        cls->range = cls->seconds * cls->speed;
    } else if (kind == kMissileShot && cls->givenRange > 0.0f) cls->range = cls->givenRange;                  // ours: its Range (Harpoon 18 km)
    else cls->range = kind == kDepthChargeShot ? kDepthChargeRange : kOtherRange;

    if (kind == kMachineGunShot) cls->kind = cls->name && std::strstr(cls->name.get(), "AA") ? kMachineGunShotAgainstPlanes : kMachineGunShotAgainstShips;                                              // machine guns: 3 = against aircraft, by the name
    if (kind == kArtilleryShell) {                                                      // shells: light, medium, heavy, by what they do
        const float damage = std::max(cls->damageMin, cls->armourMin);
        cls->kind = damage < kMediumShellDamage ? kLightShell : damage < kHeavyShellDamage ? kMediumShell : kHeavyShell;
    }
    return 1;
}
s32 deriveTorpedoRange(ShotClass* cls) {
    deriveRange(cls);
    cls->range = cls->swimSpeed * cls->seconds * 0.6f;                    // less than it could swim, to be sure
    cls->entrySpeed = std::sqrt(2.0f * cls->valueE0 * kGravity);
    return cls->entrySpeed > 0.0f;
}
s32 isShorterThan(const Vec3* v, float most) { return std::fabs(v->x) < most && std::fabs(v->y) < most && std::fabs(v->z) < most; }

x32::Rep rows[] = {
    {0x6E0B40, "weapon_flight", "setVisible", GAME_MEMBER(setVisible)},
    {0x6E0CD0, "weapon_flight", "trailEnd", GAME_MEMBER(trailEnd)},
    {0x6E1010, "weapon_flight", "settleBomb", GAME_MEMBER(settleBomb)},
    {0x6E1060, "weapon_flight", "showBomb", GAME_MEMBER(showBomb)},
    {0x6E1510, "weapon_flight", "fall", GAME_MEMBER(fall)},
    {0x6E16D0, "weapon_flight", "launch", GAME_MEMBER(launch)},
    {0x6E1CD0, "weapon_flight", "startMotor", GAME_MEMBER(startMotor)},
    {0x6E2220, "weapon_flight", "placeBomb", GAME_MEMBER(placeBomb)},
    {0x6E2490, "weapon_flight", "flightSpeed", GAME_MEMBER(flightSpeed)},
    {0x6E2890, "weapon_flight", "bombSpeed", GAME_MEMBER(bombSpeed)},
    {0x6E6410, "weapon_flight", "leaveWater", GAME_MEMBER(leaveWater)},
    {0x6E65F0, "weapon_flight", "slowDown", GAME_MEMBER(slowDown)},
    {0x6E6750, "weapon_flight", "showBullet", GAME_MEMBER(showBullet)},
    {0x6E6900, "weapon_flight", "ageOwner", GAME_MEMBER(ageOwner)},
    {0x6E7670, "weapon_flight", "placeFallingBullet", GAME_MEMBER(placeFallingBullet)},
    {0x6E7760, "weapon_flight", "placeStraightBullet", GAME_MEMBER(placeStraightBullet)},
    {0x6E7CD0, "weapon_flight", "bulletSpeed", GAME_MEMBER(bulletSpeed)},
    {0x6E7D50, "weapon_flight", "settleBullet", GAME_MEMBER(settleBullet)},
    {0x6E9890, "weapon_flight", "deriveRange", GAME_MEMBER(deriveRange)},
    {0x809E10, "weapon_flight", "secondsToRange", GAME_MEMBER(secondsToRange)},
    {0x80AA20, "weapon_flight", "setHomingTarget", GAME_MEMBER(setHomingTarget)},
    {0x855A90, "weapon_flight", "deriveTorpedoRange", GAME_MEMBER(deriveTorpedoRange)},
    {0x855B00, "weapon_flight", "settleTorpedo", GAME_MEMBER(settleTorpedo)},
    {0x855B30, "weapon_flight", "placeTorpedo", GAME_MEMBER(placeTorpedo)},
    {0x855C20, "weapon_flight", "isShorterThan", GAME_MEMBER(isShorterThan)},
};
extern "C" const x32::Fn k3a_006E0B40 = GAME_MEMBER(setVisible); extern "C" void k3_006E0B40(x32::Cpu& c) { k3a_006E0B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E0CD0 = GAME_MEMBER(trailEnd); extern "C" void k3_006E0CD0(x32::Cpu& c) { k3a_006E0CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E1010 = GAME_MEMBER(settleBomb); extern "C" void k3_006E1010(x32::Cpu& c) { k3a_006E1010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E1CD0 = GAME_MEMBER(startMotor); extern "C" void k3_006E1CD0(x32::Cpu& c) { k3a_006E1CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E2220 = GAME_MEMBER(placeBomb); extern "C" void k3_006E2220(x32::Cpu& c) { k3a_006E2220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E6410 = GAME_MEMBER(leaveWater); extern "C" void k3_006E6410(x32::Cpu& c) { k3a_006E6410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E6900 = GAME_MEMBER(ageOwner); extern "C" void k3_006E6900(x32::Cpu& c) { k3a_006E6900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00809E10 = GAME_MEMBER(secondsToRange); extern "C" void k3_00809E10(x32::Cpu& c) { k3a_00809E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080AA20 = GAME_MEMBER(setHomingTarget); extern "C" void k3_0080AA20(x32::Cpu& c) { k3a_0080AA20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E2890 = GAME_MEMBER(bombSpeed); extern "C" void k3_006E2890(x32::Cpu& c) { k3a_006E2890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E7CD0 = GAME_MEMBER(bulletSpeed); extern "C" void k3_006E7CD0(x32::Cpu& c) { k3a_006E7CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00855C20 = GAME_MEMBER(isShorterThan); extern "C" void k3_00855C20(x32::Cpu& c) { k3a_00855C20(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::shots
// ours ([shell_trails] enabled=1, ../shell_trails.h): the trail of a tracer round by its kind and calibre. The game's bullet_update_effects
// (6E7250, src/game/weapons/weapon/src/weapon_proj.h) asks once, when the round has a tracer and no trail yet: 0 = the class's own trail
// (TravelEfx / TravelEfx2 as before), 1 = no trail (culled or over the budget; the round clears its tracer flag and is not asked again),
// else an Effects description with one user that the caller takes over (what the game's copy of the class field gives it).
namespace weapons::shots {
namespace {
void logTrails(const shell_trails::Settings& s, float now) {
    shell_trails::State& st = shell_trails::state();
    if (s.logSeconds <= 0.0f || (now >= st.lastLog && now - st.lastLog < s.logSeconds)) return;
    st.lastLog = now;
    bool far = true;
    ultra::Log("shell trails: t %.0f shells live %d (far %d) started %llu/%llu refused %llu/%llu/%llu; AA live %d (far %d) started %llu/%llu refused %llu/%llu/%llu; "
               "culled %llu, stock asks %llu", now, shell_trails::liveIn(st.pools[0], now), shell_trails::liveIn(st.pools[0], now, &far),
               st.started[0][0], st.started[0][1], st.refused[0][1], st.refused[0][2], st.refused[0][3], shell_trails::liveIn(st.pools[1], now),
               shell_trails::liveIn(st.pools[1], now, &far), st.started[1][0], st.started[1][1], st.refused[1][1], st.refused[1][2], st.refused[1][3],
               st.culled, st.stock);
}
}  // namespace
u32 shellTrailKind(u32 flightAddress) {
    const shell_trails::Settings& s = shell_trails::settings();
    if (!s.enabled || flightAddress == 0) return 0;
    const Flight* flight = reinterpret_cast<const Flight*>(static_cast<uintptr_t>(flightAddress));
    const ShotClass* cls = flight->cls.get();
    shell_trails::Entry e;
    if (!cls || !shell_trails::entryOf(cls, &e)) return 0;
    Entity* const camera = reinterpret_cast<Entity*>(static_cast<weapon_cpp::Entity*>(static_cast<weapon_cpp::Game*>(owners::game<gui::Ptr32<weapon_cpp::Game>>())->camera));   // Game::camera +1ED4h
    Entity* const round = flight->entity.get();
    float metres = 0.0f;
    if (camera && round) {
        const Vec3 d = positionOf(camera) - positionOf(round);
        metres = std::sqrt(dot(d, d));
    }
    const float now = ::weapons::gameTime();
    const bool ownShip = flight->hasTrail != 0;                           // +5C: makeShot's "near the player's ship" (6E86BE), picks TravelEfx2
    const int row = shell_trails::take(s, e, metres, ownShip, now);
    {
        std::lock_guard g(shell_trails::state().lock);
        logTrails(s, now);
    }
    if (row == 0) return 1;
    Counted<Effect> kind{};
    ::effects::loadedEffect(&kind, row);
    if (!kind) {
        static std::atomic<int> told{0};
        if (told.fetch_add(1) < 8) ultra::Log("shell trails: Effects[%d] is not loaded in this mission (kept_effects.h): the game's trail", row);
        return 0;
    }
    const u32 description = kind.address;                                // its user goes to the caller
    kind.address = 0;
    return description;
}
}  // namespace weapons::shots
extern "C" game::u32 shell_trail_kind(game::u32 flightAddress) { return weapons::shots::shellTrailKind(flightAddress); }
namespace weapons::own {
bool deriveRange(void* shotClass) { return shots::deriveRange(static_cast<shots::ShotClass*>(shotClass)) != 0; }
void launchBomb(void* bomb, const void* message) { shots::launch(static_cast<shots::Bomb*>(bomb), static_cast<const shots::LaunchMessage*>(message)); }
void showBomb(void* bomb, bool visible) { shots::setVisible(static_cast<shots::Bomb*>(bomb), visible); }
}  // namespace weapons::own
