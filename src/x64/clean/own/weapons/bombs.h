// bombs.h - everything that is dropped: bombs, rockets, depth charges, and torpedoes once they are in the water.
#pragma once
#include "../shared/owners.h"
#include "shells.h"
#include "sectors.h"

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
inline void __fastcall spareOwner(Shot* shot, Edx, float dt) {               // for a moment a shot does not hit who fired it
    shot->spareOwner -= dt;
    if (shot->spareOwner < 0.0f && shot->owner.object != nullptr) watchEnds(shot->owner.object, &shot->owner);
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
inline void __fastcall torpedoStep(Torpedo* torpedo, Edx, float dt) {
    torpedo->swimTime += dt;
    if (torpedo->heading == kNoHeading) { refresh(torpedo); torpedo->heading = anglesOf(torpedo->world.forward).yaw; }
    Axes axes = torpedo->local.axes();
    axes.forward.y -= axes.forward.y * 3.0f * dt;                            // comes back to level
    squareToForward(axes);
    torpedo->local.setAxes(axes);
    weapon_cpp::steer(torpedo, dt);
    torpedo->shot.velocity = swim(torpedo, torpedo->shot.velocity, torpedo->local.forward, dt);
}
}  // namespace weapon_cpp::bombs
