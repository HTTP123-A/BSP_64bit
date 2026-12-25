// land.cpp - tanks and trucks, and the convoys in which they drive along a road.
#include "../shared/owners.h"
#include "units.h"
#include "../exe/addresses.h"

namespace units { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace units {
namespace {
// ---- one vehicle
struct Convoy;
struct Vehicle : Unit {
    u8 unknown53C[0x1A0];
    Ref<void> gunners;
    u8 unknown6E0[0x4C];
    Array<Counted<Effect>> smoke;
    Ref<Convoy> convoy;
};
AT(Vehicle, gunners, 0x6DC); AT(Vehicle, smoke, 0x72C); AT(Vehicle, convoy, 0x738);
constexpr u32 kVehicleBytes = 0x740, kGunnerBytes = 0x558, kTurretsAt = 0x310, kClassAgainAt = 0x354;
constexpr int kStartGunners = 1;
constexpr s32 kGuest = 2;
enum SceneState : s32 { kPlaced = 1 };

const Entity* effectNode(const Vehicle* vehicle) { return reinterpret_cast<const Entity*>(static_cast<uintptr_t>(x32::m32(addressOf(vehicle) + 0x4A4))); }
void initialize(Vehicle* vehicle) {
    call(exe::fn::units::initializeScene, vehicle);
    const bool isPlaced = vehicle->scene && vehicle->scene->state == kPlaced;
    if (isPlaced && vehicle->sessionNumber && owners::game<Ref<Game>>().get()->sessionMode != kGuest) {
        if (void* memory = allocate(kGunnerBytes)) {
            setRef(vehicle->gunners, call<void*>(exe::fn::units::gunners, memory));
            callVirtual(vehicle->gunners.get(), kStartGunners, {addressOf(vehicle) + kTurretsAt});
        }
    }
    const UnitClass& type = *vehicle->type.get();
    if (!type.smoke) return;
    for (const Vec3& place : type.smokePlaces) {
        Counted<Effect> smoke = startSmoke(type.smoke.get(), effectNode(vehicle), place);
        if (smoke) vehicle->smoke.append(smoke);
        smoke.set(nullptr);
    }
}
void vehicleDestroyed(Vehicle* vehicle) {
    if (vehicle->cause == Cause::Destroyed) explode(vehicle, vehicle->type.get());
    call(exe::fn::planes::unitLost, vehicle);
    stopEffects(vehicle->smoke);
    leaveWorld(vehicle, vehicle->cause);
}
Vehicle* makeVehicle(UnitClass* type, u32 parent) {
    auto* vehicle = create<Vehicle>(kVehicleBytes, exe::fn::units::landVehicle, parent);
    if (!vehicle) return nullptr;
    vehicle->type.set(type);
    x32::m32(addressOf(vehicle) + kClassAgainAt) = addressOf(type);       // ?
    return vehicle;
}

// ---- a convoy: its place is a length of road, the vehicles stand behind one another
struct Road { u8 unknown00[0x28]; float length; };
struct Convoy : Entity {                                                  // ? the fields up to alongSaved share their room with Entity in another meaning
    u8 unknown178[0x1EC];
    float oneHealth;                                                      // ? more than 0: the health of the first vehicle stands for all
    u8 unknown368[0x2C];
    Vector<Ref<Vehicle>> vehicles;
    u8 unknown3A4[0x14];
    s32 startCount, count;
};
AT(Convoy, oneHealth, 0x364); AT(Convoy, vehicles, 0x394); AT(Convoy, startCount, 0x3B8); AT(Convoy, count, 0x3BC);
struct Drive {                                                            // the part of a convoy that drives along the road
    u8 unknown00[0x34];
    Ref<Road> road;
    u8 unknown38[0x20];
    float speed;
    u8 unknown5C[0x3C];
    u8 stands, goesBack, unknown9A[2];
    float along, alongSaved, driven;                                      // metres
    static constexpr u32 kAt = 0x310;                                     // in the convoy
    float step(float seconds) const { return seconds * speed * (goesBack ? -1.0f : 1.0f); }
};
AT(Drive, road, 0x34); AT(Drive, speed, 0x58); AT(Drive, stands, 0x98); AT(Drive, along, 0x9C); AT(Drive, driven, 0xA4);

float healthOf(const Vehicle* vehicle) { return vehicle ? callFloat(exe::fn::entity::health, vehicle) : 0.0f; }
float health(const Convoy* convoy) {                                      // 0 .. 1, lost vehicles count as 0
    if (convoy->vehicles.isEmpty()) return 0.0f;
    if (convoy->oneHealth > 0.0f) return healthOf(convoy->vehicles[0].get());
    float sum = 0.0f;
    for (const Ref<Vehicle>& vehicle : convoy->vehicles) sum += healthOf(vehicle.get());
    return convoy->startCount > 0 ? sum / static_cast<float>(convoy->startCount) : 0.0f;
}
void vehicleLost(Convoy* convoy, const Vehicle* lost) {
    const u32 wanted = addressOf(lost);                                   // as 7422A0: the checked iterator of the library, until last (read at every step)
    convoy->vehicles.walkChecked([&](Ref<Vehicle>& vehicle) {
        if (vehicle.address != wanted) return false;
        vehicle.address = 0;
        --convoy->count;
        return true;
    });
    if (convoy->count == 0) leaveWorld(convoy, Cause::Removed);
}
void vehicleKilled(Vehicle* vehicle) {
    if (vehicle->convoy) vehicleLost(vehicle->convoy.get(), vehicle);
    call(exe::fn::units::sceneHandleGone, vehicle);
}
void drive(Drive* convoy, float seconds) {                                // the road is a ring
    if (!convoy->road) return;                                            // memreview: its "Path" is no path of the scene (said once by 7420B0): it stays where it is
    if (const float length = convoy->road->length; !convoy->stands && length > 0.0f) {   // a road of one point has no length: the laps never ended
        convoy->along += convoy->step(seconds);
        // Each lap rounds the distance back to float.
        while (convoy->along < 0.0f) convoy->along += length;
        while (convoy->along >= length) convoy->along -= length;
        convoy->driven += seconds * std::fabs(convoy->speed);
    }
    call(exe::fn::units::placeConvoy, addressOf(convoy) - Drive::kAt);
}
void keepPlace(Drive* convoy) { convoy->alongSaved = convoy->along; }
void drawBetweenSteps(Drive* convoy, float seconds) { if (!convoy->stands) convoy->along = convoy->alongSaved + convoy->step(seconds); }

// the mission file names up to four classes: "Type1" .. "Type4", each a list with a "Type"
void loadClasses(const Properties* said) {
    for (const char* name : {"Type1", "Type2", "Type3", "Type4"})
        if (const Properties* one = said->list(name))
            if (const s32 type = one->number("Type", 0); type > 0) classOf(type);
}

// ---- a target on land that only counts its damage ("health" of a whole area)
struct HitTarget : Entity {
    u8 unknown178[0x10];
    Ref<struct HitTargetClass> type;
    float damage;
};
struct HitTargetClass { u8 unknown00[0x28]; Ref<UnitClass> looks; };      // ? armour and explosion are those of a unit class
AT(HitTarget, type, 0x188); AT(HitTarget, damage, 0x18C); AT(HitTargetClass, looks, 0x28);
struct Hit { u8 unknown00[0x34]; s32 part; };                             // -1: no part was named
constexpr float kDamageOfEnd = 100.0f;
float armourOf(const UnitClass* type) { return global<float>(addressOf(type) + 0x4C); }
float goneSince(const HitTarget* target) { return global<float>(addressOf(target) + 0x150); }
bool takeHit(HitTarget* target, const Hit* hit) {
    if (goneSince(target) > 0.0f) return true;                            // ?
    UnitClass* type = target->type->looks.get();
    s32 worst = 0;
    const float damage = hit->part == -1 ? callFloat(exe::fn::units::worstPart, hit, {&worst, armourOf(type)}) : callFloat(exe::fn::ship::rollFromTorpedo, hit, {armourOf(type)});
    if (damage <= 0.0f) return true;
    target->damage += damage;
    if (target->damage < kDamageOfEnd) return true;
    explode(target, type);
    leaveWorld(target, Cause::Destroyed);
    return true;
}
}  // namespace

static x32::Rep rows[] = {
    {0x74D800, "units_land", "initialize", GAME_MEMBER(initialize)},
    {0x74DB70, "units_land", "vehicle_destroyed", GAME_MEMBER(vehicleDestroyed)},
    {0x74DF10, "units_land", "make_vehicle", GAME_MEMBER(makeVehicle)},
    {0x74CD10, "units_land", "vehicle_killed", GAME_MEMBER(vehicleKilled)},
    {0x742940, "units_land", "health", GAME_MEMBER(health)},
    {0x7422A0, "units_land", "vehicle_lost", GAME_MEMBER(vehicleLost)},
    {0x743060, "units_land", "drive", GAME_MEMBER(drive)},
    {0x7410B0, "units_land", "keep_place", GAME_MEMBER(keepPlace)},
    {0x7410C0, "units_land", "draw_between_steps", GAME_MEMBER(drawBetweenSteps)},
    {0x4EE300, "units_land", "load_classes", GAME_MEMBER(loadClasses)},
    {0x47A660, "units_land", "take_hit", GAME_MEMBER(takeHit)},
};
static const bool registered = install(rows);
extern "C" int x64_keep_units_land() { return registered; }
}  // namespace units
