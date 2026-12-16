// world_lists.cpp - the lists of the world: all ships, all planes, all torpedoes ... Whoever enters the world stands in the lists of all kinds he belongs to, and leaves them with it.
#include "../../shared/game.h"
#include "../../exe/addresses.h"

namespace weapons::world_lists {
using namespace game;
namespace calls {
constexpr u32 kEnterWorld = game::exe::fn::entity::enterWorld, kAppend = game::exe::fn::list::append, kErase = game::exe::fn::list::erase;
constexpr u32 kOrdnanceLeaves = game::exe::fn::ordnance::leaves, kPlaneLeaves = game::exe::fn::plane::leaves, kShipLeaves = game::exe::fn::ship::leaves;                         // what the basic kind does when it leaves
}  // namespace calls
namespace {
struct Thing;
struct Place { Ref<Place> previous, next; Ref<Thing> thing; };
struct ThingList { s32 count; Ref<Place> first, last; };
enum WhichList : u32 {                                                    // places inside the world
    kAllThings = 0x30, kUnits = 0x48, kMovingUnits = 0x54, kShips = 0x60, kTorpedoBoats = 0xC0, kPlanes = 0xCC, kLevelBombers = 0xD8, kTorpedoBombers = 0xE4, kDiveBombers = 0xF0,
    kKamikazes = 0x12C, kOrdnance = 0x210, kTorpedoes = 0x21C, kDepthCharges = 0x228, kDummies = 0x234, kDummyKamikazes = 0x24C, kRockets = 0x27C
};
struct World { ThingList& list(WhichList which) { return *reinterpret_cast<ThingList*>(reinterpret_cast<u8*>(this) + which); } };
struct Thing { u8 unknown00[0x30]; Ref<World> world; };

template <WhichList... LISTS> void enter(Thing* thing) {
    call(calls::kEnterWorld, thing);
    (call(calls::kAppend, &thing->world->list(LISTS), {thing}), ...);
}
void erase(ThingList& list, Thing* thing) {
    for (Place* place = list.first.get(); place; place = place->next.get())
        if (place->thing.get() == thing) { call(calls::kErase, &list, {place}); return; }
}
template <u32 BASIC_KIND_LEAVES, WhichList... LISTS> void leave(Thing* thing) {
    call(BASIC_KIND_LEAVES, thing);
    (erase(thing->world->list(LISTS), thing), ...);
}

#define ENTER(ADDRESS, NAME, ...) {ADDRESS, "weapon_lists", NAME, entryOf<x32::CC_THISCALL, &enter<__VA_ARGS__>>()}
#define LEAVE(ADDRESS, NAME, ...) {ADDRESS, "weapon_lists", NAME, entryOf<x32::CC_THISCALL, &leave<__VA_ARGS__>>()}
x32::Rep rows[] = {
    ENTER(0x6FD190, "depthChargeEnters", kAllThings, kOrdnance, kDepthCharges), LEAVE(0x6FD1D0, "depthChargeLeaves", calls::kOrdnanceLeaves, kDepthCharges),
    ENTER(0x80AD40, "rocketEnters", kAllThings, kOrdnance, kRockets), LEAVE(0x80AD80, "rocketLeaves", calls::kOrdnanceLeaves, kRockets),
    ENTER(0x856360, "torpedoEnters", kAllThings, kOrdnance, kTorpedoes), LEAVE(0x8563A0, "torpedoLeaves", calls::kOrdnanceLeaves, kTorpedoes),
    ENTER(0x6FEB30, "dummyKamikazeEnters", kAllThings, kOrdnance, kDummies, kDummyKamikazes), LEAVE(0x6FEB80, "dummyKamikazeLeaves", calls::kOrdnanceLeaves, kDummies, kDummyKamikazes),
    ENTER(0x7D78E0, "levelBomberEnters", kAllThings, kUnits, kMovingUnits, kPlanes, kLevelBombers), LEAVE(0x7D7930, "levelBomberLeaves", calls::kPlaneLeaves, kLevelBombers),
    ENTER(0x9561B0, "kamikazeEnters", kAllThings, kUnits, kMovingUnits, kPlanes, kKamikazes), LEAVE(0x956200, "kamikazeLeaves", calls::kPlaneLeaves, kKamikazes),
    ENTER(0x956300, "diveBomberEnters", kAllThings, kUnits, kMovingUnits, kPlanes, kDiveBombers), LEAVE(0x956350, "diveBomberLeaves", calls::kPlaneLeaves, kDiveBombers),
    ENTER(0x956450, "torpedoBomberEnters", kAllThings, kUnits, kMovingUnits, kPlanes, kTorpedoBombers), LEAVE(0x9564A0, "torpedoBomberLeaves", calls::kPlaneLeaves, kTorpedoBombers),
    ENTER(0x857EB0, "torpedoBoatEnters", kAllThings, kUnits, kMovingUnits, kShips, kTorpedoBoats), LEAVE(0x857F00, "torpedoBoatLeaves", calls::kShipLeaves, kTorpedoBoats),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::world_lists
