// units.h - the fields of units, ships and the world that the commander reads. The memory is the game's: AT checks the places. "?" = guessed from its use.
#pragma once
#include "../shared/containers.h"
#include "../shared/limits.h"
#include "../exe/addresses.h"
#include "own/ships/role_state.h"

namespace game::ai {
using s8 = int8_t;
constexpr float kPi = 3.14159265f;
struct Point { float x, y; };                                                // on the map: x = east, y = north (the game's z)

// what isKind() asks for. The number in classId says what a unit is exactly, kShip and the like stand for all that are one
enum UnitKind : s32 { kVehicle = 5, kShip = 6, kPlane = 0xF, kSquadron = 0x18, kFort = 0x1B, kHeadquarters = 0x1C, kCoastGun = 0x45, kAirfield = 0x46 };                                // ? the last two
enum ClassId : s32 {
    kOtherShip = 6, kDestroyer = 7, kSubmarine = 8, kMotherShip = 9, kCruiser = 10, kCargo = 11, kLandingShip = 12, kBattleShip = 13, kTorpedoBoat = 14, kOtherPlane = 15, kFighter = 16,
    kDiveBomber = 17, kTorpedoBomber = 18, kLevelBomber = 19, kReconPlaneSmall = 21, kReconPlaneLarge = 22, kKamikaze = 23, kLandfort = 27, kCommandBuilding = 28
};

struct Group;
struct Formation { u8 unknown00[0x14]; Ref<struct Unit> leader; u8 unknown18[0x4E0]; s32 count; };                      // ?
AT(Formation, count, 0x4F8);
struct Unit {
    u32 table;
    u8 unknown004[0x40];
    Ref<Unit> nextPart, firstPart;                                           // weapons and other parts of one unit
    u8 unknown04C[8];
    s32 side;                                                                // 0, 1; more = neutral
    u32 unknown058;
    u8 inWorld, dead, removed, unknown05F, dying;                            // ? the three ways of being gone
    u8 unknown061[0x47];
    float wantedHeight;                                                      // ? of a submarine
    u8 unknown0AC[0x18];
    s32 classId;
    u8 poseIsFresh, unknown0C9[3];
    float axes[2][4];                                                        // where it stands, a matrix by rows
    Vec3 nose;
    float unknown0F8;
    Vec3 place;                                                              // use positionOf()
    u8 unknown108[0x64];
    Ref<Group> group;
    u32 typeTable;                                                           // ? object inside the unit; its function 0 answers the number of the vehicle class
    u16 id;
    u8 unknown176[0xA];
    s32 party;                                                               // 0 .. 7, 8 = nobody
    u8 unknown184, unknown185[0x2B];
    s32 leadingParty;                                                        // ? whose player steers it
    u8 unknown1B4[0x20], isProtected, unknown1D5[0xAF];                       // ? isProtected: of a base
    u8 movedGroup[4];                                                        // +284 lives in units::RoleState::group (ships/role_state.h): formationOf()
    u8 unknown288[0x7C];
    u8 movedCost[4];                                                         // +304 lives in units::RoleState::cost (ships/role_state.h)
    u8 movedSellTime[4];                                                     // +308 lives in units::RoleState::sellTime (ships/role_state.h)
    bool isActive() const { return inWorld != 0 && dead == 0 && dying == 0 && removed == 0; }
};
AT(Unit, nextPart, 0x44); AT(Unit, leadingParty, 0x1B0); AT(Unit, isProtected, 0x1D4); AT(Unit, side, 0x54); AT(Unit, inWorld, 0x5C); AT(Unit, dying, 0x60); AT(Unit, wantedHeight, 0xA8); AT(Unit, classId, 0xC4); AT(Unit, poseIsFresh, 0xC8); AT(Unit, axes, 0xCC); AT(Unit, nose, 0xEC); AT(Unit, place, 0xFC);
AT(Unit, group, 0x16C); AT(Unit, typeTable, 0x170); AT(Unit, party, 0x180); AT(Unit, movedGroup, 0x284);
inline Formation* formationOf(const Unit* unit) { return x32::gp<Formation>(::units::roleOf(unit).group); }   // the unit group (formation) of a unit, 0 = none

// a class of units. The fields up to ordnance stand in one place for all, the speeds only in planes and ships
struct VehicleClass {
    u32 table;
    u8 unknown004[0x120];
    s32 cost;                                                                // resource points
    u8 unknown128[0xC];
    Ref<void> ordnance;                                                      // ? what it carries when it is new
    u8 unknown138[0x50];
    float planeSpeed;
    u8 unknown18C[0x374];
    float shipSpeed;
    u8 unknown504[0x304];
    u8 isHeavyCruiser;                                                       // ?
};
AT(VehicleClass, cost, 0x124); AT(VehicleClass, ordnance, 0x134); AT(VehicleClass, planeSpeed, 0x188); AT(VehicleClass, shipSpeed, 0x500); AT(VehicleClass, isHeavyCruiser, 0x808);

struct SquadronClass { u8 unknown000[0x188]; float cruiseSpeed; };
struct Squadron : Unit {
    u8 unknown30C[0x50];
    Ref<SquadronClass> type;
    u8 unknown360, isLeaving;                                                // ? the order to go home runs
    u8 unknown362[7], hasDropped;                                            // ?
    u8 unknown36A[6];
    s32 unknown370;
    u8 unknown374[0x3C];
    u8 isLanding, unknown3B1[0x1B];                                          // ?
    s32 planeCount;
    Ref<Unit> planes[5];
};
AT(Squadron, type, 0x35C); AT(Squadron, isLeaving, 0x361); AT(Squadron, hasDropped, 0x369); AT(Squadron, unknown370, 0x370); AT(Squadron, isLanding, 0x3B0); AT(Squadron, planeCount, 0x3CC); AT(Squadron, planes, 0x3D0);

struct ShipClass { u32 table; u8 unknown004[0x6C]; s32 id; u8 unknown074[0x2C]; float length; u8 unknown0A4[0x45C]; float topSpeed, acceleration, braking; u8 unknown50C[0x18]; float turnAngle; u8 unknown528[0x38]; s32 zoneLayer; u8 unknown564[0x2A0]; float repairGoods; };          // ? the last one
AT(ShipClass, id, 0x70); AT(ShipClass, length, 0xA0); AT(ShipClass, topSpeed, 0x500); AT(ShipClass, acceleration, 0x504); AT(ShipClass, braking, 0x508); AT(ShipClass, turnAngle, 0x524); AT(ShipClass, zoneLayer, 0x560); AT(ShipClass, repairGoods, 0x804);
struct SpeedOrder { u8 unknown00[0x24]; float speed, isSet; };                // ? isSet: below 0 = no order
struct Bridge { u8 unknown0000[0x50]; Ref<Unit> unit; u8 unknown0054[0x2210]; Ref<void> bot; };        // ? who steers; bot = the computer, may be null
// the helm: what the captain wants, one order per step, in a ring (own/ships/ship_types.h has all of it)
constexpr s32 kHelmOrders = ::game::limits::kHelmOrders;
struct HelmOrder { float throttle, rudder; u8 unknown08[0x18]; };
static_assert(sizeof(HelmOrder) == 0x20);
struct Ship : Unit { u8 unknown30C[0x22C]; Ref<ShipClass> type; u8 unknown53C[0x1FC]; Ref<void> weaponSwitches; Ref<struct SpeedOrder> speedOrder; Ref<struct Bridge> bridge; u8 unknown744[0xF4]; HelmOrder helm[kHelmOrders]; s32 helmNow, helmNewest; float throttleLever; float unknown984; u8 unknown988[0xC]; float throttle, rudder; u8 unknown99C[0x2C]; float halfLength; float beam; u8 unknown9D0[0x648]; Ref<void> controller; };
AT(Ship, type, 0x538); AT(Ship, weaponSwitches, 0x738); AT(Ship, bridge, 0x740); AT(Ship, helm, 0x838); AT(Ship, helmNewest, 0x97C); AT(Ship, throttleLever, 0x980); AT(Ship, unknown984, 0x984); AT(Ship, throttle, 0x994); AT(Ship, halfLength, 0x9C8); AT(Ship, controller, 0x1018); AT(Bridge, bot, 0x2264);
enum Periscope : s32 { kScopeDown = 0, kScopeUp = 1, kScopeLocked = 2 };                                                // ? the last one: leave it alone
struct Submarine : Ship {
    u8 unknown101C[0x1E8];
    float scopeHeight;                                                       // the height at which the periscope reaches out of the water
    u8 unknown1208[0xC];
    s32 unknown1214;
    u8 unknown1218[0x14];
    s32 periscope;
    u8 unknown1230[0x38];
    s32 depthLevel;                                                          // 0 = on the surface .. 3
};
AT(Submarine, scopeHeight, 0x1204); AT(Submarine, unknown1214, 0x1214); AT(Submarine, periscope, 0x122C); AT(Submarine, depthLevel, 0x1268);
struct Headquarters : Unit { u8 unknown30C[0x34]; u8 bringsUnits; u8 unknown341[0x45F]; s32 captureRadius; u8 unknown7A4[0x20]; s32 gunRange; };       // ? the first one
AT(Headquarters, bringsUnits, 0x340); AT(Headquarters, captureRadius, 0x7A0); AT(Headquarters, gunRange, 0x7C4);
struct Plane : Unit { u8 unknown30C[0x6C8]; Ref<Unit> squadron; u8 unknown9D8[0x24C]; u8 unknownC24; u8 unknownC25[0x2F]; Ref<void> ordnance; };                         // ? the last one: what hangs under it
AT(Plane, squadron, 0x9D4); AT(Plane, unknownC24, 0xC24); AT(Plane, ordnance, 0xC54);

// what an order is about: a unit, a place or nothing
struct Target {
    u8 isUnit, isPlace;
    u16 unitId;
    Ref<Unit> unit;
    Vec3 place;
    float radius;
    static Target at(const Vec3& place) { return {0, 1, 0, {}, place, 0.0f}; }
    static Target of(Unit* unit) { return {1, 0, unit->id, {addressOf(unit)}, global<Vec3>(::game::exe::var::nowhere), 0.0f}; }
};
static_assert(sizeof(Target) == 0x18);

// ---- the world: one chain per kind of object
struct UnitNode { Ref<UnitNode> next, previous; Ref<Unit> unit; };
struct UnitChain {
    s32 count;
    Ref<UnitNode> last, first;
    struct Iterator {
        UnitNode* node;
        Unit* operator*() const { return node->unit.get(); }
        Iterator& operator++() { node = node->previous.get(); return *this; }
        bool operator!=(const Iterator& other) const { return node != other.node; }
    };
    Iterator begin() const { return {last.get()}; }                          // the newest unit first, as the game goes
    Iterator end() const { return {nullptr}; }
};
enum ChainKind : s32 { kAllUnits = 2, kCombatants = 5, kShips = 6, kSquadrons = 24, kForts = 27, kAllHeadquarters = 28 };     // ? the second: what endangers a place
struct World { u32 table; u8 unknown004[0x14]; UnitChain chains[0x61]; };
AT(World, chains, 0x18);
struct Player { u8 unknown00[0x28]; s32 side, difficulty; };                 // difficulty 3 .. 5, less for a human ?
struct Game {
    u8 unknown0000[0x18CC];
    Ref<Player> players[8];
    s32 localPlayer;
    u8 unknown18F0[0xDC];
    Ref<World> world;
    u8 unknown19D0[0x614];
    s32 sessionMode;                                                         // 0 = alone, 1 = host, 2 = guest
    u8 unknown1FE8[0x1BC];
    Ref<void> sightings[8];                                                  // ? marked targets, per party
};
AT(Game, players, 0x18CC); AT(Game, localPlayer, 0x18EC); AT(Game, world, 0x19CC); AT(Game, sessionMode, 0x1FE4); AT(Game, sightings, 0x21A4);
}  // namespace game::ai
