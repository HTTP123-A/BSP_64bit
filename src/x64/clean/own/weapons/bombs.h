// bombs.h - everything that is dropped: bombs, rockets, depth charges, and torpedoes once they are in the water.
#pragma once
#include "../shared/owners.h"
#include "shells.h"
#include "sectors.h"
#include "under_keel.h"
#include "../shared/exe_fields.h"

namespace weapon_cpp::bombs {
using shells::testStep;

// ---- bombs in the air: they fall, and their nose follows the flight slowly
inline void __fastcall fall(Bomb* bomb, Edx, float dt) {
    Vec3& velocity = bomb->shot.velocity;
    if (bomb->shot.cls->weightless == 0) velocity = velocity + (bomb->shot.push - Vec3{0, kGravity, 0}) * dt;
    Axes axes = bomb->local.axes();
    axes.forward.y = axes.forward.y * 0.9f + unitOf(velocity).y * 0.1f;
    squareToForward(axes);
    bomb->local.setAxes(axes);
}
inline Bomb* bombOf(uint32_t* tickPart) { return reinterpret_cast<Bomb*>(reinterpret_cast<uint8_t*>(tickPart) - offsetof(Bomb, tickPart)); }
inline void __fastcall bombStep(uint32_t* tickPart, Edx, float seconds) {
    Bomb* const bomb = bombOf(tickPart);
    Shot& shot = bomb->shot;
    if (bomb->held < 0.0f) { bomb->held += seconds; return; }
    if (bomb->released == 0) return;
    const ShotClass* const cls = shot.cls;
    const float dt = cls->timeFactor * seconds;
    if (isInWater(&shot)) waterStep(bomb, dt); else fallStep(bomb, dt);
    const bool decides = !isGuest();
    if (bomb->inWorld != 0) {
        if (bomb->untilLive >= 0.0f) bomb->untilLive -= dt;
        else testStep(decides, decides, &shot, bomb);
    }
    if (decides) {
        shot.age += dt;
        if (shot.age > cls->lifeTime) {
            if (cls->endEffect != nullptr) { refresh(bomb); endEffect(&shot.cls->endEffect, &bomb->world.place, &bomb->world.forward); }
            runsOut(bomb);
            return;
        }
    }
    weapon_cpp::spareOwner(&shot, dt);
}

// ---- torpedoes
constexpr float kNoHeading = 10000.0f;
// follows the nearest submarine its side knows of from now on
inline void searchTarget(Torpedo* torpedo) {
    if (torpedo->shot.launcher == nullptr) return;
    if (torpedo->target.object != nullptr) watchEnds(torpedo->target.object, &torpedo->target);
    const Vec3 here = positionOf(torpedo);
    Actor* best = nullptr;
    float best2 = 0.0f;
    for (const SeenNode* n = knowledgeOf(torpedo->shot.launcher->side)->flying; n != nullptr; n = n->next) {
        Actor* const other = n->seen->unit;
        if (!isKind(other, kSubmarine)) continue;
        const float gap2 = length2(positionOf(other) - here);
        if (best == nullptr || gap2 < best2) { best = other; best2 = gap2; }
    }
    if (best != nullptr) watch(best, &torpedo->target);
}
inline float difficulty(const Ptr32<void>& list, Modifier which, const Entity* torpedo) {
    return modifiersOn() && list != nullptr ? modifierProduct(which, torpedo) : 1.0f;
}
// climbs or sinks to its depth, at most 5 m/s; follows the waves a little
inline float holdDepth(const Torpedo* torpedo, const Vec3& place, float climb, float dt) {
    const float push = torpedo->waveGain * waveHeight(place.x, place.z) - torpedo->depthGain * (place.y - torpedo->swimDepth);
    return held(climb + push * dt, -5.0f, 5.0f);
}
inline void __fastcall steer(Torpedo* torpedo, Edx, float dt) {
    const ShotClass* const cls = torpedo->shot.cls;
    Actor* target = nullptr;
    if (cls->homingYawRate > 0.0f) {
        if (dt >= torpedo->untilSearch) {
            torpedo->untilSearch += torpedo->searchPause - dt;
            searchTarget(torpedo);
        } else torpedo->untilSearch -= dt;
        target = static_cast<Actor*>(torpedo->target.object);
    }
    Axes axes = torpedo->local.axes();
    const Vec3 place = positionOf(torpedo);
    if (target != nullptr) {
        const Angles is = anglesOf(torpedo->world.forward);
        const Vec3 gap = positionOf(target) - place;
        const float length = rootOf(length2(gap));
        // Multiplying by zero preserves the signs used by atan2.
        const Angles wanted = anglesOf(gap * (length > 0.0f ? 1.0f / length : 0.0f));
        torpedo->heading = wanted.yaw;
        if (cls->homingPitchRate > 0.0f && isKind(target, kSubmarine) && !isAtTorpedoDepth(target)) {                  // it may leave its depth
            const float mostPitch = cls->homingPitchRate * dt, mostYaw = cls->homingYawRate * dt;
            turnBody(axes, axes.right, held(turnBetween(wanted.pitch, is.pitch), -mostPitch, mostPitch));
            turnBody(axes, axes.up, held(-wrappedByTurns(is.yaw - wanted.yaw), -mostYaw, mostYaw));
            torpedo->local.setAxes(axes);
            return;
        }
        turnBody(axes, axes.right, is.pitch);                                // back to level
    }
    torpedo->shot.velocity.y = holdDepth(torpedo, place, torpedo->shot.velocity.y, dt);
    // Limit the rate first, then turn for this step.
    refresh(torpedo);
    const float yaw = arcTangent(torpedo->world.forward.x, torpedo->world.forward.z);
    float rate = -wrapped(yaw - torpedo->heading);
    const float scale = difficulty(static_cast<Modifiers*>(owners::modifiers<Ptr32<Modifiers>>())->torpedoTurn, kTorpedoTurnModifier, torpedo);
    const float most = static_cast<float>(double(cls->turnRate) * kPi / 180.0 * scale);
    if (rate > most) rate = most;
    if (rate < -most) rate = -most;
    turnBody(axes, axes.up, rate * dt);
    torpedo->local.setAxes(axes);
}
// the water brakes more across than along, the engine pushes forward
inline Vec3 swim(const Torpedo* torpedo, const Vec3& velocity, const Vec3& forward, float dt) {
    const Vec3 along = forward * dot(forward, velocity), across = velocity - along;
    const float thrust = torpedo->thrust * difficulty(static_cast<Modifiers*>(owners::modifiers<Ptr32<Modifiers>>())->torpedoSpeed, kTorpedoSpeedModifier, torpedo);
    return along * (1.0f - torpedo->brakeAlong * dt) + across * (1.0f - torpedo->brakeAcross * dt) + forward * (thrust * dt);
}
// [realism] torpedo_underkeel (under_keel.h): the smart torpedo of a post-war launcher goes down to keel depth when it closes on an enemy
// surface ship, so it meets the hull low under the middle (the hit place is the fuze point, ships/hits.cpp judges the burst). Submarines are
// left alone (the torpedo goes for them head on); a deeper depth of the Lua (own ship avoidance) is kept.
constexpr uint32_t kClassIdAt = offsetof(exe_fields::VehicleClass, number), kClassModelAt = offsetof(exe_fields::VehicleClass, model),
                   kModelBoxLowYAt = offsetof(exe_fields::HullModel, boxLow.y), kClassLengthAt = offsetof(exe_fields::VehicleClass, length);
inline const uint8_t* classBytesOf(const Actor* a) {
    const UnitClass* const cls = static_cast<const Unit*>(a)->cls;
    return reinterpret_cast<const uint8_t*>(cls);
}
inline int32_t classIdOf(const Actor* a) {
    const uint8_t* const cls = classBytesOf(a);
    return cls ? *reinterpret_cast<const int32_t*>(cls + kClassIdAt) : 0;
}
inline void underKeelRun(Torpedo* torpedo) {
    const under_keel::Settings& set = under_keel::settings();
    if (!set.underKeel) return;
    Actor* const launcher = torpedo->shot.launcher;
    if (launcher == nullptr || !isKind(launcher, kShip)) return;
    const under_keel::Warhead w = under_keel::warheadOf(classIdOf(launcher));
    if (w == under_keel::kNoWarhead || set.warhead[w] <= 0.0) return;
    const Vec3 here = positionOf(torpedo);
    if (here.y > 0.0f) return;                                               // not in the water yet
    const int32_t side = torpedo->shot.shooterSide;
    for (const SeenNode* n = knowledgeOf(side)->all; n != nullptr; n = n->next) {
        Actor* const other = n->seen->unit;
        if (other == nullptr || other->dead != 0 || other->side == side) continue;
        const Vec3 there = positionOf(other);
        const float dx = there.x - here.x, dz = there.z - here.z, gap2 = dx * dx + dz * dz;
        if (gap2 > 1000.0f * 1000.0f || !isKind(other, kShip) || isKind(other, kSubmarine)) continue;   // the longest hull + reach is far below 1 km
        const uint8_t* const cls = classBytesOf(other);
        const uint8_t* const hull = cls ? ptr<const uint8_t>(*reinterpret_cast<const uint32_t*>(cls + kClassModelAt)) : nullptr;
        if (hull == nullptr) continue;
        const float reach = 0.5f * *reinterpret_cast<const float*>(cls + kClassLengthAt) + static_cast<float>(set.reach);
        if (gap2 > reach * reach) continue;
        const float keelY = there.y + *reinterpret_cast<const float*>(hull + kModelBoxLowYAt);
        if (!(keelY < -1.0f)) continue;
        torpedo->swimDepth = under_keel::runDepth(torpedo->swimDepth, keelY, under_keel::tuned());
        return;
    }
}
inline void __fastcall torpedoStep(Torpedo* torpedo, Edx, float dt) {
    torpedo->swimTime += dt;
    if (torpedo->heading == kNoHeading) { refresh(torpedo); torpedo->heading = anglesOf(torpedo->world.forward).yaw; }
    Axes axes = torpedo->local.axes();
    axes.forward.y -= axes.forward.y * 3.0f * dt;                            // comes back to level
    squareToForward(axes);
    torpedo->local.setAxes(axes);
    underKeelRun(torpedo);
    weapon_cpp::steer(torpedo, dt);
    torpedo->shot.velocity = swim(torpedo, torpedo->shot.velocity, torpedo->local.forward, dt);
}
}  // namespace weapon_cpp::bombs
