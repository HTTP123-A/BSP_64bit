// families.cpp - the kinds of ships and buildings as classes: what each one is (the same numbers name the lists of the world), how it begins and ends.
#include "ship_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace ships {
namespace {
// ---- what a unit is. It stands in one list of the world for each of its kinds, behind those of all things (0, 1)
template <class... KINDS> bool isOneOf(s32 asked, KINDS... kinds) { return ((asked == static_cast<s32>(kinds)) || ...); }
s32 classOf(const Unit* unit) { return *reinterpret_cast<const s32*>(reinterpret_cast<const u8*>(unit) + 0xC4); }
World* worldOf(const Unit* unit) { return reinterpret_cast<const Ref<World>*>(reinterpret_cast<const u8*>(unit) + 0x30)->get(); }
void leaveList(Unit* unit, s32 kind) {
    UnitList& list = worldOf(unit)->lists[kind];
    for (UnitNode* node = list.last.get(); node; node = node->previous.get())
        if (node->unit.get() == unit) return removeFrom(list, node);
}
template <s32... KINDS> struct Family {
    static s32 is(const Unit* unit, s32 asked) { return isOneOf(asked, 0, 1, KINDS..., classOf(unit)); }
    static void enter(Unit* unit) {
        thiscall<void, exe::fn::entity::enterWorld>(unit);
        (addTo(worldOf(unit)->lists[KINDS], unit), ...);
    }
};
template <u32 COMMON, s32... KINDS> void leave(Unit* unit) {                 // COMMON: the game's function for the kinds that the base class has
    thiscall<void, COMMON>(unit);
    (leaveList(unit, KINDS), ...);
}
enum : s32 { kNetworked = 2, kVehicle = 4, kWithHealth = 5, kShip = 6, kDestroyer = 7, kSubmarine = 8, kCruiser = 10, kCargo = 11, kLandingShip = 12, kBattleship = 13, kFort = 27,
             kLandingPoint = 29, kBullet = 41, kBomb = 42, kDummy = 45, kDummySubmarine = 48, kShipyard = 70 };
using AnyShip = Family<kNetworked, kVehicle, kWithHealth, kShip>;
template <s32 KIND> using ShipFamily = Family<kNetworked, kVehicle, kWithHealth, kShip, KIND>;
template <s32 KIND> using BuildingFamily = Family<kNetworked, kVehicle, kWithHealth, KIND>;
using DummyFamily = Family<kNetworked, kBomb, kDummy, kDummySubmarine>;
using PointFamily = Family<kLandingPoint>;
template <s32... KINDS> s32 isClass(const void*, s32 asked) { return isOneOf(asked, KINDS...); }       // the same question to the class of a unit

// ---- beginning and end. The memory is empty, so only what is not 0 is set
void setTables(Ship* ship, const Tables& t, s32 kind) {
    const auto at = [ship](u32 offset) -> u32& { return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(ship) + offset); };
    at(0) = t.at000; at(0x10) = t.at010; at(0x24) = t.at024; at(0x170) = t.at170; at(0x1E4) = t.at1E4; at(0x310) = t.at310; at(0x38C) = t.at38C; at(0x72C) = t.at72C;
    at(0xC4) = static_cast<u32>(kind);
}
template <const Tables& TABLES, s32 KIND> Ship* construct(Ship* ship, void* description) {
    constructShip(ship, description);
    setTables(ship, TABLES, KIND);
    return ship;
}
Submarine* constructSubmarine(Submarine* s, void* description) {
    construct<kSubmarineTables, kSubmarine>(s, description);
    s->periscopeWake.address = 0;
    s->air = 1.0f;
    s->airIsUnlimited = s->needsAir = s->periscopeIsForced = 0;
    s->soundingStep = 0;
    s->unknown1274 = 0.0f;
    return s;
}
void destructSubmarine(Submarine* s) {
    s->periscopeWake.set(nullptr);
    destructShip(s);
}
AirBasePart* airBaseOf(Ship* ship) { return reinterpret_cast<AirBasePart*>(reinterpret_cast<u8*>(ship) + 0x1188); }
Ship* constructMotherShip(Ship* ship, void* description) {
    constructShip(ship, description);
    constructAirBase(airBaseOf(ship), ship);
    setTables(ship, kMotherShipTables, static_cast<s32>(Kind::AirfieldShip));
    airBaseOf(ship)->unknown20 = 1;
    return ship;
}
void destructMotherShip(Ship* ship) {
    destructAirBase(airBaseOf(ship));
    destructShip(ship);
}
Ship* constructShipyard(Ship* yard, void* description) {
    constructBuilding(yard, description);
    setTables(yard, kShipyardTables, kShipyard);
    for (u32 offset : {0x774u, 0x784u, 0x794u}) std::memset(reinterpret_cast<u8*>(yard) + offset, 0, 12);     // three empty lists: stock, hangars, slots
    return yard;
}
template <u32 SIZE, u32 CONSTRUCTOR> Ship* create(const BuildingClass* kind, void* description) {
    void* const memory = allocate(SIZE);
    if (!memory) return nullptr;
    std::memset(memory, 0, SIZE);
    auto* const ship = thiscall<Ship*, CONSTRUCTOR>(memory, description);
    setClass(ship, kind);
    ship->vehicleClass.address = game::addressOf(kind);
    return ship;
}
template <u32 SIZE, u32 CONSTRUCTOR> void createBody(Ship* ship) {
    void* const memory = game::allocate(SIZE);
    if (memory) thiscall<void, CONSTRUCTOR>(memory, ship);
    setRef(ship->body, memory);
}

// ---- small differences between the classes
u32 surfaceLayer(const Ship* ship) { return ship->shipClass->navigationLayers[kSurface]; }
u32 surfaceGroup(const Ship* ship) { return thiscall<u32, ::game::exe::fn::ship::createBody>(ship->shipClass.get(), kSurface); }
struct LandingShipState { union { FIELD(0x1200, Ref<void>, landingPlace); FIELD(0x1214, Vec3, rampDown); FIELD(0x1220, Vec3, rampUp); }; };
bool boatLands(LandingShipState* boat) { return !boat->landingPlace && thiscall<bool, ::game::exe::fn::landingShip::mayLand>(boat, 0); }
s32 isFastBoat(Ship* boat) { return boat->shipClass->length < 80.0f && speed(boat) > 3.0f; }        // metres, metres per second
Vec3* rampPoint(const LandingShipState* boat, Vec3* out, u8 isDown) { *out = isDown ? boat->rampDown : boat->rampUp; return out; }

x32::Rep rows[] = {
    {0x853050, "ship_families", "isSubmarine", GAME_MEMBER(ShipFamily<kSubmarine>::is)},
    {0x6FF8E0, "ship_families", "isDummySubmarine", GAME_MEMBER(DummyFamily::is)},
    {0x846C00, "ship_families", "isShipyard", GAME_MEMBER(BuildingFamily<kShipyard>::is)},
    {0x4E9620, "ship_families", "isLandingPoint", GAME_MEMBER(PointFamily::is)},
    {0x6EA8B0, "ship_families", "isDummySubmarineClass", GAME_MEMBER((isClass<kSubmarine, kDummySubmarine, kBomb, kBullet>))},
    {0x749030, "ship_families", "isFortClass", GAME_MEMBER((isClass<kFort, kWithHealth, kVehicle>))},
    {0x95FFA0, "ship_families", "isShipyardClass", GAME_MEMBER((isClass<kShipyard, kWithHealth, kVehicle>))},
    {0x9635E0, "ship_families", "isShipClass", GAME_MEMBER((isClass<kShip, kWithHealth, kVehicle>))},
    {0x963BF0, "ship_families", "isCruiserClass", GAME_MEMBER((isClass<kCruiser, kShip, kWithHealth, kVehicle>))},
    {0x963C80, "ship_families", "isLandingShipClass", GAME_MEMBER((isClass<kLandingShip, kShip, kWithHealth, kVehicle>))},
    {0x963D00, "ship_families", "isCargoClass", GAME_MEMBER((isClass<kCargo, kShip, kWithHealth, kVehicle>))},
    {0x963E10, "ship_families", "isSubmarineClass", GAME_MEMBER((isClass<kSubmarine, kShip, kWithHealth, kVehicle>))},
    {0x6DFF80, "ship_families", "enterShip", GAME_MEMBER(AnyShip::enter)},
    {0x853090, "ship_families", "enterSubmarine", GAME_MEMBER(ShipFamily<kSubmarine>::enter)},
    {0x6EB410, "ship_families", "enterCargo", GAME_MEMBER(ShipFamily<kCargo>::enter)},
    {0x6FB4C0, "ship_families", "enterCruiser", GAME_MEMBER(ShipFamily<kCruiser>::enter)},
    {0x6FE620, "ship_families", "enterDestroyer", GAME_MEMBER(ShipFamily<kDestroyer>::enter)},
    {0x74BCD0, "ship_families", "enterLandingShip", GAME_MEMBER(ShipFamily<kLandingShip>::enter)},
    {0x6FF970, "ship_families", "enterDummySubmarine", GAME_MEMBER(DummyFamily::enter)},
    {0x6F59B0, "ship_families", "enterFort", GAME_MEMBER(BuildingFamily<kFort>::enter)},
    {0x846CF0, "ship_families", "enterShipyard", GAME_MEMBER(BuildingFamily<kShipyard>::enter)},
    {0x4E9670, "ship_families", "enterLandingPoint", GAME_MEMBER(PointFamily::enter)},
    {0x4F1870, "ship_families", "enterNetworked", GAME_MEMBER(Family<kNetworked>::enter)},
    {0x8530E0, "ship_families", "leaveSubmarine", GAME_MEMBER((leave<exe::fn::ship::leaves, kSubmarine>))},
    {0x6EB460, "ship_families", "leaveCargo", GAME_MEMBER((leave<exe::fn::ship::leaves, kCargo>))},
    {0x6FB510, "ship_families", "leaveCruiser", GAME_MEMBER((leave<exe::fn::ship::leaves, kCruiser>))},
    {0x6FE670, "ship_families", "leaveDestroyer", GAME_MEMBER((leave<exe::fn::ship::leaves, kDestroyer>))},
    {0x74BD20, "ship_families", "leaveLandingShip", GAME_MEMBER((leave<exe::fn::ship::leaves, kLandingShip>))},
    {0x6FF9C0, "ship_families", "leaveDummySubmarine", GAME_MEMBER((leave<exe::fn::ordnance::leaves, kDummy, kDummySubmarine>))},
    {0x6F59F0, "ship_families", "leaveFort", GAME_MEMBER((leave<exe::fn::worldList::leaveListsOfBuilding, kWithHealth, kFort>))},
    {0x846D30, "ship_families", "leaveShipyard", GAME_MEMBER((leave<exe::fn::worldList::leaveListsOfBuilding, kWithHealth, kShipyard>))},
    {0x6D36A0, "ship_families", "leaveWithHealth", GAME_MEMBER((leave<exe::fn::worldList::leaveListsOfBuilding, kWithHealth>))},
    {0x4E9690, "ship_families", "leaveLandingPoint", GAME_MEMBER((leave<exe::fn::entity::leaveWorld, kLandingPoint>))},
    {0x4F1890, "ship_families", "leaveNetworked", GAME_MEMBER((leave<exe::fn::entity::leaveWorld, kNetworked>))},
    {0x852F10, "ship_families", "constructSubmarine", GAME_MEMBER(constructSubmarine)},
    {0x853110, "ship_families", "destructSubmarine", GAME_MEMBER(destructSubmarine)},
    {0x6DFC90, "ship_families", "constructBattleship", GAME_MEMBER((construct<kBattleshipTables, kBattleship>))},
    {0x6EB160, "ship_families", "constructCargo", GAME_MEMBER((construct<kCargoTables, kCargo>))},
    {0x6FB300, "ship_families", "constructCruiser", GAME_MEMBER((construct<kCruiserTables, kCruiser>))},
    {0x6FE460, "ship_families", "constructDestroyer", GAME_MEMBER((construct<kDestroyerTables, kDestroyer>))},
    {0x74BB00, "ship_families", "constructLandingShip", GAME_MEMBER((construct<kLandingShipTables, kLandingShip>))},
    {0x758550, "ship_families", "constructMotherShip", GAME_MEMBER(constructMotherShip)},
    {0x758150, "ship_families", "destructMotherShip", GAME_MEMBER(destructMotherShip)},
    {0x848080, "ship_families", "constructShipyard", GAME_MEMBER(constructShipyard)},
    {0x8531A0, "ship_families", "createSubmarine", GAME_MEMBER((create<0x1288, 0x852F10>))},
    {0x6EB290, "ship_families", "createCargo", GAME_MEMBER((create<0x118C, 0x6EB160>))},
    {0x6FB430, "ship_families", "createCruiser", GAME_MEMBER((create<0x1188, 0x6FB300>))},
    {0x6FE590, "ship_families", "createDestroyer", GAME_MEMBER((create<0x1188, 0x6FE460>))},
    {0x74BE00, "ship_families", "createLandingShip", GAME_MEMBER((create<0x122C, 0x74BB00>))},
    {0x758D30, "ship_families", "createMotherShip", GAME_MEMBER((create<0x12C8, 0x758550>))},
    {0x80DEC0, "ship_families", "createShipBody", GAME_MEMBER((createBody<0x390, exe::fn::unitLife::shipBody>))},
    {0x749790, "ship_families", "createLandingShipBody", GAME_MEMBER((createBody<0x390, exe::fn::unitLife::landingShipBody>))},
    {0x857C20, "ship_families", "createSubmarineBody", GAME_MEMBER((createBody<0x394, exe::fn::unitLife::submarineBody>))},
    {0x6DFD80, "ship_families", "surfaceLayer", GAME_MEMBER(surfaceLayer)},
    {0x6DFD90, "ship_families", "surfaceGroup", GAME_MEMBER(surfaceGroup)},
    {0x749810, "ship_families", "boatLands", GAME_MEMBER(boatLands)},
    {0x74BBD0, "ship_families", "isFastBoat", GAME_MEMBER(isFastBoat)},
    {0x74BCA0, "ship_families", "rampPoint", GAME_MEMBER(rampPoint)},
};
extern "C" const x32::Fn k3a_00848080 = GAME_MEMBER(constructShipyard); extern "C" void k3_00848080(x32::Cpu& c) { k3a_00848080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00853110 = GAME_MEMBER(destructSubmarine); extern "C" void k3_00853110(x32::Cpu& c) { k3a_00853110(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
extern "C" const x32::Fn k3a_006DFC90 = GAME_MEMBER((::ships::construct<::ships::kBattleshipTables, ::ships::kBattleship>));   /* the row's own adapter (the undecorated MSVC name is not C++: g++ refuses it) */ extern "C" void k3_006DFC90(x32::Cpu& c) { k3a_006DFC90(c); }   // K3 direct target (batch 6: adapter of this module)
