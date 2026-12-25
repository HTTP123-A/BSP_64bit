// traffic_test.cpp - "traffic" items of a scene and Traffic rows of a ship class with faults a writer can make: a path that does not exist, no or mixed
// templates, a point number outside the path. xscene4969d0e (49CF80), xscene49f9b0e (4A5620, 4A50D0), xscene4a6830e (4A6830);
// a landing troop class or a template whose vehicle class has an unknown Type (xshared47b3c0e, ships/landing_troops_construct.cpp).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_scene/xscene4969d0e_01.cpp"
#include "../../own/generated_scene/xscene49f9b0e_01.cpp"
#include "../../own/generated_scene/xscene4a6830e_01.cpp"
#include "../../own/generated_mixed/xshared48dfd0e_01.cpp"
#include "../../own/generated_mixed/xshared47b3c0e_01.cpp"
#include "../../own/ships/landing_troops_construct.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static std::map<std::string, u32> props; static std::map<u32, std::vector<std::pair<const char*, float>>> groups; static std::map<u32, size_t> places;   // iterator -> its place
static u32 made, madeFirst, madeLast, freed, noClass;   // noClass: the number of a class whose row has an unknown Type
static u32 group(std::vector<std::pair<const char*, float>> names) { const u32 g = block(0x114); groups[g + 4] = names; const u32 p = block(0x38); word(p + 4) = 6; word(p + 0xC) = g; return p; }
static u32 path(int points) {
    const u32 p = block(0x170), list = points ? block(points * 4) : 0;
    for (int i = 0; i < points; ++i) word(list + i * 4) = block(12);
    word(p + 8) = list; word(p + 0xC) = list + points * 4; word(p + 0x14) = block(0x100); reinterpret_cast<u8*>(uintptr_t(word(p + 0x14) + 0xC8))[0] = 1; return p;
}
static u32 record(u32 path, s32 first, s32 last, u32 templates) {
    const u32 r = block(0x50), head = block(0x18); word(r) = path; word(r + 4) = u32(first); word(r + 8) = u32(last); word(r + 0x38) = head; word(r + 0x3C) = templates;
    word(head) = word(head + 4) = word(head + 8) = head; reinterpret_cast<u8*>(uintptr_t(head + 0x15))[0] = 1; return r;
}
static void insert(Cpu& c) {                                                 // (tree) out, tree, before, the pair: counts it, the new node hangs nowhere
    const u32 out = arg(c, 0), node = block(0x18); word(node + 0xC) = word(arg(c, 3)); word(node + 0x10) = word(arg(c, 3) + 4); ++word(c.ecx + 8); word(out) = c.ecx; word(out + 4) = node; answer(c, out);
}
static void ground() {
    props.clear(); groups.clear(); places.clear(); made = freed = 0; word(v::data::data_E1867C) = block(4);
    stub(fn::other::BSP_ScenePropertyBag_Contains, [](Cpu& c) { answer(c, props.count(chars(arg(c, 0)))); });
    stub(fn::scenePropertyBag::find, [](Cpu& c) { const auto f = props.find(chars(arg(c, 0))); answer(c, f == props.end() ? 0 : f->second); });
    const auto at = [](u32 it) { const auto& g = groups.at(word(it)); const size_t n = places[it]; u32 node = 0;
        if (n < g.size()) { node = block(0xC); const u32 p = block(0x10); word(node + 4) = text(g[n].first); word(node + 8) = p; word(p + 4) = 1; std::memcpy(&word(p + 0xC), &g[n].second, 4); } word(it + 4) = node; };
    stub(fn::other::BSP_ScenePropertyBag_IteratorBegin, [at](Cpu& c) { CHECK(word(c.ecx) > 0x1000); places[c.ecx] = 0; at(c.ecx); });
    stub(fn::other::BSP_ScenePropertyBag_IteratorNext, [at](Cpu& c) { ++places[c.ecx]; at(c.ecx); });
    stub(fn::other::BSP_ScenePropertyBag_IteratorKeyCString, [](Cpu& c) { answer(c, word(word(c.ecx + 4) + 4)); });
    stub(fn::namedTable::valueOf, [](Cpu& c) { answer(c, !strcmp(chars(arg(c, 0)), chars(v::text::SoldierTypes)) ? 2 : 1); });   // 1 the vehicles, 2 the soldiers
    const auto number = [](u32 table, const char* n) { return !strcmp(n, "Jeep") ? 71u * (table == 1) : !strcmp(n, "Truck") ? 72u * (table == 1) : !strcmp(n, "Marine") ? 5u * (table == 2) : 0u; };
    stub(fn::other::BSP_EnumSymbol_Contains, [number](Cpu& c) { answer(c, number(c.ecx, chars(arg(c, 0))) != 0); });
    stub(fn::sceneEnumeration::valueOf, [number](Cpu& c) { const u32 n = number(c.ecx, chars(arg(c, 0))); CHECK(n != 0); answer(c, n); });
    noClass = 0; stub(fn::unitClass::byNumber, [](Cpu& c) { answer(c, c.ecx == noClass ? 0 : 0x1000); }); stub(fn::other::SoldierClass_GetOrLoad_004B1400, [](Cpu& c) { answer(c, 0); });
    stub(fn::other::BSP_PathRuntime_Construct, [](Cpu& c) { const u32 r = arg(c, 1); ++made; madeFirst = word(r + 4); madeLast = word(r + 8); word(c.ecx + 0x20) = word(r); word(c.ecx + 0x24) = madeFirst; word(c.ecx + 0x28) = madeLast; answer(c, c.ecx); });
    setText(v::text::SoldierTypes, "SoldierTypes"); setText(v::text::LandVehicleclasses, "LandVehicleclasses"); setText(v::text::templates, "templates"); setText(v::text::anims, "anims");
    stub(fn::other::BSP_SceneTrafficRuntime_RemapSideTemplates, [](Cpu&) {}); stub(fn::other::STL_Tree_InsertHint_00495570, insert);
    stub(0x427D10, [](Cpu&) {});                                           // Aabb3_IncludePoint
    stub(fn::ship::deleteSlot, [](Cpu&) {});
    stub(fn::other::STL_Tree_InsertHint_00495F00, insert);
    stub(fn::planes::pointOfPath, [](Cpu& c) { CHECK(arg(c, 1) < (word(c.ecx + 0xC) - word(c.ecx + 8)) / 4); answer(c, arg(c, 0)); });
    stub(fn::other::BSP_TrafficRecord_Destruct, [](Cpu&) { ++freed; }); stub(fn::other::BSP_TrafficRecord_Copy, [](Cpu& c) { std::memcpy(&word(c.ecx), &word(arg(c, 0)), 0x4C); answer(c, c.ecx); });
}
TEST("templates of one kind, and mixed or unknown ones are left out") {
    ground(); u32 r = record(0, -1, -1, 0); props["templates"] = group({{"Jeep", 1.0f}, {"Marine", 1.0f}, {"Nobody", 1.0f}, {"Truck", 2.0f}}); props["anims"] = group({});
    game::xscene4969d0e::TrafficRecord_ApplyProperties(::game::pointer<game::xscene4969d0e::TrafficRecord>(r), 0, s32(block(0x114))); CHECK(word(r + 0x3C) == 2); CHECK(guest_test::logged == 2);
    ground(); r = record(0, -1, -1, 0); props["templates"] = group({{"Marine", 1.0f}, {"Jeep", 1.0f}}); props["anims"] = group({});
    game::xscene4969d0e::TrafficRecord_ApplyProperties(::game::pointer<game::xscene4969d0e::TrafficRecord>(r), 0, s32(block(0x114))); CHECK(word(r + 0x3C) == 1);
}
TEST("a template whose class has an unknown Type") {
    ground(); noClass = 71; const u32 r = record(0, -1, -1, 0); props["templates"] = group({{"Jeep", 1.0f}, {"Truck", 2.0f}}); props["anims"] = group({});
    game::xscene4969d0e::TrafficRecord_ApplyProperties(::game::pointer<game::xscene4969d0e::TrafficRecord>(r), 0, s32(block(0x114))); CHECK(word(r + 0x3C) == 1); CHECK(guest_test::logged == 1);
}
TEST("an item without templates and anims") { ground(); const u32 r = record(0, -1, -1, 0); game::xscene4969d0e::TrafficRecord_ApplyProperties(::game::pointer<game::xscene4969d0e::TrafficRecord>(r), 0, s32(block(0x114))); CHECK(word(r + 0x3C) == 0); }
static void build(std::vector<u32> records) {
    const u32 list = block(records.size() * 4), manager = block(0x40), head = block(0x20); for (size_t i = 0; i < records.size(); ++i) word(list + u32(i) * 4) = records[i];
    word(v::data::data_F8A088) = list; word(v::data::data_F8A08C) = list + u32(records.size()) * 4; word(manager + 0x14) = head; word(head) = word(head + 4) = word(head + 8) = head; reinterpret_cast<u8*>(uintptr_t(head + 0x15))[0] = 1;
    game::xscene49f9b0e::TrafficManager_BuildRuntime(::game::pointer<game::xscene49f9b0e::TrafficManager>(manager));
}
TEST("a scene item without path, point or template is left out") {
    ground(); build({record(0, 0, 1, 1), record(path(0), 0, 1, 1), record(path(3), 0, 1, 0), record(path(3), 0, 2, 1)}); CHECK(made == 1); CHECK(madeLast == 2); CHECK(guest_test::logged == 3);
}
TEST("point numbers of a scene item stay on the path") { ground(); build({record(path(8), -3, 10, 1)}); CHECK(made == 1); CHECK(madeFirst == 0); CHECK(madeLast == 7); }
TEST("a ship's row with a path the ship does not have is left out") {
    ground(); const u32 ship = block(0x1190), cls = block(0x720), rows = block(3 * 0x50), paths = block(8), table = block(4); const s32 number[] = {0, 1, 5};
    word(ship) = table; word(table) = 0; word(ship + 0x538) = cls; word(ship + 0x117C) = paths; word(ship + 0x1180) = paths + 8;              // path 0 is an entity without points, path 1 is missing, path 5 does not exist
    word(paths) = block(0x1E0); for (int i = 0; i < 3; ++i) { std::memcpy(&word(rows + i * 0x50), &word(record(0, 0, 0, 1)), 0x4C); word(rows + i * 0x50 + 0x4C) = u32(number[i]); }
    word(cls + 0x6E0) = rows; word(cls + 0x6E4) = rows + 3 * 0x50;
    game::xscene4a6830e::UnitTraffic_Create(::game::pointer<game::xscene4a6830e::UnitTraffic>(block(0x40)), ::game::pointer<game::xscene4a6830e::Object_2>(ship)); CHECK(made == 0); CHECK(freed == 3); CHECK(guest_test::logged == 3);
}
TEST("a landing troop class whose vehicle has an unknown Type") {
    ground(); guest_test::lenient = true; namespace lt = game::ships_landing_troops_construct; noClass = 7; stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, 7); }); static int looks; looks = 0; stub(fn::script::BSP_SoldierType_ConstructFromLua, [](Cpu&) { ++looks; });
    auto* types = ::game::pointer<lt::PointerArray>(block(sizeof(lt::PointerArray))); auto* description = ::game::pointer<lt::LuaObject>(block(sizeof(lt::LuaObject))); lt::addVehicle(*types, *description); CHECK(types->count == 0); CHECK(looks == 0); CHECK(guest_test::logged == 1);
}
