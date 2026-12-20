// paratroopers.cpp - men at parachutes: they fall like a bomb with much drag, and steer to a place on land as soon as the parachute is open.
#include "../shared/owners.h"
#include "units.h"
#include "../exe/addresses.h"

namespace units { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace units {
namespace {
struct Paratrooper : Entity {
    u8 unknown178[0x19C];
    Ref<UnitClass> type;
    Vec3 speed;
    u8 unknown324[0x134];
    u8 steers;                                                            // ?
    u8 unknown459[0x13];
    float open;                                                           // 0 = the parachute is shut .. 1
    u8 unknown470[8];
    Ref<Entity> parachute;                                                // ? a thing of its own in the world
    Vec3 landing;
    u8 hasLanding, unknown489[3];
    Ref<void> garrison;                                                   // ? the building he is to take
    u8 unknown490[4];
    float timeInAir;                                                      // ?
};
AT(Paratrooper, type, 0x314); AT(Paratrooper, speed, 0x318); AT(Paratrooper, steers, 0x458); AT(Paratrooper, open, 0x46C); AT(Paratrooper, parachute, 0x478);
AT(Paratrooper, landing, 0x47C); AT(Paratrooper, hasLanding, 0x488); AT(Paratrooper, garrison, 0x48C); AT(Paratrooper, timeInAir, 0x494);
constexpr u32 kBytes = 0x4BC;

float between(float x, float x0, float y0, float x1, float y1) { return y0 + (y1 - y0) * std::clamp((x - x0) / (x1 - x0), 0.0f, 1.0f); }

// ---- rules of steering
float strongestPush(const Paratrooper& man) {                             // metres per second and second; nothing in the first two seconds
    return between(man.open, 0.2f, 5.0f, 1.0f, 2.5f) * std::clamp(man.timeInAir - 2.0f, 0.0f, 1.0f);
}
float highestDrift(const Paratrooper& man) { return between(man.open, 0.5f, 0.3f, 1.0f, 1.8f) * std::fabs(man.speed.y); }         // metres to the side for each metre down
constexpr float kSecondsToLanding = 3.0f;                                 // he pushes as if he had to be there in this time
constexpr float kSearchLanding = 800.0f;
float distanceInland(const Paratrooper& man) { return 80.0f + 3.0f * static_cast<float>(man.number % 23); }                       // not all land on one spot

void chooseLanding(Paratrooper& man) {
    struct Point { float x, z; } found{}, wanted{man.landing.x, man.landing.z};
    void* const zones = call<void*>(exe::fn::zones::ofKind, call(exe::fn::zones::all, 0), {0});
    const auto* nearest = call<const Point*>(exe::fn::units::nearestBoundary, zones, {&found, &wanted, kSearchLanding, distanceInland(man)});
    man.landing = {nearest->x, 0.0f, nearest->z};
    call(exe::fn::planes::groundHeight, owners::game<Ref<Game>>().get()->world, {&man.landing, &found.x});
    man.landing.y = found.x;
    man.hasLanding = 1;
}
float steered(float speed, float missing, float seconds, float push, float drift) {
    const float highest = std::max(std::fabs(speed), drift);              // he never brakes by this rule, the drag does that
    return std::clamp(speed + seconds * std::clamp(missing / kSecondsToLanding, -push, push), -highest, highest);
}
void fall(Paratrooper* man, float seconds) {
    const UnitClass& type = *man->type.get();
    const float drag = type.fallDragClosed + (type.fallDragOpen - type.fallDragClosed) * man->open;
    man->speed = man->speed - man->speed * (seconds * drag);
    call(exe::fn::units::fallOn, man, {seconds});
    if (!man->steers) return;
    if (!man->hasLanding) chooseLanding(*man);
    const Vec3 place = placeOf(man);
    const float push = strongestPush(*man), drift = highestDrift(*man);
    man->speed.x = steered(man->speed.x, man->landing.x - place.x, seconds, push, drift);
    man->speed.z = steered(man->speed.z, man->landing.z - place.z, seconds, push, drift);
}

void killed(Paratrooper* man) {
    call(exe::fn::planes::onKilledInScript, man);
    if (man->parachute) leaveWorld(man->parachute.get(), Cause::Removed);
    man->parachute.address = 0;
    if (man->garrison) call(exe::fn::units::leaveGarrison, man->garrison, {man});
}
Paratrooper* make(UnitClass* type, u32 parent) {
    auto* man = create<Paratrooper>(kBytes, exe::fn::units::paratrooper, parent);
    if (man) setRef(man->type, type);
    return man;
}
void twoNos(const Entity*, u8* first, u8* second) { *first = *second = 0; }            // ? a question about guns that men never answer with yes
}  // namespace

static x32::Rep rows[] = {
    {0x7ABB30, "units_paratroopers", "fall", GAME_MEMBER(fall)},
    {0x7AAE10, "units_paratroopers", "killed", GAME_MEMBER(killed)},
    {0x7AC4C0, "units_paratroopers", "make", GAME_MEMBER(make)},
    {0x7AB9D0, "units_paratroopers", "two_nos", GAME_MEMBER(twoNos)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_units_paratroopers() { return registered; }
}  // namespace units
