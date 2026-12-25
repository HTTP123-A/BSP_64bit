// garrison_test.cpp - a script takes a building away (Kill of a yard, an airfield, a command building): its hangars and the paratroopers who took it forget it when it leaves the lists of the world
// (ue_more.h 6D3620), before it is freed; the man who lands in that step (h7ab590_01.cpp).
#include "guest_env.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/units/unit_entity/src/ue_l3_e.h"
#include "../../own/units/paratroopers.cpp"
#include "../../own/generated_ships/h7ab590_01.cpp"
namespace fn = ::game::exe::fn;
using Env = GuestEnv<ue::CallRet>;
static u32 world, yard, other, forts[3], men[3]; static int hits, left;
static void enter(u32 list, u32 unit) { const u32 n = block(12); word(n + 4) = word(world + list + 4); word(n + 8) = unit; word(world + list + 4) = n; }   // list: last +4h; node: previous +4h, thing +8h
static void place() {                                                      // hangars 0 and 1 and the men 0 and 1 belong to the yard, the last ones to another building
    guest_test::lenient = true; world = block(0x300); const u32 table = block(0x200), kind = block(0x200); word(table + 0x1AC) = 0x00F101AC;
    for (u32* b : {&yard, &other}) { *b = take(0x900); word(*b) = table; word(*b + 0x30) = world; }
    for (int i = 0; i < 3; ++i) { const u32 owner = i < 2 ? yard : other; forts[i] = block(0x760); word(forts[i] + 0x538) = kind; word(forts[i] + 0x738) = owner; enter(0x15C, forts[i]); men[i] = block(0x4BC); word(men[i] + 0x48C) = owner; enter(0x264, men[i]); }
    stub(0x00F101AC, [](Cpu& c) { reads(c.ecx); ++hits; }); stub(fn::units::leaveGarrison, [](Cpu& c) { reads(c.ecx); ++left; });
}
TEST("a removed building is forgotten by its hangars and its men") {
    place(); Env e; word(yard + 0x5C) = 0x00010100; chars(yard)[0x5E] = 1; ue::unit_detach_early_6d3620(e, yard); give(yard);
    for (int i = 0; i < 3; ++i) { ue::unit_add_damage_crit_7470b0<double>(e, forts[i], 0x3F800000); units::killed(x32::gp<units::Paratrooper>(men[i])); }
    CHECK(hits == 1); CHECK(left == 1); CHECK(word(forts[2] + 0x738) == other); CHECK(word(men[2] + 0x48C) == other);
}
TEST("a building that only moves to another list keeps its hangars and its men") {
    place(); Env e; ue::unit_detach_early_6d3620(e, yard); for (int i = 0; i < 2; ++i) { CHECK(word(forts[i] + 0x738) == yard); CHECK(word(men[i] + 0x48C) == yard); }
}
TEST("a man lands on a building that was taken away in this step") {
    using namespace game::h7ab590; place(); static int entered, removed; stub(fn::other::BSP_CommandBuilding_AddGarrisonParatrooper, [](Cpu& c) { ++entered; reads(c.ecx + 0x500); }); stub(fn::entity::remove, [](Cpu& c) { CHECK(c.ecx == men[0]); CHECK(arg(c, 0) == 2); ++removed; });
    word(men[0] + 0x48C) = 0; chars(men[0])[0x490] = 1; MParatrooper_LandAndSpawnSoldier(x32::gp<void>(men[0] + 0x3E4), 0); CHECK(entered == 0); CHECK(removed == 1); CHECK(chars(men[0])[0x490] == 0);
}
