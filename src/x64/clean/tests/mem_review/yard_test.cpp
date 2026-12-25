// yard_test.cpp - scenes and models with something missing: a hangar whose path is not there (shipped: ijn_5_adamans, ijn_20_fiji), a stock list without the ship of a slot, a yard whose
// hangars are all destroyed, a convoy or an airfield without its numbers, a squadron with a wrong SpawnPoint, more than 20 layers of avoid zones, a ship or carrier model without its points.
#include "guest_test.h"
#include "../../own/generated_ships/h849f70_01.cpp"
#include "../../own/generated_ships/xships8434d0e_01.cpp"
#include "../../own/generated_ships/xships759090e_01.cpp"
#include "../../own/generated_ships/xships82fe30f_01.cpp"
#include "../../own/generated_ai/xai417ca0e_01.cpp"
#include "../../own/generated_shared_units/xunits733b10e_01.cpp"
#include "../../own/generated_planes/xplanes6ceb70e_01.cpp"
#include "../../own/generated_planes/xplanes7f3500e_01.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
namespace game::planes { SquadronRecord& recordOf(const Squadron*) { static SquadronRecord r{}; return r; } void setInitialSize(Squadron*, s32) {} void setFormation(Squadron*, u32) {} }
struct Reached {};                                                         // the part under test is over
static float number(u32 at) { return *x32::gp<float>(at); }
static u32 group(int points) { const u32 g = block(0x60), p = block(12 * u32(points)); word(g + 0x48) = p; word(g + 0x4C) = p + 12 * u32(points); return g; }
static std::map<std::string, u32> bag; static u32 property(u32 kind, u32 value) { const u32 p = block(0x38); word(p + 4) = kind; word(p + 0xC) = value; return p; }
static void findInBag() { stub(fn::scenePropertyBag::find, [](Cpu& c) { const auto f = bag.find(chars(arg(c, 0))); answer(c, f == bag.end() ? 0 : f->second); }); }

TEST("points a model has not") {
    u32 g = group(1); CHECK(::scene::pointsOrMiddle(s32(g), "a") == s32(g)); CHECK(guest_test::logged == 0); const u32 other = u32(::scene::pointsOrMiddle(s32(g), "wave", 2)); CHECK(other != g); CHECK(guest_test::logged == 1);
    float seen[3][3]; for (int i = 0; i < 3; ++i) { const u32 at = u32(uintptr_t(::scene::pointsOrMiddle(static_cast<char*>(nullptr), "groundpoint", 1, i))); CHECK((word(at + 0x4C) - word(at + 0x48)) / 12 == 3); for (u32 k = 0; k < 9; ++k) number(word(at + 0x48) + 4 * k); std::memcpy(seen[i], chars(word(at + 0x48)), 12); }
    CHECK(std::memcmp(seen[0], seen[1], 12)); CHECK(std::memcmp(seen[0], seen[2], 12)); CHECK(std::memcmp(seen[1], seen[2], 12));   // the plane of the wheels needs three places
}
TEST("a carrier model without points") {
    guest_test::lenient = true; stub(fn::models::BSP_ShipClass_BindModelData_Provisional, [](Cpu&) {}); const u32 c = block(0x900); game::call(fn::ships::MotherShipClass_BindModelData_Provisional, c); CHECK(number(c + 0x810) == -1.0f); CHECK(guest_test::logged == 2);
}
static u32 deck, bottom;
TEST("a ship model without points") {
    guest_test::lenient = true; stub(fn::ships::BSP_ShipClass_BuildBuoyancyElements, [](Cpu& c) { bottom = arg(c, 0); deck = arg(c, 1); }); stub(fn::other::STL_CheckedVector12_Resize_004D1510, [](Cpu& c) { const u32 n = arg(c, 0); word(c.ecx + 4) = block(12 * n); word(c.ecx + 8) = word(c.ecx + 0xC) = word(c.ecx + 4) + 12 * n; }); const u32 c = block(0x900); game::call(fn::models::BSP_ShipClass_BindModelData_Provisional, c);
    CHECK(deck > 0x1000 && word(deck + 4)); CHECK(bottom > 0x1000 && word(bottom + 4)); CHECK(number(c + 0x59C) == -1.0f); CHECK(number(c + 0x5A8) == 1.0f);
}
static int points; static u32 fort, path;
static u32 yard(int slots, u32 stock) {                                    // field_770 the stock (+4 .. +8), field_780 the hangars, +0x790 the slots
    const u32 y = block(0x900), entity = block(0x40), slotList = block(76 * u32(slots)), theGame = block(0x3000); word(v::theGame) = theGame; word(y + 0xC0) = entity; word(y) = block(0x200); word(word(y) + 4 * 54) = 0x104; stub(0x104, [](Cpu&) {}); word(entity + 4) = 1; word(entity + 8) = block(8);
    word(y + 0x774) = stock; word(y + 0x778) = stock + 32; word(y + 0x794) = slotList; word(y + 0x798) = slotList + 76 * u32(slots); return y;
}
static int masters, hangars; static u32 made; static std::map<std::string, u32> entities;
static void aScene() {
    guest_test::lenient = true; bag.clear(); masters = hangars = 0; findInBag(); path = block(0x20); fort = block(0x40); const u32 table = block(0x100); word(fort) = table; word(table + 4 * 23) = 0x100; stub(0x100, [](Cpu& c) { answer(c, 1); }); points = 2; entities = {{"Yard 1", fort}, {"Way", path}};
    stub(fn::other::BSP_FormatToBuffer32, [](Cpu& c) { snprintf(chars(arg(c, 0)), 32, chars(arg(c, 1)), arg(c, 2)); answer(c, 1); }); stub(fn::sceneProperty::getStringValue, [](Cpu& c) { answer(c, word(c.ecx + 0xC)); }); stub(fn::sceneProperty::getValueText, [](Cpu& c) { answer(c, word(c.ecx + 0xC)); });
    stub(fn::other::BSP_EntityRegistry_FindEntityByName, [](Cpu& c) { const auto f = entities.find(chars(arg(c, 0))); answer(c, f == entities.end() ? 0 : f->second); }); stub(fn::entity::pathOf, [](Cpu& c) { answer(c, c.ecx == path && c.ecx ? path + 4 : 0); }); stub(fn::script::pathPointCountCall, [](Cpu& c) { CHECK(c.ecx == path + 4); answer(c, u32(points)); });
    stub(fn::other::BSP_LandFort_SetMaster, [](Cpu& c) { ++masters; reads(c.ecx); }); stub(fn::other::fn_848150, [](Cpu& c) { ++hangars; CHECK(word(arg(c, 0) + 8) != 0); }); made = block(0x200); stub(fn::unitClass::byNumber, [](Cpu& c) { answer(c, made); });
    for (const auto& [at, name] : std::map<u32, const char*>{{v::text::Hangar_d, "Hangar %d"}, {v::text::Slot_d, "Slot %d"}, {v::text::Object, "Object"}, {v::text::Path, "Path"}, {v::text::Unit, "Unit"}, {v::text::UnitClass, "UnitClass"}, {v::text::UnitEquipment, "UnitEquipment"}}) setText(at, name);
}
TEST("the hangars of a scene") {
    const auto load = [](const char* object, const char* way, int pathPoints = 2) { aScene(); points = pathPoints; bag["Hangar 2"] = property(6, block(8)); if (object) bag["Object"] = property(5, text(object)); if (way) bag["Path"] = property(5, text(way)); guest_test::logged = 0; game::call(fn::ships::Shipyard_LoadFromProperties, yard(1, block(32))); return hangars; };
    CHECK(load("Yard 1", "Way") == 1); CHECK(masters == 1); CHECK(guest_test::logged == 0); CHECK(load("Yard 1", "No way") == 0); CHECK(masters == 0); CHECK(guest_test::logged == 1); CHECK(load("No yard", "Way") == 0); CHECK(load("Yard 1", "Way", 1) == 0); CHECK(load(nullptr, "Way") == 0); CHECK(load("Yard 1", nullptr) == 0); CHECK(guest_test::logged == 1);
}
TEST("the slots of a scene") {                                             // the stock is one class, the slot holds another; a slot with nothing but a class; the one that is in the stock is counted
    for (const int form : {0, 1, 2, 3}) {
        aScene(); const u32 stock = block(32), y = yard(1, stock), unit = block(0x600), shipClass = block(0x200); word(stock + 4) = form == 3 ? made : 0x111; word(stock + 8) = 5; bag["Slot 1"] = property(6, block(8)); word(unit + 0x538) = shipClass; entities["Ship"] = unit;
        static u32 watched; watched = 0; static u32 ship; ship = unit; stub(fn::entity::watch, [](Cpu& c) { if (c.ecx == ship) watched = c.edx; });   // the yard hears when the ship is lost
        if (form == 0) bag["Unit"] = property(5, text("Ship")); else if (form > 1) bag["UnitClass"] = property(0, 23); game::call(fn::ships::Shipyard_LoadFromProperties, y); CHECK(word(stock + 8) == (form == 3 ? 4u : 5u)); CHECK(word(word(y + 0x794) + 4) == (form == 0 ? 4u : form == 1 ? 0u : 1u)); CHECK(watched == (form == 0 ? y + 0x10 : 0u));
    }
}
TEST("the counter of a slot") {                                            // the slot holds a class that the stock has not: nothing behind the list is counted
    guest_test::lenient = true; const u32 stock = block(32), y = yard(2, stock); word(stock + 4) = 0x111; word(word(y + 0x794) + 8) = block(0x200); word(word(y + 0x794) + 4) = 1;
    for (const int back : {0, 1}) { word(word(y + 0x794) + 8) = 0x222; game::call(fn::shipyard::changeSlotClass, y, {0, 0, u32(back)}); CHECK(word(stock + 8) == 0); }
}
TEST("a yard without a living hangar") {
    guest_test::lenient = true; const u32 y = yard(1, block(32)), slot = word(y + 0x794); word(slot + 4) = 2; word(slot + 8) = block(0x200); stub(fn::ships::BSP_Shipyard_FindFreeLiveHangar, [](Cpu& c) { answer(c, 0); });
    game::call(fn::ships::BSP_Shipyard_CreateLaunchedUnit, y, {slot}); CHECK(word(slot + 4) == 2);
}
TEST("a hangar that cannot be used") {
    path = block(0x20); fort = block(0x40); const u32 table = block(0x100); word(fort) = table; word(table + 4 * 23) = 0x100; static u32 isFort; stub(0x100, [](Cpu& c) { CHECK(arg(c, 0) == 0x1B); answer(c, isFort); }); stub(fn::script::pathPointCountCall, [](Cpu& c) { answer(c, u32(points)); });
    const auto fault = [](u32 o, u32 p) { return ::ships::faultOfHangar(x32::gp<void>(o), p) != nullptr; }; isFort = 1; points = 2; CHECK(!fault(fort, path)); CHECK(fault(0, path)); CHECK(fault(fort, 0)); points = 1; CHECK(fault(fort, path)); points = 2; isFort = 0; CHECK(fault(fort, path));
}
TEST("more than 20 layers of avoid zones") {
    guest_test::lenient = true; const u32 m = block(0x5C); for (u32 i = 0; i < 25; ++i) CHECK(game::call<u32>(fn::ai::BSP_AvoidZoneManager_GroupForLayerOrCreate, m, {i + 1}) != 0); CHECK(word(m + 0x58) == 20); CHECK(guest_test::logged == 5); CHECK(game::call<u32>(fn::ai::BSP_AvoidZoneManager_GroupForLayerOrCreate, m, {3}) != 0); CHECK(guest_test::logged == 5);
}
TEST("a convoy without its numbers") {
    guest_test::lenient = true; bag.clear(); findInBag(); const u32 c = block(0x400), e = block(0x20); word(c + 0xC0) = e; word(e + 4) = 1; word(e + 8) = block(8); word(c + 0x354) = 7; word(c + 0x358) = 7;
    stub(fn::other::BSP_NativeString_ConcatInt, [](Cpu&) { throw Reached{}; }); try { game::call(fn::network::LandConvoy_AttachAndBuildRoster, c); } catch (Reached) {} CHECK(word(c + 0x354) == 0); CHECK(word(c + 0x358) == 0); CHECK(guest_test::logged == 8);
}
static int measured;
TEST("an airfield without its runway") {
    guest_test::lenient = true; bag.clear(); findInBag(); stub(fn::other::BSP_AirOpsBlock_SetRunwayDimensions, [](Cpu& c) { ++measured; CHECK(word(c.esp + 4) == 0); CHECK(word(c.esp + 8) == 0); throw Reached{}; });
    const u32 a = block(0x900), e = block(0x20), table = block(0x200); word(a) = table; word(table + 4 * 74) = 0x100; stub(0x100, [](Cpu&) {}); word(a + 0x538) = block(0x200); word(a + 0xC0) = e; word(e + 4) = 1; word(e + 8) = block(8);
    try { game::call(fn::planes::AirField_ReadRunwayProperties, a); } catch (Reached) {} CHECK(measured == 1); CHECK(guest_test::logged == 2);
}
static int homes;
TEST("a squadron with a wrong SpawnPoint") {
    guest_test::lenient = true; bag.clear(); findInBag(); setText(v::scene::textSpawnPoint, "SpawnPoint"); bag["SpawnPoint"] = property(5, 0); static const u32 name = text("Nowhere"); stub(fn::sceneProperty::getValueText, [](Cpu& c) { answer(c, name); });
    const u32 s = block(0x500), e = block(0x20), theGame = block(0x3000); word(v::theGame) = theGame; word(s) = block(0x400); word(s + 0xC0) = e; word(e + 4) = 1; word(e + 8) = block(8);
    stub(fn::planeSquadron::setHomeAirBase, [](Cpu& c) { ++homes; CHECK(arg(c, 0) == 0); throw Reached{}; }); try { game::call(fn::planes::BSP_PlaneSquadron_SEntityInitSlotA4, s); } catch (Reached) {} CHECK(homes == 1); CHECK(guest_test::logged == 1);
}
