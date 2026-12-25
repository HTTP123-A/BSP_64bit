// permissions.cpp - small questions and settings of a unit's orders (its director), and the message that tells other computers about them.
#include "../director/director_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::permissions {
namespace calls {
using namespace weapons::calls;
}  // namespace calls
namespace {
u32 setPathPoint(const Director* d, s32 point) { return call(exe::fn::path::setCursor, d->orders().paths[0]->cursor, {point}); }
u32* pathCursorOf(UserPath* path) { return path->cursor; }
u32 activeTarget(const Director* d) { return callVirtual(d, 6); }
float cruiseSteerOrHeading(const Director* d) { return director::shipSettingsOf(d).cruiseSteerOrHeading; }
float cruiseThrust(const Director* d) { return director::shipSettingsOf(d).cruiseThrust; }
u32 cruiseIsHeading(const Director* d) { return director::shipSettingsOf(d).cruiseIsHeading; }
bool movesByOrderOnly(const Director* d) { return director::settingsOf(d).mayMove == 0; }
void setFreedom(Director* d, s32 holdsPosition) {                         // it may always fire
    callVirtual(d, 16, {1});
    callVirtual(d, 17, {holdsPosition == 0});
}
void moveStepPart(void* step, void* owner) { call(exe::fn::step::move, owner, {step}); }                                                // ?
bool isNone(const void*, s32 stance) { return stance == 0; }
struct GunBot { u8 unknown00[0x10]; u8 isRetired, isBusy; };              // ? words
void retire(GunBot* bot) { bot->isRetired = 1; bot->isBusy = 0; }
const OrderObject* orderOfUnit(const void* unit) { return currentOrder(reinterpret_cast<const Ref<Director>*>(static_cast<const u8*>(unit) + 0x738)->get()); }

// what another computer gets to know about every director
struct Told { u8 bytes[0x18]; };
struct BaseMessage {
    u32 table;
    u8 mayFire, mayMove, unknown06[2];
    u32 flags;
    s32 active;
    Told queued, direct;
};
static_assert(sizeof(BaseMessage) == 0x40);
BaseMessage* tellBase(BaseMessage* m, const Director* d) {
    const auto& may = director::settingsOf(d);
    m->table = exe::var::rdata::rdata_CFDB90;
    m->mayFire = may.mayFire;
    m->mayMove = may.mayMove;
    m->flags = may.orderFlags;
    m->active = director::progressOf(d).active;
    OrderSlot &queued = d->orders().slots[0], &direct = d->orders().override;
    call(exe::fn::ai::BSP_CommandTargetDescriptor_Build, &m->queued, {queued.order, LentTarget(queued.target).get()});
    call(exe::fn::ai::BSP_CommandTargetDescriptor_Build, &m->direct, {direct.order, LentTarget(direct.target).get()});
    return m;
}

// what another computer gets to know about a ship's director
struct StateMessage {
    u32 table;
    u8 unknown04[0x3C];
    u8 artilleryEnabled, aaEnabled, torpedoEnabled, depthChargeEnabled, torpedoAvoidance, shipAvoidance, landAvoidance, cruiseIsHeading;
    float cruiseSteerOrHeading, cruiseThrust;
};
FIELD_AT(StateMessage, artilleryEnabled, 0x40);
StateMessage* tell(StateMessage* m, const Director* d) {
    tellBase(reinterpret_cast<BaseMessage*>(m), d);
    m->table = exe::vtable::DirectorStateMessage;
    const auto& may = director::settingsOf(d);
    const auto& ship = director::shipSettingsOf(d);
    m->artilleryEnabled = may.artillery; m->aaEnabled = may.antiAir; m->torpedoEnabled = may.torpedoes; m->depthChargeEnabled = may.depthCharges;
    m->torpedoAvoidance = ship.avoidsTorpedoes; m->shipAvoidance = ship.avoidsShips; m->landAvoidance = ship.avoidsLand;
    m->cruiseIsHeading = ship.cruiseIsHeading;
    m->cruiseSteerOrHeading = ship.cruiseSteerOrHeading;
    m->cruiseThrust = ship.cruiseThrust;
    return m;
}
void hear(const StateMessage* m, Director* d) {
    call(exe::fn::director::applyBase, m, {d});
    auto& may = director::settingsOf(d);
    may.artillery = m->artilleryEnabled; may.antiAir = m->aaEnabled; may.torpedoes = m->torpedoEnabled; may.depthCharges = m->depthChargeEnabled;
}
// a director of a ship takes these, too
u32 hearOfShip(const StateMessage* m, Director* d) {
    hear(m, d);
    auto& ship = director::shipSettingsOf(d);
    ship.avoidsTorpedoes = m->torpedoAvoidance; ship.avoidsShips = m->shipAvoidance; ship.avoidsLand = m->landAvoidance;
    ship.cruiseIsHeading = m->cruiseIsHeading;
    ship.cruiseSteerOrHeading = m->cruiseSteerOrHeading;
    ship.cruiseThrust = m->cruiseThrust;
    return m->cruiseIsHeading;
}

// which kind of unit each kind of gun fires at first: from lists of kinds to a rank for each kind, 0 = never
constexpr int kGunCategories = 12, kUnitKinds = 97;
void rankTargets() {
    const auto& order = global<s32[kGunCategories][kUnitKinds]>(exe::var::targetOrders);
    auto& rank = global<s32[kGunCategories][kUnitKinds]>(exe::var::targetRanks);
    for (int gun = 0; gun < kGunCategories; ++gun) {
        for (s32& r : rank[gun]) r = 0;
        s32 next = 1;
        // kind 97 (row 0 of the exe's table) is one past the row: the exe wrote rank[gun + 1][0], which the next row's clearing undoes; skipped
        for (const s32 kind : order[gun]) if (kind > 0 && kind < kUnitKinds) rank[gun][kind] = next++; else if (kind != 0) ++next;
    }
}

extern "C" const x32::Fn k3a_0071C0B0 = (GAME_MEMBER(setPathPoint)); extern "C" void k3_0071C0B0(x32::Cpu& c) { k3a_0071C0B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007214C0 = (GAME_MEMBER(tell)); extern "C" void k3_007214C0(x32::Cpu& c) { k3a_007214C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00721280 = (GAME_MEMBER(tellBase)); extern "C" void k3_00721280(x32::Cpu& c) { k3a_00721280(c); }   // K3 direct target
#define ROW(ADDRESS, NAME, F) {ADDRESS, "weapon_permissions", NAME, GAME_MEMBER(F)}
x32::Rep rows[] = {
    {0x71C0B0, "weapon_permissions", "setPathPoint", k3a_0071C0B0}, ROW(0x71BDB0, "pathCursorOf", pathCursorOf), ROW(0x71D550, "activeTarget", activeTarget), ROW(0x8356B0, "cruiseSteerOrHeading", cruiseSteerOrHeading),
    ROW(0x8356F0, "cruiseThrust", cruiseThrust), ROW(0x8356C0, "cruiseIsHeading", cruiseIsHeading), ROW(0x835700, "movesByOrderOnly", movesByOrderOnly), ROW(0x835710, "setFreedom", setFreedom),
    ROW(0x71C470, "moveStepPart", moveStepPart), ROW(0x71C480, "isNone", isNone), ROW(0x71C4A0, "retire", retire), ROW(0x80E1B0, "orderOfUnit", orderOfUnit),
    {0x7214C0, "weapon_permissions", "tell", k3a_007214C0}, ROW(0x721980, "hear", hear), ROW(0x7219C0, "hearOfShip", hearOfShip), {0x721280, "weapon_permissions", "tellBase", k3a_00721280},
    ROW(0x8356D0, "cruiseSteerOrHeading2", cruiseSteerOrHeading), ROW(0x8356E0, "cruiseSteerOrHeading3", cruiseSteerOrHeading), {0x727BD0, "weapon_permissions", "rankTargets", GAME_STDCALL(rankTargets)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace weapons::permissions
