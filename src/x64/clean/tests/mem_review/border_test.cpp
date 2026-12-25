// border_test.cpp - the border zone of a place that is on the diagonal of a corner or inside the map (gw_world3.h 4C74C0; SetBorderZoneParty), and
// "replace a b" of the command line with numbers that no unit class has (gw_world4.h 4E27E0).
#include "guest_env.h"
#include "../../../../game/world/game_world/src/gw_world4.h"
namespace fn = ::game::exe::fn; using Env = GuestEnv<gw::CallRet>;
static void set(u32 at, float f) { *x32::gp<float>(at) = f; }
TEST("the border zone of any place") {
    const u32 world = block(0x7400); set(world + 0x711C, -12000); set(world + 0x7128, 12000); set(world + 0x7124, 12000); set(world + 0x7130, -12000); std::vector<u32> zones;   // west, east, north, south as 4C74C0 reads them
    for (u32 z = 0; z < 4; ++z) { const u32 list = gw::border_list(*(Env*)nullptr, world, z), head = block(12), node = block(12); zones.push_back(block(16)); word(list + 4) = head; word(head) = word(head + 4) = node; word(node) = word(node + 4) = head; word(node + 8) = zones.back(); set(zones.back(), 24000); }
    guest_test::lenient = true;
    for (const auto [x, z] : {std::pair{0.f, 13000.f}, {13000.f, 0.f}, {0.f, -13000.f}, {-13000.f, 0.f}, {13000.f, 13000.f}, {-13000.f, 13000.f}, {13000.f, -13000.f}, {-13000.f, -13000.f}, {0.f, 0.f}, {500.f, -100.f}, {12000.f, 12000.f}}) {
        const u32 place = block(12), out = block(8); set(place, x); set(place + 8, z); Env e; gw::border_zone_at_4c74c0(e, world, place, out); const u32 node = word(out + 4); CHECK(std::find(zones.begin(), zones.end(), word(node + 8)) != zones.end());
    }
}
TEST("replace a class by one that does not exist") {
    const u32 classes = block(0x4010); stub(fn::mission::unitClasses, [=](Cpu& c) { answer(c, classes); }); Env e;
    for (const auto [a, b] : {std::pair{5000, 1}, {1, 2048}, {-1, 1}, {1, -7}}) gw::replace_class(e, u32(a), u32(b)); CHECK(guest_test::logged == 4); CHECK(word(classes + 0x10 + 4) == 0);
    gw::replace_class(e, 2047, 3); CHECK(word(classes + 0x10 + 4 * 2047) == 3); CHECK(word(classes + 0x2010 + 12) == 2047);
}
