// gun_state.cpp - the state of one gun: its barrels, its kind, the order for its next shot, what happens when it fails or comes back.
#include "../own_functions.h"
#include "guns_types.h"
#include "../aa/aa_settings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::guns {
namespace {
// ---- barrels
s32 readiestBarrel(const Gun* gun) {
    s32 best = 0;
    for (s32 i = 1; i < gun->barrelCount; ++i) if (gun->reloadLeft.get()[i] < gun->reloadLeft.get()[best]) best = i;
    return best;
}
s32 barrelsReadyWithin(const Gun* gun, float seconds) {
    s32 ready = 0;
    for (s32 i = 0; i < gun->barrelCount; ++i) ready += gun->reloadLeft.get()[i] <= seconds;
    return ready;
}
s32 nextReadyBarrel(const Gun* gun, s32 from) {                           // from itself when none is ready
    if (from < 0) return from;                                            // the game read in front of the barrels
    for (s32 i = 0; i < gun->barrelCount; ++i) {
        const s32 barrel = (from + i) % gun->barrelCount;
        if (gun->reloadLeft.get()[barrel] <= 0.0f) return barrel;
    }
    return from;
}
float shortestReload(const Gun* gun) {
    float shortest = 3600.0f;
    for (s32 i = 0; i < gun->barrelCount; ++i) {
        const float left = gun->reloadLeft.get()[i];
        if (!(left > shortest)) shortest = left;                          // equal or unordered takes the new value
    }
    return shortest;
}
bool hasAmmunitionLoaded(const Gun* gun) {
    for (s32 i = 0; i < gun->barrelCount; ++i) if (gun->reloadLeft.get()[i] < kNever) return true;
    return false;
}
s32 muzzlesGiven(const GunClass* cls) { return cls->muzzles.size(); }
s32 muzzleCount(const GunClass* cls) { const s32 n = cls->muzzles.size(); return n == 0 ? 1 : n; }                                                 // none given: one in the middle

// ---- kinds
s32 isArtillery(const Gun* gun) {
    const s32 c = gun->cls->category;
    return c == kLightArtillery || c == kMediumArtillery || c == kHeavyArtillery || c == kDualPurpose;
}
s32 isAntiAir(const Gun* gun) {
    const s32 c = gun->cls->category;
    if (aafire::isCiwsAt(gun)) return 0;                       // ours ([aa] ciws): a CIWS is in no group of the player's (gunners.h ciwsStep)
    return c == kMachineGun || c == kFlak || c == kDualPurpose;
}
}  // namespace
// two switches of the class go to the model of the gun and all its parts
void applyNodeFlags(Gun* gun) {
    Node* root = gun->yawNode.get();
    if (!root) return;
    const auto apply = [root](u32 flag, bool on) {
        root->flags = on ? root->flags | flag : root->flags & ~flag;
        for (Node* part = root->firstChild.get(); part; part = part->next.get()) call(on ? exe::fn::node::setFlags : exe::fn::node::clearFlags, part, {flag});
    };
    apply(4, gun->cls->nodeFlag4 != 0);
    apply(2, gun->cls->nodeFlag2 != 0);
}
namespace {

// ---- changes
void setShotOrder(Gun* gun, void* order) {                                // the gun owns it
    if (!order) return;
    if (gun->shotOrder) callVirtual(gun->shotOrder.get(), 0, {1});
    setRef(gun->shotOrder, order);
}
void releaseTrigger(Gun* gun) {                                           // the player leaves the gun
    callVirtual(gun, exe::slot::gun::letGo / 4, {0, 8});
    callVirtual(gun, exe::slot::gun::trigger / 4, {0});
    call(exe::fn::gun::forgetTarget, gun);
}
void stopFiringEffects(Gun* gun) {
    if (Effect* effect = gun->steadyFire.get()) {
        call(exe::fn::pointEffect::stopAllParts, effect);
        effect->isEnding = 1;
        gun->steadyFire.set(nullptr);
    }
    if (gun->hasLoopedEffect) {
        call(exe::fn::gun::stopLoopedEffect, gun->ammunition.get(), {gun});
        gun->hasLoopedEffect = 0;
    }
}
struct Failure { u8 unknown00[0x10]; };
void takeFailure(Gun* gun, const void* message) {
    constexpr s32 kDestroyed = 104;
    if (callVirtual<bool>(message, 3, {kDestroyed})) {
        gun->isDestroyed = 1;
        s32 worst = 0;                                                    // the last of the list = nothing works any more
        if (gun->failures) worst = std::max(reinterpret_cast<const Vector<Failure>*>(gun->failures.get() + 0x168)->size() - 1, 0);
        callVirtual(gun, exe::slot::gun::tellDestroyed / 4, {worst});
    }
    if (gun->isOperational()) return;
    stopFiringEffects(gun);
    rebuildGunLists(gun->unit.get());
}
void startWorking(Gun* gun) {
    call(exe::fn::device::isActive, gun);
    Unit* unit = gun->unit.get();
    if (!unit) return;
    if (unit->isDead || unit->isDying) call(exe::fn::unit::removeGun, unit, {gun});
    else rebuildGunLists(unit);
}
// planes ask their list of neighbours for a target
void* findTarget(const Unit* unit, float a, float b, float c, float d, float e, u32 f, float g) {
    return unit->neighbours ? call<void*>(exe::fn::plane::findTarget, unit->neighbours.get(), {a, b, c, d, e, f, g}) : nullptr;
}

x32::Rep rows[] = {
    {0x5459B0, "weapon_gun_state", "isArtillery", GAME_MEMBER(isArtillery)},
    {0x6FDD70, "weapon_gun_state", "muzzlesGiven", GAME_MEMBER(muzzlesGiven)},
    {0x727C30, "weapon_gun_state", "readiestBarrel", GAME_MEMBER(readiestBarrel)},
    {0x727D70, "weapon_gun_state", "barrelsReadyWithin", GAME_MEMBER(barrelsReadyWithin)},
    {0x728A90, "weapon_gun_state", "isAntiAir", GAME_MEMBER(isAntiAir)},
    {0x729700, "weapon_gun_state", "applyNodeFlags", GAME_MEMBER(applyNodeFlags)},
    {0x7298D0, "weapon_gun_state", "nextReadyBarrel", GAME_MEMBER(nextReadyBarrel)},
    {0x729920, "weapon_gun_state", "shortestReload", GAME_MEMBER(shortestReload)},
    {0x729A40, "weapon_gun_state", "hasAmmunitionLoaded", GAME_MEMBER(hasAmmunitionLoaded)},
    {0x729F70, "weapon_gun_state", "releaseTrigger", GAME_MEMBER(releaseTrigger)},
    {0x729FA0, "weapon_gun_state", "startWorking", GAME_MEMBER(startWorking)},
    {0x72AB80, "weapon_gun_state", "muzzleCount", GAME_MEMBER(muzzleCount)},
    {0x72AC20, "weapon_gun_state", "setShotOrder", GAME_MEMBER(setShotOrder)},
    {0x72B4C0, "weapon_gun_state", "stopFiringEffects", GAME_MEMBER(stopFiringEffects)},
    {0x72B5A0, "weapon_gun_state", "takeFailure", GAME_MEMBER(takeFailure)},
    {0x7B96F0, "weapon_gun_state", "findTarget", GAME_MEMBER(findTarget)},
};
extern "C" const x32::Fn k3a_00729700 = GAME_MEMBER(applyNodeFlags); extern "C" void k3_00729700(x32::Cpu& c) { k3a_00729700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00729F70 = GAME_MEMBER(releaseTrigger); extern "C" void k3_00729F70(x32::Cpu& c) { k3a_00729F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072AC20 = GAME_MEMBER(setShotOrder); extern "C" void k3_0072AC20(x32::Cpu& c) { k3a_0072AC20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B96F0 = GAME_MEMBER(findTarget); extern "C" void k3_007B96F0(x32::Cpu& c) { k3a_007B96F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005459B0 = GAME_MEMBER(isArtillery); extern "C" void k3_005459B0(x32::Cpu& c) { k3a_005459B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00727C30 = GAME_MEMBER(readiestBarrel); extern "C" void k3_00727C30(x32::Cpu& c) { k3a_00727C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00727D70 = GAME_MEMBER(barrelsReadyWithin); extern "C" void k3_00727D70(x32::Cpu& c) { k3a_00727D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00728A90 = GAME_MEMBER(isAntiAir); extern "C" void k3_00728A90(x32::Cpu& c) { k3a_00728A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00729920 = GAME_MEMBER(shortestReload); extern "C" void k3_00729920(x32::Cpu& c) { k3a_00729920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00729A40 = GAME_MEMBER(hasAmmunitionLoaded); extern "C" void k3_00729A40(x32::Cpu& c) { k3a_00729A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072AB80 = GAME_MEMBER(muzzleCount); extern "C" void k3_0072AB80(x32::Cpu& c) { k3a_0072AB80(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::guns
