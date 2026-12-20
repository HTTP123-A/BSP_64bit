// hits.cpp - a ship is hit: what the shell does to the hull, to the parts near it, fire and leaks, and what the others are told.
#include "../shared/owners.h"
#include "ship_calls.h"

namespace ships {
namespace {
constexpr s32 kHullPiece = 13;                                               // ? a part that can break off
constexpr Kind kDepthCharge{44};
constexpr float kBreaksFrom = 100.0f, kRollsFrom = 500.0f;                   // mass of the ship
template <class M> void sendMade(const Unit* unit, const M* message) { send(unit, *reinterpret_cast<const Message*>(message), kToAll); }

void hitPiece(Ship* ship, const Hit* hit, s32 section, float damage) {
    if (damage <= 0.0f || ship->shipClass->mass < kBreaksFrom) return;
    Vec3 push{};
    if (hit->shooter) {
        Vec3 room;
        push = *vcall<const Vec3*, exe::slot::entity::velocityOf>(hit->shooter.get(), &room);         // it goes the way of the shell
    }
    thiscall<void, ::game::exe::fn::ship::hitPiece>(ship->body.get(), section, &push, damage);
}
void showImpact(Ship* ship, const Hit* hit, float damage) {
    constexpr float kMost = 63.0f;                                           // six bits of the message
    if (ship->is(Kind::Submarine)) return;
    const s32 size = static_cast<s32>(std::clamp(damage / 10.0f, 0.0f, kMost));
    if (size <= 0) return;
    Vec3 local;
    thiscall<void*, ::game::exe::fn::ship::showImpact>(&hit->place, &local, thiscall<const void*, ::game::exe::fn::entity::inverseOf>(ship));
    u32 message[16];
    sendMade(ship, thiscall<const u32*, ::game::exe::fn::unitMessage::hullImpactEffectConstruct>(message, size, &local));
}
float byDifficulty(const Ship* ship, float damage) {                         // for the side of the player
    const Game* const game = owners::game<Ref<Game>>().get();
    const bool isAlone = game->sessionMode == 0;
    if (isAlone && ship->side != (&game->players[0])[game->localPlayer]->side) return damage;
    constexpr s32 kOfNetworkGames = 2;
    const auto* const factors = reinterpret_cast<const Ref<const float>*>(cdecl_<const u8*, ::game::exe::fn::score::settings>() + 0x20)->get();
    return factors[isAlone ? game->difficulty : kOfNetworkGames] * damage;
}
void rollFromTorpedo(Ship* ship, const Hit* hit) {                           // it heels over, away from the side that was hit
    if (!hit->shooter->is(Kind::Torpedo) || ship->shipClass->mass <= kRollsFrom || isGuest()) return;
    const float damage = thiscall<float, ::game::exe::fn::ship::rollFromTorpedo>(hit, 0.0f);
    Vec3 room;
    const Vec3 way = *vcall<const Vec3*, exe::slot::entity::velocityOf>(hit->shooter.get(), &room);
    const float length = std::sqrt(dot(way, way));
    const Vec3 forward = *reinterpret_cast<const Vec3*>(thiscall<const u8*, ::game::exe::fn::object::fieldAt8Accessor>(bodyOf(ship)->physics.get()) + 0x18);
    const float cross = forward.z * (way.x / length) - forward.x * (way.z / length);
    const float side = cross < 0.0f ? -1.0f : cross > 0.0f ? 1.0f : 0.0f;
    const float roll = side * settings().torpedoRoll * damage * std::pow(ship->shipClass->mass, 1.0f / settings().torpedoRollPower);
    u32 message[16];
    sendMade(ship, thiscall<const u32*, ::game::exe::fn::unitMessage::addHullTorqueConstruct>(message, forward.x * roll, forward.y * roll, forward.z * roll));
}
void burnOrLeak(Ship* ship, Hit* hit, const void* ammunition, float damage) {
    enum : s32 { kA = 0, kB = 1 };                                           // ? fire and water: B always, A by chance
    const auto tell = [ship](s32 which, float value) {
        u32 message[16];
        sendMade(ship, thiscall<const u32*, ::game::exe::fn::unitMessage::setFireOrWaterDamageConstruct>(message, which, value, 1));
    };
    hit->valueB = vcall<float, exe::slot::ammunition::valueB>(ammunition);
    tell(kB, hit->valueB);
    const float chance = damage > 0.0f ? vcall<float, exe::slot::ammunition::failureChance>(ammunition) : 0.0f;
    if (chance <= randomBetween(0.0f, 1.0f)) return;
    hit->valueA = vcall<float, exe::slot::ammunition::valueA>(ammunition);
    tell(kA, hit->valueA);
}
void hitHull(Ship* ship, Hit* hit) {
    const float armour = hit->place.y < 0.0f ? vcall<float, exe::slot::shipClass::underwaterArmour>(ship->shipClass.get()) : ship->armour;                // under water another one counts
    const float through = thiscall<float, ::game::exe::fn::ship::rollFromTorpedo>(hit, armour);
    if (hit->part == kHullPiece) hitPiece(ship, hit, hit->section, through);
    const float damage = byDifficulty(ship, through);
    ship->sinceHit = 0.0f;
    if (hit->shooter) {
        const void* const ammunition = vcall<const void*, exe::slot::entity::origin>(hit->shooter.get());
        rollFromTorpedo(ship, hit);
        if (ammunition) burnOrLeak(ship, hit, ammunition, damage);
    }
    if (damage > 0.0f) thiscall<void, ::game::exe::fn::shipSystems::rollComponentFailure>(&ship->repair, hit, damage);                         // something may fail
    if (ship == owners::playerObject<Ref<Unit>>().get())
        if (Unit* const attacker = thiscall<Unit*, ::game::exe::fn::ship::hitHull>(hit)) {
            constexpr u32 kShipScreen = 0x78, kHitMarks = 0x18C;
            auto* const screen = reinterpret_cast<const Ref<u8>*>(reinterpret_cast<const u8*>(owners::view<Ref<Hud>>().get()) + kShipScreen)->get();
            thiscall<void, ::game::exe::fn::hitMarks::add>(screen + kHitMarks, &attacker->place());
        }
    if (damage > 0.0f) showImpact(ship, hit, damage);
}
void hitParts(Ship* ship, const Hit* hit) {
    for (s32 i = 0; i < hit->partCount; ++i) {
        const SplashPart& part = hit->parts.get()[i];
        const float damage = thiscall<float, ::game::exe::fn::ship::hitParts>(hit, ship->armour, i);
        if (part.part == kHullPiece) hitPiece(ship, hit, part.section, damage);
        if (damage > 0.0f) showImpact(ship, hit, damage);
    }
}
void takeHit(Ship* ship, Hit* hit) {
    if (hit->shooter && hit->shooter->is(kDepthCharge) && !ship->is(Kind::Submarine)) return;
    if (hit->section != -1) hitHull(ship, hit);
    hitParts(ship, hit);
    thiscall<void, ::game::exe::fn::unitInstance::applyHitRecord>(ship, hit);                                     // the health
}

x32::Rep rows[] = {
    {0x826F10, "ship_hits", "takeHit", GAME_MEMBER(takeHit)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
