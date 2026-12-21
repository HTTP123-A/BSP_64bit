// catapult.cpp - float planes of battleships, cruisers and submarines: who may start, how the catapult turns, when the plane leaves it.
#include "own/ships/unit_state.h"
#include "../own_functions.h"
#include "../../shared/owners.h"
#include "racks_types.h"
#include <cmath>

namespace weapons::racks {
namespace {
constexpr float kStepLength = 0.05f;
struct PlaneClass { u8 unknown000[0x124]; s32 cost; u8 unknown128[0x13C - 0x128]; Ref<const char> name; };
struct ShipClass { u8 unknown00[0xC0]; s32 planeType, planeEquipment, planeStock, mostPlanesOut; };
FIELD_AT(PlaneClass, name, 0x13C);
struct Launched { u32 squadron; u8 unknown04[0x14]; };
struct CatapultShip : Unit {                                              // fields of Unit under other names
    template <class T> T& field(u32 offset) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(this) + offset); }
    s32& planeType() { return field<s32>(0x530); }                        // below 0: what the class says
    s32& planeEquipment() { return field<s32>(0x534); }
    Launched* launched() { return &field<Launched>(0x550); }              // kLaunchedPerShip of them, in no order
    s32& stock() { return ::units::stateOf(this).launch.catapultStock; }
    const ShipClass* shipClass() { return reinterpret_cast<const ShipClass*>(cls.get()); }
};
CatapultShip* shipOf(const Gun* catapult) { return static_cast<CatapultShip*>(catapult->unit.get()); }
bool canStart(const Gun* catapult) { return callVirtual<bool>(catapult, 116, {1}); }

// ---- the ship
s32 planesOut(CatapultShip* ship) {
    s32 planes = 0;
    for (int i = 0; i < game::limits::kLaunchedPerShip; ++i) planes += ship->launched()[i].squadron != 0;
    return planes;
}
void setStock(CatapultShip* ship, s32 planes) {
    const s32 most = ship->shipClass()->planeStock;
    if (most > 0) ship->stock() = std::clamp(planes, 0, most);
}
bool canPay(CatapultShip* ship, s32 player) {                           // only in the modes with support points
    constexpr s32 kLastModeWithPoints = 3;
    const u32 game = owners::game<u32>();
    if (sessionMode() == kAlone || call<u32>(exe::fn::session::gameMode, game) > static_cast<u32>(kLastModeWithPoints)) return true;
    if (player < 0) player = global<s32>(game + 0x18EC);
    if (player < 0) return true;
    const float points = callFloat(exe::fn::mission::supportPoints, player);
    return points >= static_cast<float>(callRegisters<const PlaneClass*>(exe::fn::plane::classOf, ship->shipClass()->planeType, 0)->cost);
}
void order(Gun* catapult, float yaw) {
    if (!canStart(catapult)) return;
    catapultOf(catapult).isOrdered = 1;
    catapultOf(catapult).orderedYaw = yaw;
}
void launchTowards(CatapultShip* ship, float yaw, s32 player) {
    bool isReady = ship->stock() > 0;
    Gun* best = nullptr;
    float least = kNever;
    forParts(ship, kCatapultKind, [&](Gun& catapult) {                    // the one that points there best; all must be ready
        if (!canStart(&catapult)) isReady = false;
        const float gap = gapBetween(yaw, callFloat(exe::fn::launch::heading, &catapult, {yaw}));
        if (best && gap >= least) return;
        least = gap;
        best = &catapult;
    });
    if (best && isReady && canPay(ship, player)) order(best, yaw);
}
bool submarineMustStayUp(Entity* submarine) {                             // a plane is being launched
    if (!global<u8>(addressOf(submarine) + 0x1279)) return false;
    for (Entity* part = submarine->firstChild.get(); part; part = part->next.get())
        if (part->isKindOf(kCatapultKind) && catapultOf(static_cast<Gun*>(part)).launchStep >= 0) return true;   // the first one is enough
    return false;
}

// ---- one catapult
s32 canFire(Gun* catapult, u32) {
    if (catapult->isDestroyed || catapultOf(catapult).stock <= 0) return 0;
    CatapultShip* ship = shipOf(catapult);
    return planesOut(ship) < ship->shipClass()->mostPlanesOut && *catapult->reloadLeft.get() <= 0.0f;
}
void beginLaunch(Gun* catapult, s32 step) {                               // also from a message that comes late
    CatapultState& c = catapultOf(catapult);
    c.launchStep = step;
    const float late = static_cast<float>(global<s32>(exe::var::stepNumber) - step) * kStepLength;
    call(exe::fn::gun::setReload, catapult, {0, classOf(catapult)->reloadSeconds - late, 0});
    --c.stock;
}
struct PropertyBag { u32 words[276 / 4]; };
void createPlane(Gun* catapult, u32, u32, u32) {                          // a squadron of one, standing on the catapult
    CatapultShip* ship = shipOf(catapult);
    const s32 type = ship->planeType() >= 0 ? ship->planeType() : ship->shipClass()->planeType;
    const s32 equipment = ship->planeEquipment() >= 0 ? ship->planeEquipment() : ship->shipClass()->planeEquipment;
    const PlaneClass* cls = callRegisters<const PlaneClass*>(exe::fn::plane::classOf, type, 0);
    constexpr s32 kStandsOnCatapult = 3;
    PropertyBag bag;
    call(exe::fn::bag::make, &bag, {0});
    const std::pair<const char*, s32> properties[] = {
        {"Type", type}, {"WingCount", 1}, {"Skill", callVirtual<s32>(ship, 75)}, {"Race", ship->field<s32>(0x58)}, {"Party", ship->field<s32>(0x54)}, {"OwnerPlayer", ship->field<s32>(0x188)},
        {"State", kStandsOnCatapult}, {"PlaneParentID", ship->field<game::u16>(0x174)}, {"Equipment", equipment}, {"Behaviour", 1}};
    for (const auto& [name, value] : properties) call(exe::fn::bag::addInt, &bag, {name, value});
    call(exe::fn::bag::addFloat, &bag, {"ResourceUsage", static_cast<float>(cls->cost)});
    const Matrix place = worldOf(catapult);
    auto* squadron = callRegisters<Entity*>(exe::fn::squadron::create, type, cls->name ? cls->name.get() : "", {0, &place, &bag, 0});
    watch(&catapultOf(catapult).squadron, squadron);
    if (squadron) {
        if (void* kept = game::allocate(0xC)) global<u32>(addressOf(squadron) + 0xC0) = call(exe::fn::bag::keep, kept, {&bag});
        beginLaunch(catapult, global<s32>(exe::var::stepNumber));
    }
    call(exe::fn::bag::end, &bag);
}

// ---- how it turns: in fixed steps, the settled values are those of the end of the step
struct TurnPart;                                                          // called with the address of the step part
void settle(TurnPart* part) {
    CatapultState& c = catapultOf(gunOfStep(part));
    c.settled = {wrapped(c.now.yaw), wrapped(c.now.pitch)};
    c.settledSledge = c.sledge;
}
// The game's own angle helpers for the catapult: x87 sums with the double pi, rounded to float at each turn of the loop
constexpr double kPiD = 3.1415927410125732, kTwoPiD = 6.2831854820251465;  // the exe keeps pi and 2 pi as doubles of the float values (CE3D28, CE3828)
float wrappedOnce(float angle) {                                          // 605070: the remainder, then one turn at most
    const float rest = static_cast<float>(std::fmod(static_cast<double>(angle), kTwoPiD));   // fprem (AF1C42): exact
    if (!(-kPiD < rest)) return static_cast<float>(rest + kTwoPiD);
    return rest > kPiD ? static_cast<float>(rest - kTwoPiD) : rest;
}
float wrappedByTurns(float angle) {                                       // 438AA0 / 438B10 after their sum or difference: whole turns until it fits
    if (!(-kPiD < angle)) {
        do angle = static_cast<float>(angle + kTwoPiD); while (-kPiD >= angle);
    } else {
        while (angle > kPiD) angle = static_cast<float>(angle - kTwoPiD);
    }
    return angle;
}
float turnedTowards(float now, float wanted, float most) {                // 6EBE6B: a step of at most `most` either way
    const float gap = wrappedByTurns(wanted - now);
    const float back = -most;
    const float step = gap > 0.0f ? (most > gap ? gap : most) : (gap > back ? gap : back);
    return wrappedByTurns(now + step);
}
void turn(TurnPart* part, float seconds) {
    constexpr float kThere = 0.000174532935f;
    Gun* catapult = gunOfStep(part);
    CatapultState& c = catapultOf(catapult);
    const RackClass* cls = classOf(catapult);
    c.now = c.settled;
    c.wanted = {wrappedOnce(c.wanted.yaw), wrappedOnce(c.wanted.pitch)};
    if (0.0f >= cls->yawSpeed) c.now.yaw = c.wanted.yaw;                    // 6EBDD3 comiss/jb: no speed turns at once (an unordered one does not)
    if (0.0f >= cls->pitchSpeed) c.now.pitch = c.wanted.pitch;
    const auto gap = [](float a, float b) { return std::fabs(wrappedByTurns(a - b)); };
    if (kThere > gap(c.wanted.yaw, c.now.yaw) && kThere > gap(c.wanted.pitch, c.now.pitch)) c.now = c.wanted;
    else c.now = {turnedTowards(c.now.yaw, c.wanted.yaw, cls->yawSpeed * seconds), turnedTowards(c.now.pitch, c.wanted.pitch, cls->pitchSpeed * seconds)};
    c.sledge = std::max(c.settledSledge + c.sledgeSpeed * seconds, cls->sledgeStart);
}

void startIfOrdered(Gun* catapult, float seconds) {
    CatapultState& c = catapultOf(catapult);
    if (!c.isOrdered || !(seconds > 0.0f)) return;                          // 6ED201 comiss, jbe: also for NaN
    if (canStart(catapult)) {
        Message m;
        route(catapult, own::fireMessage(&m, 0), kEverybody);                                                          // its answer is createPlane
    } else if (catapult->isDestroyed || c.stock <= 0) c.isOrdered = 0;
}
void releasePlane(CatapultState& c) {
    auto* squadron = static_cast<PlaneSquadron*>(c.squadron.target.get());
    Plane* plane = squadron ? squadron->planes[0].get() : nullptr;
    if (!plane) return;
    const Vec3 velocity = turned(Vec3{0.0f, 0.0f, c.sledgeSpeed}, localOf(plane));
    callVirtual(plane, 16, {&velocity});
    Message m;
    route(plane, call(exe::fn::rack::takeOffMessage, &m, {1}), kEverybody);
    watch(&c.squadron, nullptr);
}
// The way of a launch, in seconds since its begin: 1 waiting, 2 turning, then also raising, the sledge runs, after half a second the plane is free.
void stepCatapult(void* step, float seconds) {
    constexpr float kReadyAfterTurn = 1.5f, kRun = 0.5f, kFirstSpeed = 10.0f, kGain = 70.0f, kBackSpeed = -4.0f;
    constexpr s32 kCarrierList = 7;                                       // ? receiver
    Gun* catapult = gunOfStep(step);
    CatapultState& c = catapultOf(catapult);
    const RackClass* cls = classOf(catapult);
    call(exe::fn::gun::fixedStep, step, {seconds});
    startIfOrdered(catapult, seconds);
    if (c.launchStep < 0) return;
    c.isOrdered = 0;

    const float since = static_cast<float>(global<s32>(exe::var::stepNumber) - c.launchStep) * kStepLength;
    const float heading = callFloat(exe::fn::launch::heading, catapult, {c.orderedYaw});
    const float turns = cls->yawSpeed > 0.0f ? gapBetween(heading, c.rest.yaw) / cls->yawSpeed : 0.0f;
    const float raises = cls->pitchSpeed > 0.0f ? std::fabs(cls->launchPitch) / cls->pitchSpeed : 0.0f;
    const float ready = std::clamp(std::max(turns, raises + 1.0f), 1.0f, 4.0f) + kReadyAfterTurn;
    if (since > 1.0f && c.squadron.target && !c.isAnnounced && decidesHere()) {
        c.isAnnounced = 1;
        Message m;
        route(catapult->unit.get(), call(exe::fn::rack::planeAddedMessage, &m, {c.squadron.target.get()}), kCarrierList);
    }
    if (since < 2.0f) {
        c.wanted = {since < 1.0f ? c.rest.yaw : heading, c.rest.pitch};
        c.sledge = cls->sledgeStart;
        c.sledgeSpeed = 0.0f;
    } else if (since < ready + kRun) {
        c.wanted = {heading, wrapped(c.rest.pitch + cls->launchPitch)};
        if (since > ready) c.sledgeSpeed = (since - ready) * kGain + kFirstSpeed;
    } else {
        releasePlane(c);
        c.sledgeSpeed = kBackSpeed;
        if (since > ready + 1.0f) c.wanted = c.rest;
    }
    if (*catapult->reloadLeft.get() <= 0.0f && c.sledge <= cls->sledgeStart) {                                                       // ready for the next plane
        c.launchStep = -1;
        c.isAnnounced = 0;
        c.sledgeSpeed = 0.0f;
    }
}

x32::Rep rows[] = {
    {0x6EB680, "weapon_catapult", "order", GAME_MEMBER(order)},
    {0x6EBCC0, "weapon_catapult", "settle", GAME_MEMBER(settle)},
    {0x6EBD30, "weapon_catapult", "canFire", GAME_MEMBER(canFire)},
    {0x6EBD90, "weapon_catapult", "turn", GAME_MEMBER(turn)},
    {0x6EC070, "weapon_catapult", "beginLaunch", GAME_MEMBER(beginLaunch)},
    {0x6EC8E0, "weapon_catapult", "createPlane", GAME_MEMBER(createPlane)},
    {0x6ED1C0, "weapon_catapult", "stepCatapult", GAME_MEMBER(stepCatapult)},
    {0x8141E0, "weapon_catapult", "launchTowards", GAME_MEMBER(launchTowards)},
    {0x8522C0, "weapon_catapult", "submarineMustStayUp", GAME_MEMBER(submarineMustStayUp)},
    {0x953920, "weapon_catapult", "planesOut", GAME_MEMBER(planesOut)},
    {0x9539A0, "weapon_catapult", "setStock", GAME_MEMBER(setStock)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::racks
namespace weapons::own {
void beginLaunch(void* catapult, s32 step) { racks::beginLaunch(static_cast<racks::Gun*>(catapult), step); }
}  // namespace weapons::own
