// loose_parts_test.cpp - a building's or ship's model with more than ten collision parts outside of its damage groups: the eleventh went over the count (+F8h) of the list
// (+D0h) when the parts are made (712440), when a building is destroyed (747170) and when it is wrecked (unit_entity/ue_l3_c.h 851850).
#include "guest_env.h"
#include "../../../../game/units/unit_entity/src/ue_l3_c.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_ships/xships712440e_01.cpp"
#include "../../own/generated_ships/xships747170e_01.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
struct Reached {};                                                         // the part under test is over
static u32 listOf(int parts, u32 node, u32 at) {                            // node: +at the list's head, +at+4 how many
    const u32 head = block(16); u32 last = head; for (int i = 0; i < parts; ++i) { const u32 n = block(16); word(last) = n; word(n + 4) = last; last = n; } word(last) = head; word(head + 4) = last; word(node + at) = head; word(node + at + 4) = u32(parts); return head;
}
static void look(u32 node, int parts) {
    CHECK(word(node + 0xF8) == u32(std::min(parts, 10))); CHECK(word(node + 0xFC) == 0x7777); CHECK(guest_test::logged == (parts > 10 ? 1 : 0) || parts > 11); for (int i = 0; i < std::min(parts, 10); ++i) CHECK(word(node + 0xD0 + 4 * u32(i)) != 0);
}
TEST("the parts of a new model") {
    guest_test::lenient = true; stub(fn::other::BSP_CollisionShapeList_BuyNode, [](Cpu& c) { const u32 n = block(0x40); word(n) = arg(c, 0); word(n + 4) = arg(c, 1); answer(c, n); });
    for (const int parts : {3, 10, 11, 14}) { const u32 node = block(0x1C0), shape = block(0x60), list = block(8 * u32(parts)); word(node + 0x160) = shape; word(shape + 0x40) = list; word(shape + 0x44) = word(shape + 0x48) = list + 8 * u32(parts); listOf(0, node, 0x18C); listOf(0, node, 0x198); word(node + 0xFC) = 0x7777; guest_test::logged = 0;
        try { game::call(fn::other::BSP_UnitPartCollisionNode_BuildShapes, node); } catch (Reached) {} look(node, parts); }
}
TEST("a building is destroyed") {
    guest_test::lenient = true; stub(::game::exe::fn::planes::effectOnPart, [](Cpu&) { throw Reached{}; }); word(u32(uintptr_t(&game::xships747170e::g_F876A4))) = 0x40000000;
    for (const int parts : {3, 10, 11, 14}) { const u32 fort = block(0x800), node = block(0x1C0), table = block(0x200), cls = block(0x200); word(fort) = table; for (u32 i = 0; i < 0x80; ++i) word(table + 4 * i) = 0x100; stub(0x100, [](Cpu&) {}); word(fort + 0x70) = 1; word(fort + 0x360) = node; word(fort + 0x538) = cls; listOf(parts, node, 0x198); word(node + 0xF8) = 5; word(node + 0xFC) = 0x7777;
        const u32 sizes = block(0x60); word(cls + 0x1C) = sizes; word(cls + 0x20) = sizes + 0x60; guest_test::logged = 0; try { game::call(fn::ships::LandFort_OnDestroyed, fort); } catch (Reached) {} look(node, parts); }
}
TEST("a building is wrecked") {
    guest_test::lenient = true; word(v::theGame) = block(0x3000); for (const int parts : {3, 10, 11, 14}) { const u32 wreck = block(0x200), node = block(0x1C0); word(wreck + 0x19C) = node; listOf(parts, node, 0x198); word(node + 0xF8) = 5; word(node + 0xFC) = 0x7777; stub(fn::entity::refreshWorld, [](Cpu&) { throw Reached{}; });
        guest_test::logged = 0; using Env = GuestEnv<ue::CallRet>; Env e; try { ue::l3c_stationary_on_wrecked_851850<double>(e, wreck); } catch (Reached) {} look(node, parts); }
}
