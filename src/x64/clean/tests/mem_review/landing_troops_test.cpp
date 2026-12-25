// landing_troops_test.cpp - soldiers on the beach whose landing craft a script took away: ships/landing_troop_group_tick.cpp.
#include "guest_test.h"
#include "../../own/ships/unit_state.h"
static u32 living; namespace units { bool alive(const void* unit) { return living && u32(uintptr_t(unit)) == living; } }   // the real records lie at 4 GB, where the sanitizer has its own
static u32 askedShip; namespace ships { float landingFootHeight(void* ship, float, float, float ground) { askedShip = u32(uintptr_t(ship)); return ground; } }
#include "../../own/ships/landing_troop_group_tick.cpp"
namespace fn = ::game::exe::fn; using Group = game::ships_landing_troop_group_tick::LandingTroopGroup;
static void tick(u32 group) { game::ships_landing_troop_group_tick::LandingTroopGroup_Tick(::game::pointer<Group>(group), 0.05f); }
static u32 group(u32 ship) {
    const u32 g = block(sizeof(Group)); for (u32 i = 0; i < 3; ++i) { const u32 end = block(0x40); word(end) = word(end + 4) = end; word(::game::addressOf(&::game::pointer<Group>(g)->lists[i].end)) = end; }
    ::game::pointer<Group>(g)->ship.address = ship; game::ships_landing_troop_group_tick::g_troopsOn = 1;
    for (const u32 f : {u32(fn::scene::gameSees), u32(fn::planes::BSP_LandingTroop_DisembarkSoldiers), u32(fn::planes::BSP_LandingTroop_SpawnMissingMemberEntities), u32(fn::planes::BSP_LandingTroop_TickFakeEffects), u32(fn::planes::BSP_LandingTroop_TickMembers)}) stub(f, [](Cpu& c) { answer(c, 0); });
    return g;
}
TEST("the craft of the soldiers is forgotten once it is gone") {
    const u32 ship = block(0x1230); living = ship; const u32 g = group(ship); tick(g); CHECK(::game::pointer<Group>(g)->ship.address == ship);
    living = 0; tick(g); CHECK(::game::pointer<Group>(g)->ship.address == 0);
}
