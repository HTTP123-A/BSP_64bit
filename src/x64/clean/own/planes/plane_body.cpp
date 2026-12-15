// plane_body.cpp - the body of a plane: its collision points, what its model shows, the constants of its class, its end.
#include "air_base.h"

namespace game::planes {
namespace {
// ---- does it hit something on its way from the last step to this one? Each collision point of the class is a short line
struct Lines {
    struct { Vec3 from, to; } items[8];
    s32 count;
};
enum SweepResult : u32 { kFree = 0, kDeepInWater = 2 };
u32 sweep(Plane* p, u32 first, u32 second, u32 mask, float seconds) {
    if (p->noContactSeconds > 0.0f || at<u8>(p, 0x61) != 0) { p->noContactSeconds -= seconds; return kFree; }
    const PlaneClass* c = p->cls.get();
    const bool floats = c->hookOrWheels == 0.0f && p->state == kUnderPlayer;
    const Pose before = at<Matrix>(p, 0x924).pose(), now = worldPose(p).pose();
    Lines lines;
    lines.count = 0;
    p->isSwept = 0;
    for (Vec3 point : at<Vector<Vec3>>(c, 0x5B8)) {
        if (!p->isFlying()) point.x *= 0.75f;                                // folded wings or neighbours on the deck
        const Vec3 from = before.toWorld(point);
        Vec3 to = now.toWorld(point);
        if (!floats) {
            if (from.y < -1.0f && to.y < -1.0f) return kDeepInWater;
            if (to.y < -2.0f) to = from + (to - from) * ((from.y + 2.0f) / (from.y - to.y));           // the line ends 2 m under the water
        }
        if (lines.count < 8) lines.items[lines.count++] = {from, to};        // the game takes no more either
    }
    p->isSwept = 1;
    if (lines.count == 0) return kFree;
    u32 result = 0;
    return callRegisters<u32>(calls::kRunCollisions, first & 0xFF, second & 0xFF, {&lines, &p->controlMode, p, p->modeClass.get(), mask, &result});
}

// ---- per picture: instruments, the size on the screen, doors and gear
bool isLargeOnScreen(const Plane* p) {                                       // near enough for the animation of small parts
    const void* model = at<Ref<void>>(p, 0x360).get();
    void* body = at<Ref<void>>(at<Ref<void>>(model, 0x160).get(), 0x0C).get();
    void* camera = at<Ref<void>>(theGame(), 0x19FC).get();
    struct { Vec3 place; float radius; } seen{};
    call(calls::kSphereInView, callVirtual<void*>(body, 18), {&seen, call<void*>(calls::kViewOfCamera, camera)});
    const float share = std::fabs(tuningNumber(0x0C) / std::max(seen.place.z, 0.01f)) * at<float>(camera, 0x4C);
    return tuningNumber(0x08) > std::clamp(1.0f - share, 0.0f, 1.0f);
}
void stepPicture(Plane* p, float seconds) {
    call(calls::kStepUnit, p, {seconds});
    if (void* effects = at<Ref<void>>(p, 0xE80).get()) call(calls::kStepDamageEffects, effects, {seconds});
    if (!p->engineIsOn && (p->isFlying() || p->state == kUnderPlayer)) p->engineIsOn = 1;
    float& wantedTurn = at<float>(p, 0xA18);                                 // of the pilot's head; the game works out values here and then forgets them
    float& wantedTilt = at<float>(p, 0xA24);
    wantedTurn = wantedTilt = 0.0f;
    p->headTurn += (wantedTurn - p->headTurn) * std::min(seconds / at<float>(p, 0xA20), 1.0f);
    p->headTilt += (wantedTilt - p->headTilt) * std::min(seconds / at<float>(p, 0xA2C), 1.0f);
    at<u8>(p, 0xC48) = isLargeOnScreen(p);
    ActuatorSet* parts = p->actuators.get();
    if (parts) call(calls::kMovePartsOfModel, parts);
    if (p->unknown520) return;
    const bool dropsNow = p->isSelected || at<u8>(p, 0xC25) != 0 || at<u32>(p, 0xC20) != 0;
    Actuator& doors = at<Actuator>(parts, 0x60);
    constexpr s32 kDoors = 0x2F;                                             // ?
    if (call<bool>(calls::kShallOpenDoors, p, {kDoors, 0})) parts->put(doors, true);
    else parts->move(doors, dropsNow && (&p->wingman[0])[currentStep()].isReady != 0);
    const bool onWheels = !p->isFlying() && !(p->state == kUnderPlayer && p->cls->hookOrWheels != 0.0f);
    if (onWheels) { p->gearIsOut = 1; parts->put(parts->gear, true); }
    else parts->move(parts->gear, p->gearIsOut != 0);
    call(calls::kStepEngineEffects, p, {seconds});
    if (placeOf(p).y < 30.0f) call(calls::kStepBowWave, p);
    else if (at<u8>(p, 0xC34) == 0) at<u8>(p, 0xC34) = 1;
}

// ---- what the class of a plane works out from the numbers a modder gives
bool complain(u32 text) { call(calls::kComplain, 0, {text}); return false; }                        // ends the game with a message
void setWhenMissing(float& value, float usual) { if (value == 0.0f) value = usual; }
u32 deriveNumbers(PlaneClass* c) {
    const float dropAngle = at<float>(c, 0x1F0);
    if (at<s32>(c, 0x20C) <= 0) return complain(calls::kTextNoKamikazeBullet);
    if (at<float>(c, 0x15C) == 0.0f) return complain(calls::kTextNoBombControl);
    if (!(dropAngle > 0.0f)) return complain(calls::kTextNoDropAngle);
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
    climbMost = callFloat(calls::kSteepestClimb, c, {slowest});
    at<float>(c, 0x1E8) = callFloat(calls::kSteepestClimb, c, {c->cruiseSpeed});
    at<float>(c, 0x1EC) = climbMost * 0.6f;
    at<float>(c, 0x26C) = callFloat(calls::kCircleOfLeader, c);
    at<float>(c, 0x268) = std::max(at<float>(c, 0x26C) * 1.1f, tuningNumber(0x54C));
    c->speedInLevelFlight = std::min(c->speedInLevelFlight, callFloat(calls::kLevelSpeed, c) * (c->hookOrWheels == 0.0f ? 2.2f : 1.5f));
    at<float>(c, 0x1A0) = c->thrust / (slowest * slowest * 1.6f);
    const Box& box = *reinterpret_cast<const Box*>(at<Ref<u8>>(c, 0x50).get() + 0x28);
    at<float>(c, 0x508) = -box.low.y - at<float>(c, 0x194);
    at<float>(c, 0x500) = std::max({std::max(-box.low.x, box.high.x), std::max(-box.low.y, box.high.y), std::max(-box.low.z, box.high.z)});                  // a ball around it
    return call(calls::kDeriveOfVehicle, c);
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
    w->a = w->b = w->c = kNoVector;
    w->unknown28 = w->unknown2C = 0;
    w->seconds = callFloat(calls::kRandom, 0, {0.5f, 1.5f});
    const auto number = [](u32 to) -> float& { return global<float>(to); };
    number(0xE0AFFC) = 15.0f; number(0xE0B000) = 45.0f;
    static constexpr u32 copied[][2] = {{0xF87268, 0x1C0}, {0xF8726C, 0x1C4}, {0xF87274, 0x1CC}, {0xF87270, 0x1D0}, {0xE0B004, 0x1C8}, {0xE0B008, 0x1D4}, {0xE0B00C, 0x1D8}, {0xE0B010, 0x1DC}, {0xE0B014, 0x1E0}, {0xE0B018, 0x1E4},
                                        {0xE0B01C, 0x1E8}, {0xE0B024, 0x1EC}, {0xE0B030, 0x1FC}, {0xE0B034, 0x204}, {0xE0B038, 0x208}, {0xE0B03C, 0x20C}, {0xE0B040, 0x200}};
    for (const auto& [to, from] : copied) number(to) = tuningNumber(from);
    number(0xE0B020) = number(0xE0B01C) / tuningNumber(0x1F0);
    number(0xE0B028) = number(0xE0B024) / tuningNumber(0x1F4);
    number(0xE0B02C) = number(0xE0B014) / tuningNumber(0x1F8);
    return w;
}

// ---- begin and end in the world
void enterGame(Plane* p) {                                                   // after the mission file was read
    call(calls::kReadUnitProperties, p);
    call(calls::kMakeUnitDevices, p);
    call(calls::kPaintNoseArt, p);
    call(calls::kSyncElevator, p);
    if (p->state == kStowed || p->state == kInside) call(calls::kDisableNode, p, {0});
    if (p->squadron) setLuaNumber(p, "SquadronID", at<u16>(p->squadron.get(), 0x174));
    call(calls::kLookForSite, p, {-1.0f});
}
struct FireTrail { Counted<CountedObject> effect; u32 unknown04[3]; };
void fadeOut(CountedObject* effect) {                                        // no new smoke; what is in the air goes away by itself
    call(calls::kStopParticles, effect);
    at<u8>(effect, 9) = 1;
}
void endEffects(Plane* p) {
    callVirtual(p, 4);
    call(calls::kEndFire, p);
    for (FireTrail& one : at<Vector<FireTrail>>(p, 0xA3C)) if (one.effect) { fadeOut(one.effect.get()); one.effect.set(nullptr); }
    for (FireTrail& one : at<Vector<FireTrail>>(p, 0xA4C)) if (one.effect) fadeOut(one.effect.get());
    for (s32 i = 0; i < at<s32>(p->cls.get(), 0x5A0); ++i) if (const auto& effect = (&at<FireTrail>(p, 0xA5C))[i].effect) fadeOut(effect.get());
    auto* loose = at<Ref<Counted<CountedObject>>>(p, 0xA30).get();
    for (s32& count = at<s32>(p, 0xA34); count > 0; --count) {
        if (loose[count - 1]) fadeOut(loose[count - 1].get());
        loose[count - 1].set(nullptr);
    }
    call(calls::kReleaseUnitEffects, p);
}
void seekCommitted(Plane* p) {                                               // does it carry something that ends with the plane itself
    constexpr s32 kRack = 0x20;
    p->isCommitted = 0;
    for (const Unit* part = at<Ref<Unit>>(p, 0x48).get(); part; part = at<Ref<Unit>>(part, 0x44).get()) {
        if (!isKind(part, kRack)) continue;
        u8* racks = reinterpret_cast<u8*>(p->cls.get()) + 0x94;              // list of the racks the class describes
        const s32 number = at<s32>(part, 0x38C);
        if (at<s32>(racks, 4) <= number) call(calls::kEnlargeList, racks, {number + 1});
        if (at<u8>(at<Ref<Ref<void>>>(racks, 0).get()[number].get(), 0x0C) != 0) p->isCommitted = 1;
    }
}

x32::Rep rows[] = {
    {0x7C0910, "planes_body", "sweep", GAME_MEMBER(sweep)}, {0x7C4560, "planes_body", "makeWanderer", GAME_MEMBER(makeWanderer)}, {0x7C4850, "planes_body", "deriveNumbers", GAME_MEMBER(deriveNumbers)},
    {0x7C6820, "planes_body", "stepPicture", GAME_MEMBER(stepPicture)}, {0x7C9770, "planes_body", "enterGame", GAME_MEMBER(enterGame)}, {0x7CC580, "planes_body", "endEffects", GAME_MEMBER(endEffects)},
    {0x7CD930, "planes_body", "seekCommitted", GAME_MEMBER(seekCommitted)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
