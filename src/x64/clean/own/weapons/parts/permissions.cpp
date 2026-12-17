// permissions.cpp - small questions and settings of a unit's orders (its director), and the message that tells other computers about them.
#include "../director/director_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::permissions {
namespace calls {
using namespace weapons::calls;
}  // namespace calls
namespace {
u32 setPathPoint(const Director* d, s32 point) { return call(exe::fn::path::setCursor, d->paths[0]->cursor, {point}); }
u32* pathCursorOf(UserPath* path) { return path->cursor; }
u32 activeTarget(const Director* d) { return callVirtual(d, 6); }
float cruiseSteerOrHeading(const Director* d) { return d->cruiseSteerOrHeading; }
float cruiseThrust(const Director* d) { return d->cruiseThrust; }
u32 cruiseIsHeading(const Director* d) { return d->cruiseIsHeading; }
bool movesByOrderOnly(const Director* d) { return d->mayMove == 0; }
void setFreedom(Director* d, s32 holdsPosition) {                         // it may always fire
    callVirtual(d, 16, {1});
    callVirtual(d, 17, {holdsPosition == 0});
}
void moveStepPart(void* step, void* owner) { call(exe::fn::step::move, owner, {step}); }                                                // ?
bool isNone(const void*, s32 stance) { return stance == 0; }
struct GunBot { u8 unknown00[0x10]; u8 isRetired, isBusy; };              // ? words
void retire(GunBot* bot) { bot->isRetired = 1; bot->isBusy = 0; }
u32 currentOrder(const void* unit) { return call(exe::fn::director::currentOrder, *reinterpret_cast<const Ref<Director>*>(static_cast<const u8*>(unit) + 0x738)); }

// what another computer gets to know about a ship's director
struct StateMessage {
    u32 table;
    u8 unknown04[0x3C];
    u8 artilleryEnabled, aaEnabled, torpedoEnabled, depthChargeEnabled, torpedoAvoidance, shipAvoidance, landAvoidance, cruiseIsHeading;
    float cruiseSteerOrHeading, cruiseThrust;
};
FIELD_AT(StateMessage, artilleryEnabled, 0x40);
StateMessage* tell(StateMessage* m, const Director* d) {
    call(exe::fn::director::buildBase, m, {d});
    m->table = exe::vtable::DirectorStateMessage;
    m->artilleryEnabled = d->artilleryEnabled; m->aaEnabled = d->aaEnabled; m->torpedoEnabled = d->torpedoEnabled; m->depthChargeEnabled = d->depthChargeEnabled;
    m->torpedoAvoidance = d->torpedoAvoidance; m->shipAvoidance = d->shipAvoidance; m->landAvoidance = d->landAvoidance;
    m->cruiseIsHeading = d->cruiseIsHeading;
    m->cruiseSteerOrHeading = d->cruiseSteerOrHeading;
    m->cruiseThrust = d->cruiseThrust;
    return m;
}
void hear(const StateMessage* m, Director* d) {
    call(exe::fn::director::applyBase, m, {d});
    d->artilleryEnabled = m->artilleryEnabled; d->aaEnabled = m->aaEnabled; d->torpedoEnabled = m->torpedoEnabled; d->depthChargeEnabled = m->depthChargeEnabled;
}

// which kind of unit each kind of gun fires at first: from lists of kinds to a rank for each kind, 0 = never
constexpr int kGunCategories = 12, kUnitKinds = 97;
void rankTargets() {
    const auto& order = global<s32[kGunCategories][kUnitKinds]>(exe::var::targetOrders);
    auto& rank = global<s32[kGunCategories][kUnitKinds]>(exe::var::targetRanks);
    for (int gun = 0; gun < kGunCategories; ++gun) {
        for (s32& r : rank[gun]) r = 0;
        s32 next = 1;
        for (const s32 kind : order[gun]) if (kind != 0) rank[gun][kind] = next++;
    }
}

#define ROW(ADDRESS, NAME, F) {ADDRESS, "weapon_permissions", NAME, GAME_MEMBER(F)}
x32::Rep rows[] = {
    ROW(0x71C0B0, "setPathPoint", setPathPoint), ROW(0x71BDB0, "pathCursorOf", pathCursorOf), ROW(0x71D550, "activeTarget", activeTarget), ROW(0x8356B0, "cruiseSteerOrHeading", cruiseSteerOrHeading),
    ROW(0x8356F0, "cruiseThrust", cruiseThrust), ROW(0x8356C0, "cruiseIsHeading", cruiseIsHeading), ROW(0x835700, "movesByOrderOnly", movesByOrderOnly), ROW(0x835710, "setFreedom", setFreedom),
    ROW(0x71C470, "moveStepPart", moveStepPart), ROW(0x71C480, "isNone", isNone), ROW(0x71C4A0, "retire", retire), ROW(0x80E1B0, "currentOrder", currentOrder),
    ROW(0x7214C0, "tell", tell), ROW(0x721980, "hear", hear), {0x727BD0, "weapon_permissions", "rankTargets", GAME_STDCALL(rankTargets)},
};
extern "C" const x32::Fn k3a_0071C0B0 = (GAME_MEMBER(setPathPoint)); extern "C" void k3_0071C0B0(x32::Cpu& c) { k3a_0071C0B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007214C0 = (GAME_MEMBER(tell)); extern "C" void k3_007214C0(x32::Cpu& c) { k3a_007214C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace weapons::permissions
