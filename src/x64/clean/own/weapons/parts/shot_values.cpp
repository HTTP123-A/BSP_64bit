// shot_values.cpp - small questions to shots, guns and racks: speed, damage, kind, what is shown, what the trigger does.
#include "../racks/racks_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../../shared/strings.h"

namespace weapons::parts {
using namespace weapons::racks;
using game::String; using game::u16;
namespace calls {
using namespace weapons::racks::calls;
}  // namespace calls
namespace {
template <class T> T& at(void* object, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset); }
template <class T> const T& at(const void* object, u32 offset) { return *reinterpret_cast<const T*>(static_cast<const u8*>(object) + offset); }

// ---- the part of a shot that flies
float damageRoll(const ShotClass* cls) { return callFloat(exe::fn::random::between, 1, {cls->damageMin, cls->damageMax}); }
float rollOf(const Flight* shot) { return damageRoll(shot->cls.get()); }
float splashOf(const Flight* shot) { return shot->cls->splash; }
float secondSplashOf(const Flight* shot) { return at<float>(shot->cls.get(), 0xC0); }                                   // ? radius and damage at its edge
float thirdSplashOf(const Flight* shot) { return at<float>(shot->cls.get(), 0xC4); }
u32 hasFlag(const Flight* shot) { return at<u8>(shot->cls.get(), 0x74); }                                               // ?
constexpr u32 kDamageFactor = 0xD0;
float damageFactor(const Flight* shot) { return at<float>(shot, kDamageFactor); }
void setDamageFactor(Flight* shot, float factor) { at<float>(shot, kDamageFactor) = factor; }
Vec3* velocityOf(const Flight* shot, Vec3* out) { *out = shot->velocity; return out; }
const Vec3* startAt(Flight* shot, const Vec3* place) { shot->settledPlace = shot->placeBefore = *place; return place; }

// ---- bullets, bombs, torpedoes: the thing in the world around that part
struct Bullet : Entity { u8 unknown150[0x20]; Flight flight; void* step() { return reinterpret_cast<u8*>(this) + 0x244; } };
struct Bomb : Entity {
    u8 unknown150[0x310 - 0x150];
    Flight flight;
    u8 step[0x458 - 0x3E4];
    u8 isWatched, isVisible, unknown45A[10];                              // ?
    Ref<u8> model;                                                        // at 0xC the node
};
FIELD_AT(Bullet, flight, 0x170); FIELD_AT(Bomb, flight, 0x310); FIELD_AT(Bomb, step, 0x3E4); FIELD_AT(Bomb, isWatched, 0x458); FIELD_AT(Bomb, model, 0x464);
float bulletRoll(const Bullet* bullet) { return rollOf(&bullet->flight); }
Vec3* bulletVelocity(const Bullet* bullet, Vec3* out) { return velocityOf(&bullet->flight, out); }
void* bulletStep(Bullet* bullet) { return bullet ? bullet->step() : nullptr; }
float bombRoll(const Bomb* bomb) { return rollOf(&bomb->flight); }
float bombFactor(const Bomb* bomb) { return damageFactor(&bomb->flight); }
Vec3* bombVelocity(const Bomb* bomb, Vec3* out) { return velocityOf(&bomb->flight, out); }
void* bombStep(Bomb* bomb) { return bomb ? bomb->step : nullptr; }
u32 isWatched(const Bomb* bomb) { return bomb->isWatched; }
u32 chargeFlag(const Bomb* bomb) { return at<u8>(bomb, 0x148); }          // ?
void show(const Bomb* bomb, float howMuch) {
    if (bomb->model) call(exe::fn::node::setVisibility, at<Ref<Node>>(bomb->model.get(), 0xC), {howMuch, 0});
}
void showIfVisible(const Bomb* bomb, float) { show(bomb, bomb->isVisible ? 1.0f : 0.0f); }
void hide(const Bomb* bomb, float) { show(bomb, 0.0f); }
void showAlways(const Bomb* bomb, float) { show(bomb, 1.0f); }
u32 hitAgain(const void* charge, u32 what) { return callVirtual(charge, 101, {what}); }

void rocketLeaves(Bomb* rocket, const Entity* plane, u32) {               // starts with the speed of the plane
    Vec3 room;
    rocket->flight.velocity = *callVirtual<const Vec3*>(plane, 13, {&room});
}
void bombLeaves(Bomb* bomb, Entity* carrier, Matrix* start) {             // a fast plane throws it down a little, and it points where it flies
    constexpr s32 kPlaneKind = kinds::kPlane;
    constexpr float kSlow = 1.38888896f;
    Vec3 room;
    const bool isFastPlane = carrier->isKindOf(kPlaneKind) && callVirtualFloat(carrier, 14) > kSlow;
    Vec3 velocity = *callVirtual<const Vec3*>(carrier, 13, {&room});
    if (isFastPlane) {
        velocity.y -= global<float>(exe::var::releaseSpeed);
        start->forward = velocity;
        call(exe::fn::math::makeSquare, start);
    }
    bomb->flight.velocity = velocity;
}

// ---- classes of shots
float torpedoReach(const ShotClass* cls) { return cls->swimSpeed * 1.5f; } // ?
const char* shotKindName(s32 kind) {                                      // the game's table, then ours (missile_kind.h)
    using game::limits::kShotKindsOfGame;
    if (kind >= kShotKindsOfGame) return weapons::missile::kOwnShotKindNames[kind - kShotKindsOfGame];
    const Ref<const char> name = (&global<Ref<const char>>(exe::var::shotKindNames))[kind];
    return name ? name.get() : "";
}
s32 shotKindNamed(String& name) {                                         // 0: no such kind
    int kind = 0;
    while (kind < game::limits::kShotKindCount && game::compareNames(name.text(), shotKindName(kind)) != 0) ++kind;
    name.destroy();
    return kind < game::limits::kShotKindCount ? kind : 0;
}

// ---- triggers. Immediate = one shot now, also when nobody holds the trigger
constexpr u32 kShootsNow = 0x4D4, kMustShoot = 0x4D8;
u8& isHeld(Gun* gun) { return at<u8>(gun, 0x454); }
void holdTrigger(Gun* gun, u32 held) {
    call(exe::fn::gun::setTrigger, gun, {held});
    if (!isHeld(gun)) at<u8>(gun, kShootsNow) = 0;
}
void holdTriggerOfSingle(Gun* gun, u32 held) {                            // a gun that must shoot does not hear "let go"
    if ((held & 0xFF) != 0 || at<u8>(gun, kMustShoot) == 0) holdTrigger(gun, held);
}
void shootNow(Gun* gun) { at<u8>(gun, kShootsNow) = 1; }
u32 pullTrigger(const Gun* gun) { return callVirtual(gun, 122, {1}); }
bool isTorpedoTube(const Gun* gun) { return gun->cls->category == 5 || gun->cls->category == 6; }                       // ?
bool isDepthChargeGun(const Gun* gun) { return gun->cls->category == 8 || gun->cls->category == 9; }
s32 worthAShot(Gun* gun, u32 target) { return call<s32>(exe::fn::gun::worthAShot, &at<u8>(gun, 0x424), {target}); }

// where the gun really pointed when it last fired: for the crew of the next gun
struct RecentShot { u8 unknown00[0x78]; float values[6]; u8 isSet; };
void recentShot(const Gun* gun, RecentShot* out) {
    constexpr float kRecent = 0.25f;
    if (!out || !(global<float>(exe::var::clockA8) - at<float>(gun, 0x4A0) < kRecent)) return;
    std::copy_n(&at<float>(gun, 0x4A4), 6, out->values);
    out->isSet = 1;
}

// ---- the other computer says how a gun stands and whether it fires
struct AimMessage { u8 unknown00[0x20]; float yaw, pitch; u32 step; u8 fires, unknown2D[3]; float shotYaw, shotPitch; u16 barrel; u8 mode, unknown3B; float burstSeconds; };
FIELD_AT(AimMessage, barrel, 0x38); FIELD_AT(AimMessage, burstSeconds, 0x3C);
constexpr s32 kDualPurposeCategory = 6;
struct ShellOrder { u32 table; float burstSeconds; };
void selectSecondMode(Gun* gun, u32 quietly) { if (gun->cls->category == kDualPurposeCategory) call(exe::fn::gun::selectMode, gun, {1, quietly}); }
void applyAimMessage(Gun* gun, const AimMessage* message) {
    at<u32>(gun, 0x4D0) = message->step;
    call(exe::fn::turningGun::setAngles, gun, {message->yaw, message->pitch, message->yaw, message->pitch});
    if (message->mode == 0) call(exe::fn::gun::selectMode, gun, {0, 1});
    else {
        selectSecondMode(gun, 1);
        auto* order = static_cast<ShellOrder*>(game::allocate(sizeof(ShellOrder)));
        *order = {exe::vtable::FlakOrder, message->burstSeconds};
        if (gun->shotOrder) callVirtual(gun->shotOrder.get(), 0, {1});
        setRef(gun->shotOrder, static_cast<void*>(order));
    }
    if (message->fires) callVirtual(gun, 118, {1, message->shotYaw, message->shotPitch});
    else callVirtual(gun, 118, {0, 0.0f, 0.0f});
    at<u16>(at<Ref<u8>>(gun, 0x3B4).get(), 4) = message->barrel;          // ?
}

#define ROW(ADDRESS, NAME, F) {ADDRESS, "weapon_values", NAME, GAME_MEMBER(F)}
x32::Rep rows[] = {
    ROW(0x6E24E0, "rollOf", rollOf), ROW(0x6E2510, "splashOf", splashOf), ROW(0x6E2520, "secondSplashOf", secondSplashOf), ROW(0x6E2530, "thirdSplashOf", thirdSplashOf),
    ROW(0x6E2580, "hasFlag", hasFlag), ROW(0x6E2540, "damageFactor", damageFactor), ROW(0x6E2550, "setDamageFactor", setDamageFactor), ROW(0x6E2470, "velocityOf", velocityOf),
    ROW(0x6E05F0, "startAt", startAt), ROW(0x6E7C60, "bulletRoll", bulletRoll), ROW(0x6E7CA0, "bulletVelocity", bulletVelocity), ROW(0x6E7C30, "bulletStep", bulletStep),
    ROW(0x6E2820, "bombRoll", bombRoll), ROW(0x6E2850, "bombFactor", bombFactor), ROW(0x6E2860, "bombVelocity", bombVelocity), ROW(0x6E27D0, "bombStep", bombStep),
    ROW(0x8561C0, "isWatched", isWatched), ROW(0x6E2910, "chargeFlag", chargeFlag), ROW(0x6E0B80, "showIfVisible", showIfVisible), ROW(0x6E0BC0, "hide", hide), ROW(0x855B90, "showAlways", showAlways),
    ROW(0x6FC9D0, "hitAgain", hitAgain), ROW(0x809F50, "rocketLeaves", rocketLeaves), ROW(0x6E0A70, "bombLeaves", bombLeaves), ROW(0x6EA530, "torpedoReach", torpedoReach),
    {0x6E8250, "weapon_values", "shotKindNamed", GAME_STDCALL(shotKindNamed)},
    ROW(0x6FDC90, "holdTrigger", holdTrigger), ROW(0x6FDCD0, "holdTriggerOfSingle", holdTriggerOfSingle), ROW(0x6FDF60, "shootNow", shootNow), ROW(0x6FDC50, "pullTrigger", pullTrigger),
    ROW(0x5459E0, "isTorpedoTube", isTorpedoTube), ROW(0x80F750, "isDepthChargeGun", isDepthChargeGun), ROW(0x730A20, "worthAShot", worthAShot), ROW(0x8598B0, "recentShot", recentShot),
    ROW(0x84C500, "selectSecondMode", selectSecondMode), ROW(0x84C6E0, "applyAimMessage", applyAimMessage),
};
extern "C" const x32::Fn k3a_005459E0 = (GAME_MEMBER(isTorpedoTube)); extern "C" void k3_005459E0(x32::Cpu& c) { k3a_005459E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E05F0 = (GAME_MEMBER(startAt)); extern "C" void k3_006E05F0(x32::Cpu& c) { k3a_006E05F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E2820 = (GAME_MEMBER(bombRoll)); extern "C" void k3_006E2820(x32::Cpu& c) { k3a_006E2820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084C500 = (GAME_MEMBER(selectSecondMode)); extern "C" void k3_0084C500(x32::Cpu& c) { k3a_0084C500(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::parts
extern "C" const x32::Fn k3a_006E2850 = &x32::FnT<decltype(&::weapons::parts::bombFactor)>::adapt<x32::CC_THISCALL, &::weapons::parts::bombFactor>; extern "C" void k3_006E2850(x32::Cpu& c) { k3a_006E2850(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_006E2860 = &x32::FnT<decltype(&::weapons::parts::bombVelocity)>::adapt<x32::CC_THISCALL, &::weapons::parts::bombVelocity>; extern "C" void k3_006E2860(x32::Cpu& c) { k3a_006E2860(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_006E7C60 = &x32::FnT<decltype(&::weapons::parts::bulletRoll)>::adapt<x32::CC_THISCALL, &::weapons::parts::bulletRoll>; extern "C" void k3_006E7C60(x32::Cpu& c) { k3a_006E7C60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_006E7CA0 = &x32::FnT<decltype(&::weapons::parts::bulletVelocity)>::adapt<x32::CC_THISCALL, &::weapons::parts::bulletVelocity>; extern "C" void k3_006E7CA0(x32::Cpu& c) { k3a_006E7CA0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0080F750 = &x32::FnT<decltype(&::weapons::parts::isDepthChargeGun)>::adapt<x32::CC_THISCALL, &::weapons::parts::isDepthChargeGun>; extern "C" void k3_0080F750(x32::Cpu& c) { k3a_0080F750(c); }   // K3 direct target (batch 6: adapter of this module)
