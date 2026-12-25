// left_out_test.cpp - an own scene that leaves out what the shipped ones always have: a unit without "Type" or of a class nobody knows, a stock of a yard without its keys,
// a land convoy with an unknown vehicle, a hidden squadron without a Type, a wreck without its keys. Clouds: left_out_clouds_test.cpp, the script tables: left_out_devices_test.cpp.
#include "guest_env.h"
extern "C" volatile long scd_diag = 0;
#include "../../own/shared/strings.cpp"
#include "../../../../game/world/scene_data/src/scd_port.h"
#include "../../own/lanec_render/xrender4ccbd0_01.cpp"
#include "../../own/generated_scene/xscene4f0eb0e_01.cpp"
#include "../../own/generated_shared_units/xunits733b10e_01.cpp"
#include "../../own/generated_ships/xships8433c0e_01.cpp"
#include "../../own/generated_ships/xships848de0e_01.cpp"
#include "../../own/generated_planes/xplanes4a7b50e_01.cpp"
#include "../../own/generated_effects/xeffects4b2030e_01.cpp"
#include "scene_bags.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} double slow_add(double a, double b) { return a + b; } double slow_mul(double a, double b) { return a * b; } }
using ScdEnv = GuestEnv<scd::CallRet>;
static void row(u32 address, u32 self, std::initializer_list<u32> args = {}) { Cpu& c = *x32::cur(); const u32 esp = c.esp; c.esp -= 4 * u32(args.size()) + 4; u32 at = c.esp + 4; for (const u32 a : args) { word(at) = a; at += 4; } c.ecx = self; x32::call(c, address); c.esp = esp; }
TEST("a unit of a scene without a Type or of a class nobody knows") {
    findIn(); namespace r = game::xrender4ccbd0; const u32 none = bag({}), unknown = bag({{"Type", 0, 5}});
    for (const u32 b : {none, unknown}) { auto* p = pointer<r::ScenePropertyBag>(b); guest_test::logged = 0;
        CHECK(r::SceneUnit_CreateLandingShipGen(0, 0, 0, 0, p, 0) == nullptr); CHECK(r::SceneUnit_CreateMotherShipGen(0, 0, 0, 0, p, 0) == nullptr); CHECK(r::SceneUnit_CreateAirField(0, 0, 0, 0, p, 0) == nullptr); CHECK(r::SceneUnit_CreateShipyard(0, 0, 0, 0, p, 0) == nullptr);
        CHECK(guest_test::logged == 4); namespace h = game::xscene4f0eb0e; CHECK(h::SceneUnit_CreateCommandBuilding(0, 0, 0, pointer<h::ScenePropertyBag>(b), 0) == nullptr); CHECK(guest_test::logged == 5); }
}
TEST("a destroyer or a fort without a Type") {
    findIn(); setText(v::text::Stationary, "Stationary"); ScdEnv e; guest_test::logged = 0; const u32 none = bag({}), still = bag({{"Stationary", 3, 1}});
    CHECK(scd::unit_create_gen_4f0520(e, 0, 0, 0, none) == 0); CHECK(scd::unit_create_landfort_4f0fb0(e, 0, 0, 0, none) == 0); CHECK(scd::unit_create_landfort_4f0fb0(e, 0, 0, 0, still) == 0); CHECK(guest_test::logged == 3);
}
TEST("a land convoy with a vehicle of a class nobody knows") {
    findIn(); namespace l = game::xlayout733b10e; for (const auto& [at, name] : {std::pair<u32, const char*>{l::kText_Columns, "Columns"}, {l::kText_Rows, "Rows"}, {l::kText_Position, "Position"}}) setText(at, name);
    const u32 no = u32(-1), self = block(0x3C0), scene = block(12), places = block(16);
    const u32 first = bag({{"Type", 0, 101}, {"Position1", 0, 1}, {"Position2", 0, no}, {"Position3", 0, no}, {"Position4", 0, no}}), second = bag({{"Type", 0, 102}, {"Position1", 0, 2}, {"Position2", 0, no}, {"Position3", 0, no}, {"Position4", 0, no}});
    const u32 rest = bag({{"Type", 0, 1}, {"Position1", 0, no}, {"Position2", 0, no}, {"Position3", 0, no}, {"Position4", 0, no}});
    word(self + 0xC0) = scene; word(scene + 4) = 1; word(scene + 8) = bag({{"Columns", 0, 2}, {"Rows", 0, 1}, {"Type1", 6, first}, {"Type2", 6, second}, {"Type3", 6, rest}, {"Type4", 6, rest}}); word(self + 0x398) = word(self + 0x39C) = places; word(self + 0x3A0) = places + 16;
    stub(fn::memory::takeBytes, [](Cpu& c) { answer(c, block(arg(c, 0))); }); static std::vector<u32> asked; stub(fn::unitClass::byNumber, [](Cpu& c) { asked.push_back(c.ecx); answer(c, 0); });
    word(places) = word(places + 4) = 1; l::LandConvoy_AttachAndBuildRoster(pointer<l::LandConvoy>(self)); CHECK((asked == std::vector<u32>{101, 102})); CHECK(word(self + 0x39C) == places + 8); CHECK(word(places) == 0); CHECK(word(places + 4) == 0); CHECK(word(self + 0x3B8) == 0); CHECK(guest_test::lastLog.find("102") != std::string::npos);
}
static std::vector<u32> stock;                                             // what became a hidden stock
static u32 yardStocks() { return bag({{"Stock 1", 6, bag({{"Count", 0, 2}})}, {"Stock 2", 6, bag({{"Type", 0, 7}})}, {"Stock 3", 6, bag({{"Count", 0, 3}, {"Type", 0, 8}})}}); }
TEST("a yard whose stocks lack a Type and which has no Party") {
    findIn(); stock.clear(); stub(fn::mission::addToStock, [](Cpu& c) { stock.push_back(arg(c, 0)); }); guest_test::logged = 0;
    namespace y = game::xships8433c0e; y::Shipyard_RegisterStockFromProperties(pointer<y::Shipyard>(yardStocks())); CHECK((stock == std::vector<u32>{7, 8})); CHECK(guest_test::logged == 2);
}
TEST("a yard whose stocks lack Count, Type or Names and which has no NumSlots") {
    findIn(); stock.clear(); x32::g_fs = block(4); const u32 self = block(0x800), table = block(0x200), scene = block(12); word(self) = table; word(self + 0xC0) = scene; word(scene + 4) = 1; word(scene + 8) = yardStocks(); word(word(v::theGame) + 0x1FE4) = 2;
    static u32 slots, cls; slots = 99; cls = block(8); stub(fn::unitClass::byNumber, [](Cpu& c) { answer(c, cls); }); stub(fn::sceneProperty::getStringValue, [](Cpu& c) { CHECK(c.ecx != 0); reads(c.ecx + 4); });
    stub(fn::ships::BSP_ShipyardStockRecord_Construct, [](Cpu& c) { CHECK(arg(c, 0) == cls); stock.push_back(arg(c, 1)); CHECK(std::string(chars(arg(c, 2))).empty()); }); stub(fn::ships::fn_848EA0, [](Cpu& c) { slots = arg(c, 0); });
    row(u32(fn::ships::BSP_Shipyard_SceneAttach), self, {0}); CHECK((stock == std::vector<u32>{3})); CHECK(slots == 0);
}
TEST("a hidden squadron without a Type or without a Party") {
    findIn(); stock.clear(); stub(fn::mission::addToStock, [](Cpu& c) { stock.push_back(arg(c, 0)); }); namespace p = game::xplanes4a7b50e; guest_test::logged = 0;
    p::SceneSquadron_RegisterStock(pointer<p::SceneSquadron>(bag({{"Party", 0, 1}}))); CHECK(stock.empty()); CHECK(guest_test::logged == 1);
    p::SceneSquadron_RegisterStock(pointer<p::SceneSquadron>(bag({{"Type", 0, 7}}))); CHECK((stock == std::vector<u32>{7})); CHECK(guest_test::logged == 2);
}
TEST("a wreck without its keys") {
    findIn(); namespace w = game::xeffects4b2030e; const u32 self = block(0x19C), scene = block(12); word(self) = block(0x200); word(self + 0xC0) = scene; word(scene + 4) = 1; word(scene + 8) = bag({}); stub(fn::render::BSP_Wreck_PlaceOnSurface, [](Cpu&) {}); guest_test::logged = 0;
    word(self + 0x194) = 9; w::Wreck_SEntityInit(pointer<w::Wreck>(self)); CHECK(word(self + 0x194) == 0); CHECK(*x32::gp<float>(self + 0x198) == 1e10f); CHECK(guest_test::logged == 3);
}
