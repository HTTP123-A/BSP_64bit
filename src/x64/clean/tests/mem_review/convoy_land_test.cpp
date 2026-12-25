// convoy_land_test.cpp - a land convoy at the top of a scene, in no landscape (Normandy, 25.12: the game stopped when its first column was made): unit_entity/ue_l3_e.h 742C10.
#include "guest_env.h"
#include "../../../../game/units/unit_entity/src/ue_l3_e.h"
namespace fn = ::game::exe::fn;
using Env = GuestEnv<ue::CallRet>;
static int hung, placed; static u32 below;
static u32 convoy(u32 land, u32 truck) {                                  // one row, one truck, on a road
    guest_test::lenient = true; const u32 c = block(0x3D0), table = block(0x200), list = block(4); word(c) = word(c + 0x310) = table; word(c + 0x3C) = land; word(c + 0x344) = block(0x30);
    word(c + 0x354) = word(c + 0x358) = 1; word(c + 0x398) = list; word(c + 0x39C) = list + 4; word(list) = truck; word(truck + 0x4A4) = block(0x10);
    word(table + 0xC) = word(table + 0x148) = 0x00F10148; stub(0x00F10148, [](Cpu&) {});
    word(table + 0x5C) = 0x00F1005C; stub(0x00F1005C, [](Cpu& c) { answer(c, 0); }); static u32 way; way = block(0x100); word(way) = table; word(way + 0x3C) = land; stub(fn::other::BSP_PathObject_GetEntity, [](Cpu& c) { answer(c, way); });
    stub(fn::node::putBelow, [](Cpu& c) { ++hung; below = arg(c, 0); }); stub(fn::units::placeConvoy, [](Cpu&) { ++placed; });
    return c;
}
TEST("a convoy in no landscape has no road any more and stands still") {
    const u32 c = convoy(0, block(0x500)); Env e; ue::land_convoy_cache_parent_742c10(e, c); CHECK(word(c + 0x344) == 0); CHECK(hung == 0); CHECK(placed == 1); CHECK(guest_test::logged == 1);
}
TEST("a convoy in a landscape hangs its trucks into it and keeps its road") {
    const u32 land = block(0x400), node = block(0x10), table = block(0x80); word(land + 0x3D0) = node; word(node) = table; word(table + 0x40) = 0x00F10040; stub(0x00F10040, [](Cpu& c) { answer(c, 0x1234); });
    const u32 c = convoy(land, block(0x500)); Env e; ue::land_convoy_cache_parent_742c10(e, c); CHECK(word(c + 0x344) != 0); CHECK(hung == 1); CHECK(below == 0x1234); CHECK(guest_test::logged == 0);
}
