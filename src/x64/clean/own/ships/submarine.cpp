// submarine.cpp - depth levels of a submarine, what it can do at which depth, and its place in saved games.
#include "own/ships/unit_state.h"
#include "ship_calls.h"
#include "../hot_node.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
constexpr Kind kCatapult{37};
float heightOf(Submarine* s) { return s->place().y; }
void setDepthLevel(Submarine* s, s32 level) {
    level = std::clamp<s32>(level, kSurface, kDeepest);
    if (s->shipClass->shallowLimitA > 0.0f || s->shipClass->shallowLimitB > 0.0f) level = kPeriscopeDepth;                           // midget submarines ?
    if (s->depthLevel == level) return;
    s->depthLevel = level;
    sendToOthers(s, Note<s32>(162, ::game::exe::vtable::DepthLevelMessage, level));
}
struct DepthNote { union { FIELD(0x10, u8, kind); FIELD(0x20, s32, level); FIELD(0x20, u8, isUp); }; };
bool handleMessage(Submarine* s, const DepthNote* note) {
    constexpr u8 kOneStep = 161, kLevel = 162;
    if (note->kind == kLevel) thiscall<void, ::game::exe::fn::shipAi::setDepthLevel>(s, note->level);
    else if (note->kind != kOneStep) return handleShipMessage(s, note);
    else if (note->isUp ? s->depthLevel > kSurface : s->depthLevel < kDeepest) thiscall<void, ::game::exe::fn::shipAi::setDepthLevel>(s, s->depthLevel + (note->isUp ? -1 : 1));
    return true;
}
// the computer's attack
struct AttackPlan { u32 unknown00; Ref<u8> bot; };
void setDepthOfAttack(const AttackPlan* plan) {
    const auto& driver = *reinterpret_cast<const Ref<ShipDriver>*>(plan->bot.get() + 0xAB0);
    const auto& submarine = *reinterpret_cast<const Ref<Submarine>*>(plan->bot.get() + 0xAB4);
    thiscall<void, ::game::exe::fn::shipAi::setDepthLevel>(submarine.get(), driver->mayDiveDeep ? kDeepest : kDeep);
}

// ---- what it can do at this depth
float surfaceLimit(const Submarine* s) { return (s->depths[kSurface] + s->depths[kPeriscopeDepth]) / 3.0f; }
bool canSeeAndShoot(Submarine* s) { return heightOf(s) > s->depths[kPeriscopeDepth] - 3.0f; }
struct WeaponKind { u32 unknown00[2]; s32 type; };
bool canFire(Submarine* s, const WeaponKind* weapon) {                       // ? weapons of type 14 only below the water
    return weapon && weapon->type == 14 && s->depths[kPeriscopeDepth] + 2.0f > heightOf(s);
}
// how well others find it. part = the base class that sensors see
enum Visibility : s32 { kOnSurface = 1, kWithoutPeriscope = 2, kWithPeriscope = 3, kUnderWater = 4, kVeryDeep = 5 };
s32 visibilityOf(u8* part) {
    auto* const s = reinterpret_cast<Submarine*>(part - 0x1E4);
    const float height = heightOf(s);
    if (height > surfaceLimit(s)) return kOnSurface;
    if (s->depths[kPeriscopeDepth] - 5.0f <= height) return s->periscopeIsOut ? kWithPeriscope : kWithoutPeriscope;
    return 0.5f * (s->depths[kDeep] + s->depths[kDeepest]) > height ? kVeryDeep : kUnderWater;
}
u32 navigationLayerOf(const Submarine* s) { return s->shipClass->navigationLayers[s->depthLevel]; }
u32 navigationGroupAt(const BuildingClass* kind, s32 level) { return navigationGroup(navigationLayers(), kind->navigationLayers[level]); }

// where a dive started now has brought it after some seconds: speeding up, then an even speed, then the level
float heightAfter(Submarine* s, float seconds) {
    constexpr float kFarthest = 30.0f, kNear = 2.0f, kHighest = -2.5f;       // seconds, metres
    seconds = std::min(seconds, kFarthest);
    const BuildingClass& kind = *s->shipClass.get();
    float height = heightOf(s);
    float goal = std::max(s->depths[std::clamp<s32>(s->depthLevel, kSurface, kDeepest)], s->lowestHeight);
    if (s->needsAir || catapultNeedsSurface(s)) goal = 0.0f;
    const float speed = bodyVelocity(s->body.get()).y;
    const auto move = [&](float target) {
        const bool single = (game::cpu().cw & 0x300) == 0;
        const auto rounded = [single](double v) { return single ? hot::roundTo24Bits(v) : v; };
        const float duration = std::fabs(target - speed) / kind.diveAcceleration;
        const float phase = duration > seconds ? seconds : duration;
        const double change = rounded(double(kind.diveAcceleration) * phase);
        const float reached = float(rounded(target > speed ? speed + change : speed - change));
        // Store the height at the end of acceleration before adding the steady motion.
        const double average = 0.5 * rounded(double(reached) + speed);
        height = float(rounded(height + rounded(average * phase)));
        height = float(rounded(height + rounded(double(seconds - phase) * target)));
    };
    if (height < goal - kNear) {
        move(kind.riseSpeed - s->diveForce);
        height = std::min(height, goal + kNear);
    } else if (height > goal + kNear) {
        move(s->diveForce - kind.diveSpeed);
        height = std::max(height, goal - kNear);
    }
    return height < s->lowestHeight ? s->lowestHeight : std::min(height, kHighest);
}

// ---- its plane
s32 readyCatapults(const Unit* ship) {
    s32 count = 0;
    for (const Unit* part = ship->firstPart.get(); part; part = part->nextPart.get()) count += part->is(kCatapult) && deviceIsReady(part);
    return count;
}
void launch(Submarine* s, u32 a, u32 b) {                                    // on the surface: at once. Near it: the catapult gets ready
    if (heightOf(s) > surfaceLimit(s) && s->hasCatapult) return launchPlane(s, a, b);
    if (heightOf(s) >= s->depths[kPeriscopeDepth] + 2.0f || ::units::stateOf(s).launch.launching) return;
    Watcher* const place = std::find_if(std::begin(s->launched), std::end(s->launched), [](const Watcher& w) { return !w.target || w.target->isDead; });
    if (place == std::end(s->launched)) return;
    watch(place, nullptr);
    for (Unit* part = s->firstPart.get(); part; part = part->nextPart.get())
        if (part->is(kCatapult) && deviceIsReady(part)) {
            ::units::stateOf(s).launch.launching = 1;
            stepOneself(part, 0.0f);
            return;
        }
}

// ---- periscope
void periscopeIsMended(HullBody* body) {
    if (!body->periscopeJoint) return;
    body->ship->periscopeMendTime = 0.0f;
    showNode(body->ship->periscopeNode.get(), 1.0f);
    setJointState(body->periscopeJoint.get(), 2);
}

// ---- saved games
void write(const Submarine* s, Writer* to) {
    writeShip(s, to);
    to->begin("_submarine");
    to->begin("airSupply");
    to->write("air", s->air);
    to->write("needAir", s->needsAir != 0);
    to->write("unlimitedAir", s->airIsUnlimited != 0);
    to->end();
    to->write("depthLevel", s->depthLevel);
    to->write("periscopeState", s->periscopeState);
    to->write("periscopeY", s->periscopeHeight);
    to->write("periscopeOut", s->periscopeIsOut != 0);
    to->write("sullyesztoEro", s->diveForce);                                // Hungarian: diving force
    to->end();
}

x32::Rep rows[] = {
    {0x8528B0, "ship_submarine", "setDepthLevel", GAME_MEMBER(setDepthLevel)},
    {0x852C60, "ship_submarine", "handleMessage", GAME_MEMBER(handleMessage)},
    {0x9E4C70, "ship_submarine", "setDepthOfAttack", GAME_MEMBER(setDepthOfAttack)},
    {0x8527E0, "ship_submarine", "canSeeAndShoot", GAME_MEMBER(canSeeAndShoot)},
    {0x852740, "ship_submarine", "canFire", GAME_MEMBER(canFire)},
    {0x852B90, "ship_submarine", "visibilityOf", GAME_MEMBER(visibilityOf)},
    {0x852FD0, "ship_submarine", "navigationLayerOf", GAME_MEMBER(navigationLayerOf)},
    {0x82ADA0, "ship_submarine", "navigationGroupAt", GAME_MEMBER(navigationGroupAt)},
    {0x852410, "ship_submarine", "heightAfter", GAME_MEMBER(heightAfter)},
    {0x852300, "ship_submarine", "readyCatapults", GAME_MEMBER(readyCatapults)},
    {0x853230, "ship_submarine", "launch", GAME_MEMBER(launch)},
    {0x92BEC0, "ship_submarine", "periscopeIsMended", GAME_MEMBER(periscopeIsMended)},
    {0x852D30, "ship_submarine", "write", GAME_MEMBER(write)},
};
extern "C" const x32::Fn k3a_0082ADA0 = GAME_MEMBER(navigationGroupAt); extern "C" void k3_0082ADA0(x32::Cpu& c) { k3a_0082ADA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008527E0 = GAME_MEMBER(canSeeAndShoot); extern "C" void k3_008527E0(x32::Cpu& c) { k3a_008527E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008528B0 = GAME_MEMBER(setDepthLevel); extern "C" void k3_008528B0(x32::Cpu& c) { k3a_008528B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E4C70 = GAME_MEMBER(setDepthOfAttack); extern "C" void k3_009E4C70(x32::Cpu& c) { k3a_009E4C70(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
