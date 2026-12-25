// plane_body.cpp - the body of a plane: its collision points, what its model shows, the constants of its class, its end.
#include "../shared/owners.h"
#include "air_base.h"
#include "airframe.h"
#include "flaps.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/weapons/missiles/missile_look.h"        // missiles that are still planes: their model, their glow
#include "own/weapons/missiles/missile_look_game.h"
#include "arrest.h"                 // [carrier] wires_visual: the wires drawn (arrest_wires.h)

namespace game::planes {
namespace {
// ---- does it hit something on its way from the last step to this one? Each collision point of the class is a short line
struct Lines {
    struct { Vec3 from, to; } items[8];
    s32 count;
};
enum SweepResult : u32 { kFree = 0, kDeepInWater = 2 };
u32 sweep(Plane* p, u32 first, u32 second, u32 mask, float seconds) {
    if (statusOf(p).noContactSeconds > 0.0f || at<u8>(p, 0x61) != 0) { p->noContactSeconds = statusOf(p).noContactSeconds -= seconds; return kFree; }
    const PlaneClass* c = p->cls.get();
    const bool floats = c->hookOrWheels == 0.0f && statusOf(p).state == kUnderPlayer;
    const Pose before = at<Matrix>(p, 0x924).pose();
    Lines lines;
    lines.count = 0;
    p->isSwept = statusOf(p).isSwept = 0;
    for (Vec3 point : c->contactPoints) {
        if (!p->isFlying()) point.x *= 0.75f;                                // folded wings or neighbours on the deck
        const Vec3 from = before.toWorld(point);
        Vec3 to = worldPose(p).pose().toWorld(point);                      // 7C0A29: the pose is made fresh for each point, not before the loop
        if (!floats) {
            if (from.y < -1.0f && to.y < -1.0f) return kDeepInWater;
            if (to.y < -2.0f) to = from + (to - from) * ((from.y + 2.0f) / (from.y - to.y));           // the line ends 2 m under the water
        }
        if (lines.count < 8) lines.items[lines.count++] = {from, to};        // the game takes no more either
    }
    p->isSwept = statusOf(p).isSwept = 1;
    if (lines.count == 0) return kFree;
    u32 result = 0;
    return callRegisters<u32>(::game::exe::fn::hit::testLines, first & 0xFF, second & 0xFF, {&lines, &p->controlMode, p, p->modeClass.get(), mask, &result});
}

// ---- per picture: instruments, the size on the screen, doors and gear
bool isLargeOnScreen(const Plane* p) {                                       // near enough for the animation of small parts
    const void* model = at<Ref<void>>(p, 0x360).get();
    void* body = at<Ref<void>>(at<Ref<void>>(model, 0x160).get(), 0x0C).get();
    void* camera = at<Ref<void>>(owners::game<Ref<ai::Game>>().get(), 0x19FC).get();
    struct { Vec3 place; float radius; } seen{};
    call(::game::exe::fn::planes::sphereInView, callVirtual<void*>(body, 18), {&seen, call<void*>(::game::exe::fn::planes::viewOfCamera, camera)});
    const float depth = seen.place.z > 0.01f ? seen.place.z : 0.01f;          // 7C69E5: an unordered depth takes 0.01
    const float share = 1.0f - std::fabs(tuningNumber(0x0C) / depth) * at<float>(camera, 0x4C);
    const float kept = 0.0f > share ? 0.0f : share > 1.0f ? 1.0f : share;     // 7C6A33 / 7C6A69
    return tuningNumber(0x08) > kept;
}
void showMissile(Plane* p) {
    namespace look = weapons::missile::look;
    const s32 vehicle = p->cls->number;
    if (!look::fliesAsPlane(vehicle)) return;
    constexpr u32 kLoops = 248, kNetworkId = 372;                         // Engines::loops (engines.cpp); weapon_cpp::Actor::networkId: unit.ID in Lua
    const u8* const engines = &p->engines;
    look::planeShown({addressOf(p), vehicle, at<u16>(p, kNetworkId), p->sceneNode.address, at<u32>(engines, kLoops), at<s32>(engines, kLoops + 4), p->dead != 0 || p->removed != 0});
}
void stepPicture(Plane* p, float seconds) {
    showMissile(p);
    call(::game::exe::fn::ship::updateFort, p, {seconds});
    if (void* effects = at<Ref<void>>(p, 0xE80).get()) call(::game::exe::fn::planes::stepDamageEffects, effects, {seconds});
    if (!p->engineIsOn && (p->isFlying() || statusOf(p).state == kUnderPlayer)) p->engineIsOn = 1;
    float& wantedTurn = at<float>(p, 0xA18);                                 // of the pilot's head; the game works out values here and then forgets them
    float& wantedTilt = at<float>(p, 0xA24);
    wantedTurn = wantedTilt = 0.0f;
    p->headTurn = statusOf(p).headTurn += (wantedTurn - statusOf(p).headTurn) * std::min(seconds / at<float>(p, 0xA20), 1.0f);
    p->headTilt = statusOf(p).headTilt += (wantedTilt - statusOf(p).headTilt) * std::min(seconds / at<float>(p, 0xA2C), 1.0f);
    at<u8>(p, 0xC48) = isLargeOnScreen(p);
    ActuatorSet* parts = p->actuators.get();
    if (parts) call(::game::exe::fn::planes::movePartsOfModel, parts);
    if (p->unknown520) return;
    const bool dropsNow = bayOf(p).queue.doorsOpen();
    Actuator& doors = at<Actuator>(parts, 0x60);
    constexpr s32 kDoors = 0x2F;                                             // ?
    if (call<bool>(::game::exe::var::planes::shallOpenDoors, p, {kDoors, 0})) parts->put(doors, true);
    else parts->move(doors, dropsNow && insideBay(p, currentStep()) != 0);
    const bool onWheels = !p->isFlying() && !(statusOf(p).state == kUnderPlayer && p->cls->hookOrWheels != 0.0f);
    if (onWheels) { landingOf(p).gearIsOut = 1; parts->put(parts->gear, true); }
    else parts->move(parts->gear, landingOf(p).gearIsOut != 0);
    flaps::step(p, seconds);                                                  // flaps follow the gear, dive brakes the air brake ([realism] plane_flaps)
    call(::game::exe::fn::planes::stepEngineEffects, p, {seconds});
    arrest_game::picture(p);
    if (placeOf(p).y < 30.0f) call(::game::exe::fn::planes::stepBowWave, p);
    else if (at<u8>(p, 0xC34) == 0) at<u8>(p, 0xC34) = 1;
}

// ---- what the class of a plane works out from the numbers a modder gives
bool complain(u32 text) { call(::game::exe::fn::planes::complain, 0, {text}); return false; }                        // ends the game with a message
void setWhenMissing(float& value, float usual) { if (value == 0.0f) value = usual; }
u32 deriveNumbers(PlaneClass* c) {
    const float dropAngle = at<float>(c, 0x1F0);
    if (at<s32>(c, 0x20C) <= 0) return complain(::game::exe::var::planes::textNoKamikazeBullet);
    if (at<float>(c, 0x15C) == 0.0f) return complain(::game::exe::var::planes::textNoBombControl);
    if (dropAngle <= 0.0f) return complain(::game::exe::var::planes::textNoDropAngle);
    setWhenMissing(c->pitchWeathercock, 1.0f);
    setWhenMissing(c->yawWeathercock, 1.0f);
    setWhenMissing(at<float>(c, 0x178), 0.5235988f);                         // 30 degrees
    setWhenMissing(c->rollGain, c->rollRate * 2.0f);
    setWhenMissing(c->pitchGain, c->pitchRate * 2.0f);
    setWhenMissing(c->yawGain, c->yawRate * 2.0f);
    c->dragPerSpeed = c->thrust / c->topSpeed / c->topSpeed;
    at<float>(c, 0x504) = std::sqrt(9.81f / ((c->dragByFlaps + 1.0f) * c->dragPerSpeed));           // ? fastest dive
    at<float>(c, 0x520) = at<float>(c, 0x524) = 1.0f;
    at<float>(c, 0x510) = std::sin(at<float>(c, 0x1CC));
    at<float>(c, 0x514) = std::sin(at<float>(c, 0x1D0));
    at<float>(c, 0x518) = std::tan(dropAngle);
    at<float>(c, 0x51C) = std::tan(dropAngle * 0.7f);
    const auto direction = [](float pitch) { return Vec3{0.0f, std::cos(pitch), std::sin(pitch)}; };
    at<Vec3>(c, 0x528) = direction(c->standingPitch);
    at<Vec3>(c, 0x534) = direction(at<float>(c, 0x204));
    at<u32>(c, 0x4FC) = 0;
    at<Matrix>(c, 0x27C) = Matrix::of({{{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, kNoVector});
    at<Vec3>(c, 0x2AC) = {0.0f, 1.3f, 3.0f};                                 // ? the eye of the pilot, as long as the model says nothing
    const float slowest = tuningNumber(0x24C) * c->stallSpeed;
    float& climbMost = at<float>(c, 0x1E4);
    climbMost = callFloat(::game::exe::fn::planes::steepestClimb, c, {slowest});
    at<float>(c, 0x1E8) = callFloat(::game::exe::fn::planes::steepestClimb, c, {c->cruiseSpeed});
    at<float>(c, 0x1EC) = climbMost * 0.6f;
    at<float>(c, 0x26C) = callFloat(::game::exe::fn::planes::circleOfLeader, c);
    at<float>(c, 0x268) = std::max(at<float>(c, 0x26C) * 1.1f, tuningNumber(0x54C));
    c->speedInLevelFlight = std::min(c->speedInLevelFlight, callFloat(::game::exe::fn::planes::levelSpeed, c) * (c->hookOrWheels == 0.0f ? 2.2f : 1.5f));
    at<float>(c, 0x1A0) = c->thrust / (slowest * slowest * 1.6f);
    const Box& box = *reinterpret_cast<const Box*>(at<Ref<u8>>(c, 0x50).get() + 0x28);
    at<float>(c, 0x508) = -box.low.y - at<float>(c, 0x194);
    at<float>(c, 0x500) = std::max({std::max(-box.low.x, box.high.x), std::max(-box.low.y, box.high.y), std::max(-box.low.z, box.high.z)});                  // a ball around it
    return call(::game::exe::fn::planes::deriveOfVehicle, c);
}
// how a plane flies aimlessly: numbers of PlaneGlobals, in radians and seconds
struct Wanderer {
    Vec3 a, b, c;                                                            // ?
    float seconds;
    u32 unknown28, unknown2C;
    float unknown30;
    u8 unknown34, unknown35, unknown36[2];
    Ref<Plane> plane;
};
AT(Wanderer, plane, 0x38);
Wanderer* makeWanderer(Wanderer* w, Plane* plane) {
    w->unknown30 = 1.0f;
    setRef(w->plane, plane);
    at<u8>(w, 0x34) = 1;
    w->a = w->b = w->c = kNoVector;           // the game's own "no place" vector (F87574), read as the exe does
    w->unknown28 = w->unknown2C = 0;
    w->seconds = randomBetween(0, 0.5f, 1.5f);
    const auto number = [](u32 to) -> float& { return global<float>(to); };
    static constexpr u32 copied[][2] = {{::game::exe::var::planes::makeWandererValue3, 0x1C0}, {::game::exe::var::planes::makeWandererValue4, 0x1C4}, {::game::exe::var::planes::makeWandererValue5, 0x1CC}, {::game::exe::var::planes::makeWandererValue6, 0x1D0}, {::game::exe::var::planes::makeWandererValue7, 0x1C8}, {::game::exe::var::planes::makeWandererValue8, 0x1D4}, {::game::exe::var::planes::makeWandererValue9, 0x1D8}, {::game::exe::var::planes::makeWandererValue10, 0x1DC}, {::game::exe::var::planes::makeWandererValue11, 0x1E0}, {::game::exe::var::planes::makeWandererValue12, 0x1E4},
                                        {::game::exe::var::planes::makeWandererValue13, 0x1E8}, {::game::exe::var::planes::makeWandererValue14, 0x1EC}, {::game::exe::var::planes::makeWandererValue15, 0x1FC}, {::game::exe::var::planes::makeWandererValue16, 0x204}, {::game::exe::var::planes::makeWandererValue17, 0x208}, {::game::exe::var::planes::makeWandererValue18, 0x20C}, {::game::exe::var::planes::makeWandererValue19, 0x200}};
    for (u32 i = 0; i < sizeof copied / sizeof copied[0]; ++i) {
        number(copied[i][0]) = tuningNumber(copied[i][1]);
        if (i == 1) { number(::game::exe::var::planes::makeWandererValue) = 15.0f; number(::game::exe::var::planes::makeWandererValue2) = 45.0f; }   // exe 7C4648: after the first two reads
    }
    number(::game::exe::var::planes::makeWandererValue20) = number(::game::exe::var::planes::makeWandererValue13) / tuningNumber(0x1F0);
    number(::game::exe::var::planes::makeWandererValue21) = number(::game::exe::var::planes::makeWandererValue14) / tuningNumber(0x1F4);
    number(::game::exe::var::planes::makeWandererValue22) = number(::game::exe::var::planes::makeWandererValue11) / tuningNumber(0x1F8);
    return w;
}

// ---- begin and end in the world
void enterGame(Plane* p) {                                                   // after the mission file was read
    call(::game::exe::fn::planes::readUnitProperties, p);
    call(::game::exe::fn::planes::makeUnitDevices, p);
    call(::game::exe::fn::planes::paintNoseArt, p);
    syncElevatorPosition(p);
    if (statusOf(p).state == kStowed || statusOf(p).state == kInside) call(::game::exe::fn::planes::disableNode, p, {0});
    if (p->squadron) setLuaNumber(p, "SquadronID", at<u16>(p->squadron.get(), 0x174));
    call(::game::exe::fn::planes::lookForSite, p, {-1.0f});
}
struct FireTrail { Counted<CountedObject> effect; u32 unknown04[3]; };
void fadeOut(CountedObject* effect) {                                        // no new smoke; what is in the air goes away by itself
    call(::game::exe::fn::pointEffect::stopAllParts, effect);
    at<u8>(effect, 9) = 1;
}
void endEffects(Plane* p) {
    callVirtual(p, 4);
    call(::game::exe::fn::planes::endFire, p);
    // the two trail lists are walked with the checked iterator of the library, as the game: a broken list ends the game there, not later
    at<Vector<FireTrail>>(p, 0xA3C).walkChecked([](FireTrail& one) { if (one.effect) { fadeOut(one.effect.get()); one.effect.set(nullptr); } });
    at<Vector<FireTrail>>(p, 0xA4C).walkChecked([](FireTrail& one) { if (one.effect) fadeOut(one.effect.get()); });
    for (s32 i = 0; i < at<s32>(p->cls.get(), 0x5A0); ++i) if (const auto& effect = (&at<FireTrail>(p, 0xA5C))[i].effect) fadeOut(effect.get());
    for (s32& count = at<s32>(p, 0xA34); count != 0; --count) {             // the loose ones from the back; the game does not test them for null
        auto& last = at<Ref<Counted<CountedObject>>>(p, 0xA30).get()[count - 1];
        fadeOut(last.get());
        last.set(nullptr);
    }
    call(::game::exe::fn::planes::releaseUnitEffects, p);
}
void seekCommitted(Plane* p) {                                               // does it carry something that ends with the plane itself
    constexpr s32 kRack = 0x20;
    p->isCommitted = 0;
    for (const Unit* part = at<Ref<Unit>>(p, 0x48).get(); part; part = at<Ref<Unit>>(part, 0x44).get()) {
        if (!isKind(part, kRack)) continue;
        u8* racks = reinterpret_cast<u8*>(p->cls.get()) + 0x94;              // list of the racks the class describes
        const s32 number = at<s32>(part, 0x38C);
        if (at<s32>(racks, 4) <= number) call(::game::exe::fn::mountArray::resize, racks, {number + 1});
        if (at<u8>(at<Ref<Ref<void>>>(racks, 0).get()[number].get(), 0x0C) != 0) p->isCommitted = 1;
    }
}

x32::Rep rows[] = {
    {0x7C0910, "planes_body", "sweep", GAME_MEMBER(sweep)}, {0x7C4560, "planes_body", "makeWanderer", GAME_MEMBER(makeWanderer)}, {0x7C4850, "planes_body", "deriveNumbers", GAME_MEMBER(deriveNumbers)},
    {0x7C6820, "planes_body", "stepPicture", GAME_MEMBER(stepPicture)}, {0x7C9770, "planes_body", "enterGame", GAME_MEMBER(enterGame)}, {0x7CC580, "planes_body", "endEffects", GAME_MEMBER(endEffects)},
    {0x7CD930, "planes_body", "seekCommitted", GAME_MEMBER(seekCommitted)},
};
extern "C" const x32::Fn k3a_007C4560 = GAME_MEMBER(makeWanderer); extern "C" void k3_007C4560(x32::Cpu& c) { k3a_007C4560(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
