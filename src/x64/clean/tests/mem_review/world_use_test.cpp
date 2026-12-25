// world_use_test.cpp - what uses the numbers of models, classes and paths: camera points of a model that are numbered 0 (95F500), an order along a path without points
// (director_queue.cpp), SetDamagedGFXLevel for a class without StructuralDamageEfx (819CC0), a landing with more than 3 groups or MininRow > MaxinRow (4A0D20).
#include "guest_test.h"
#include "../../own/generated_scene/xscene95ba30e_01.cpp"
#include "../../own/generated_ships/xships815600e_01.cpp"
#include "../../own/generated_ships/xships4a0d20c_01.cpp"
#include "../../own/weapons/director/director_queue.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var; using ::game::pointer;
static void row(u32 address, u32 self, std::initializer_list<u32> args = {}) { Cpu& c = *x32::cur(); const u32 esp = c.esp; c.esp -= 4 * u32(args.size()) + 4; u32 at = c.esp + 4; for (const u32 a : args) { word(at) = a; at += 4; } c.ecx = self; x32::call(c, address); c.esp = esp; }
TEST("a camera of a model with the number 0") {
    guest_test::lenient = true; namespace p = game::xscene95ba30e; const u32 cls = block(0x400), resource = block(0x80), list = block(4), group = block(0x60), points = block(36), data = block(0x20), cameras = block(2 * 92); word(cls + 0x50) = resource; word(resource + 0x68) = list; word(resource + 0x6C) = list + 4; word(list) = group;
    word(group + 0x1C) = 6; word(group + 0x20) = 15; setText(group + 0xC, "camera"); word(group + 0x48) = points; word(group + 0x4C) = points + 36; word(cls + 0xBC) = data; word(data) = cameras; word(data + 4) = 2; static std::vector<u32> written; stub(0x95DB40, [](Cpu&) {}); stub(fn::other::BSP_Vector3f_Cross, [](Cpu& c) { answer(c, c.ecx); });
    stub(fn::other::BSP_Matrix_Copy4x4X87, [](Cpu& c) { written.push_back(c.ecx); std::memset(chars(c.ecx), 1, 64); });
    for (const auto& [number, wanted] : {std::pair{1, 1}, {2, 1}, {3, 0}, {0, 0}, {-1, 0}, {-2000000000, 0}}) { written.clear(); word(cls + 0xBC) = data; word(group + 0x24) = u32(number); p::VehicleClass_BindModelData(pointer<p::VehicleClassCFF790>(cls)); CHECK(written.size() == size_t(wanted)); if (wanted && !written.empty()) CHECK(written[0] == cameras + 92 * u32(number - 1) + 8); }
}
TEST("an order along a path without points") {
    guest_test::lenient = true; static u32 count, path; const auto* order = weapons::orderOf(weapons::Order::moveOnPath); const u32 table = block(16); word(u32(uintptr_t(order))) = table; word(table + 8) = word(table + 12) = 0x100; stub(0x100, [](Cpu& c) { answer(c, 0); }); stub(fn::entity::pathOf, [](Cpu& c) { answer(c, path); }); stub(fn::script::pathPointCountCall, [](Cpu& c) { CHECK(c.ecx == path); answer(c, count); });
    weapons::OrderTarget target{}; target.isEntity = 1; target.entity.address = block(0x400);
    for (const auto& [p, points, good] : {std::tuple{0x1234u, 5u, true}, {0x1234u, 1u, true}, {0x1234u, 0u, false}, {0u, 5u, false}}) { path = p; count = points; CHECK(weapons::acceptsTarget(order, &target) == good); }
    CHECK(guest_test::logged == 1); target.isEntity = 0; target.isPlace = 1; CHECK(weapons::acceptsTarget(order, &target));
}
TEST("a damaged look for a class without one") {
    guest_test::lenient = true; const u32 ship = block(0x800), cls = block(0x900), table = block(0x400); word(ship) = table; word(ship + 0x538) = cls; static int picks; stub(fn::random::bits, [](Cpu& c) { ++picks; answer(c, 5); });
    for (const u32 kinds : {0u, 2u}) { word(cls + 0x694) = kinds; row(u32(fn::ships::BSP_ShipUnit_SetDamagedGfxLevel), ship, {1}); }
    CHECK(picks == 0);
}
TEST("a landing of many groups") {
    guest_test::lenient = true; const u32 troop = block(0x200), groups = 300, list = block(4 * groups), group = block(0x60), data = block(0x40); word(troop + 0x48) = list; word(troop + 0x4C) = groups; for (u32 i = 0; i < groups; ++i) word(list + 4 * i) = group; chars(group)[0x38] = 1; word(troop + 0xBC) = word(troop + 0xC8) = 1; word(troop + 0xD8) = word(troop + 0xDC) = data;
    Cpu& c = *x32::cur(); const u32 above = c.esp - 0x1000; for (u32 a = above; a < c.esp; a += 4) word(a) = 0x5A5A5A5A;   // the stack of the callers
    c.esp = above; row(u32(fn::planes::BSP_LandingTroop_DisembarkSoldiers), troop, {0, 0, 0, 0}); c.esp = above + 0x1000; int spoiled = 0; for (u32 a = above; a < c.esp; a += 4) spoiled += word(a) != 0x5A5A5A5A; CHECK(spoiled == 0);
    CHECK(ships::placesOfRow(3, 1) == 3); CHECK(ships::placesOfRow(1, 3) == 3); CHECK(ships::placesOfRow(9, 0) == 9); CHECK(ships::placesOfRow(-5, -1) == 0);
}
