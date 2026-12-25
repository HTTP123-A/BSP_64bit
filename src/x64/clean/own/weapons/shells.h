// shells.h - bullets and shells in the air and in the water, and flak that bursts near planes.
#pragma once
#include "game_calls.h"
#include "aa/aa_settings.h"
#include "aa/aa_layers_shots.h"
#include "../menu/aids/aa_hooks.h"
namespace flak_splash { bool showBurst(uint32_t cls, const float* place); }   // own/fx/flak_splash.cpp

namespace weapon_cpp::shells {
// what one step of any shot ends with: did it hit something since the last step?
inline void testStep(bool decides, bool shows, Shot* shot, Entity* at) {
    const Vec3 here = positionOf(at);
    testHit(decides, shows, shot->lastPlace, here, shot, shot->owner.object, shot->cls, &shot->value58);
}

// ---- shells
inline Shell* shellOf(uint32_t* tickPart) { return reinterpret_cast<Shell*>(reinterpret_cast<uint8_t*>(tickPart) - offsetof(Shell, tickPart)); }
inline void __fastcall fall(Shell* shell, Edx, float dt) { if (shell->shot.cls->weightless == 0) shell->shot.velocity.y -= kGravity * dt; }
inline void __fastcall shellStep(uint32_t* tickPart, Edx, float seconds) {
    Shell* const shell = shellOf(tickPart);
    Shot& shot = shell->shot;
    const float dt = shot.cls->timeFactor * seconds;
    shot.age += dt;
    if (isInWater(&shot)) waterStep(shell, dt); else fallStep(shell, dt);
    Entity* const body = shot.body;
    if (body->inWorld != 0) testStep(!isGuest(), true, &shot, body);
    const ShotClass* const cls = shot.cls;
    if (shot.age > cls->lifeTime && shot.age > aa_layers::lifeOf(cls, positionOf(body).y)) runsOut(body);   // ours: [aa] layers
}

// ---- flak
constexpr float kNoPlane = 3.40282347e+38f;
struct Way { Vec3 from, direction; float length; };                          // of this step
inline bool isFlying(const Actor* e) { return e != nullptr && isKind(e, kUnit) && (isKind(e, kPlane) || isKind(e, kFlyingE) || isKind(e, kFlyingC)); }
// Arms the shell when it comes near a plane: it will burst where it meets the plane. Returns the squared distance to the nearest plane
inline float lookForPlanes(FlakShell* shell, const Way& way) {
    const Vec3 middle = (way.from + positionOf(shell)) * 0.5f;
    const float reach = way.length * 0.5f + shell->shot.cls->burstRadius * 2.0f, reach2 = smaller(300.0f * 300.0f, reach * reach);
    float nearest2 = kNoPlane;
    for (const SeenNode* n = knowledgeOf(shell->side)->flying; n != nullptr; n = n->next) {
        Actor* const other = n->seen->unit;
        if (!isFlying(other)) continue;
        const float gap2 = length2(positionOf(other) - middle);
        if (gap2 >= reach2 || gap2 >= nearest2) continue;
        nearest2 = gap2;
        shell->armed = 1;
        shell->victim = other;
        Vec3 meeting;
        float distance;
        leadTarget(&positionOf(shell), other, shell->shot.cls->speed, noVelocity(), &meeting, &distance);
        shell->fuse = larger(0.0f, shell->lateBy + dot(meeting - way.from, way.direction));
    }
    return nearest2;
}
inline bool burstsInThisStep(FlakShell* shell) {
    const Vec3 last = shell->shot.lastPlace, gone = positionOf(shell) - last;
    const float length = lengthOf(gone);
    const Way way{last, unitOf(gone), length};
    const float nearest2 = shell->armed == 0 ? lookForPlanes(shell, way) : kNoPlane;
    if (shell->armed != 0) {
        if (way.length < shell->fuse) shell->fuse -= way.length;
        else {
            shell->world.place = last + way.direction * shell->fuse;
            shell->worldIsFresh = 1;
            shell->inverseIsFresh = 0;
            return true;
        }
    }
    if (nearest2 >= 300.0f * 300.0f) return false;
    if (nearest2 <= shell->nearest2) { shell->nearest2 = nearest2; return false; }
    return nearest2 > 50.0f * 50.0f && randomBetween(0.0f, 100.0f) < 10.0f;  // the plane flies away again: some shells burst here
}
inline void drawOnWater(FlakShell* shell) {                                  // ?
    WaterTrace* const trace = shell->shot.trace;
    if (trace == nullptr) return;
    const Vec3 mark = worldOf(trace->node).place, here = positionOf(shell), way = here - mark;
    if (sizeOf(way.x) <= 0.001f && sizeOf(way.z) <= 0.001f) return;
    touchWater(trace, &shell->world.place);
    if (length2(way) <= 1e-4f) return;
    Axes axes = kUpright;
    axes.forward = way;
    squareToForward(axes);
    const Matrix place = matrixOf(axes, here);
    splash(trace, &place);
}
inline void __fastcall flakStep(uint32_t* tickPart, Edx, float seconds) {
    FlakShell* const shell = static_cast<FlakShell*>(shellOf(tickPart));
    const ShotClass* const cls = shell->shot.cls;
    // it flies like any shell. The step the game runs for all shells (another module's) ends one at the table's life: a shell with a ceiling of its own
    // (ours, [aa] layers) takes the step above, which knows how long it may fly
    if (aa_layers::ceilingOf(cls) > cls->range) shellStep(tickPart, {}, seconds);
    else weapon_cpp::shellStep(shell, seconds);
    if (shell->shot.age > cls->lifeTime && shell->shot.age > aa_layers::lifeOf(cls, positionOf(shell).y)) { shell->victim = nullptr; flakBursts(shell, false); return; }
    if (shell->shot.age > cls->armingTime && cls->timeFactor * seconds != 0.0f && burstsInThisStep(shell)) { flakBursts(shell, true); return; }
    testStep(!isGuest(), true, &shell->shot, shell);
    drawOnWater(shell);
}
inline void __fastcall burst(FlakShell* shell, Edx, bool) {
    const ShotClass* const cls = shell->shot.cls;
    refresh(shell);
    const Vec3* const place = &shell->world.place;
    const aafire::Settings& aa = aafire::settings();
    const float damage = randomBetween(cls->burstDamageMin, cls->burstDamageMax) * aa.damageHeavy * aa_layers::strengthOf(cls, shell->shot.age, place->y);   // ours: [aa] damage_heavy (1 = the game's), layers
    burstDamage(place, &cls->burstRadius, &damage, shell->shot.owner.object, shell);
    // ours ([aa] visuals, aa/aa_rules.h): one drawn puff per mount and salvo, at most puffs_per_s; the damage above is the same for every burst
    const bool drawn = !aa.visuals || aafire::takePuff(shell->shot.body != nullptr ? shell->shot.body->id : 0u, gameTime());
    aafire::count(aafire::state().bursts, aafire::kHeavy);
    if (drawn) aafire::count(aafire::state().burstsDrawn, aafire::kHeavy);
    if (drawn && ::aa_aids::hooks.burst) ::aa_aids::hooks.burst(&place->x);   // ours ([aa_aids] puff_percent): the renderer keeps it visible from afar
    // ours ([flak_splash] enabled=1, fx/flak_splash.h): the puff of FlakBursts[id] by calibre, LOD and the live-puff pool; a class without a row
    // keeps ExplAirEfx below
    if (drawn && ::flak_splash::showBurst(addressOf(cls), &place->x)) {
    } else if (cls->burstEffect != nullptr && drawn) {
        Effect* const effect = startEffect(cls->burstEffect, place);
        if (effect != nullptr) effect->startedHere = 1;
        letGo(effect);
    }
    if (shell->shot.trace != nullptr) touchWater(shell->shot.trace, place);
    remove(shell, 1);
}
}  // namespace weapon_cpp::shells
