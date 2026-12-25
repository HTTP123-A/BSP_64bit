// left_out_devices_test.cpp - an own script table that names a device which is none: in a loadout (Equipments) and on a gun platform (Platforms) of a unit class (960230).
// flags: -DBSP_ASAN
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_script/h960230_01.cpp"
#include "scene_bags.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
// ---- the tables of the scripts: a value is a number, a text or a table; an object of the game holds the place of its value, 0 = nil
struct Lua { double number = 0; const char* string = nullptr; std::vector<std::pair<std::string, u32>> table; bool isTable = false; };
static std::vector<Lua> values(1);
static u32 number(double n) { values.push_back({n}); return u32(values.size()) - 1; }
static u32 string(const char* s) { values.push_back({0, s}); return u32(values.size()) - 1; }
static u32 table(std::vector<std::pair<std::string, u32>> t) { values.push_back({0, nullptr, std::move(t), true}); return u32(values.size()) - 1; }
static u32 in(u32 self, const std::string& key) { for (const auto& [k, value] : values.at(word(self)).table) if (k == key) return value; return 0; }
static void pair(Cpu& c, u32 n) { const auto& t = values.at(word(c.ecx)).table; const bool some = n < t.size(); word(arg(c, 0)) = some ? number(std::atof(t[n].first.c_str())) : 0; word(arg(c, 0) + 4) = n; word(arg(c, 1)) = some ? values.at(word(c.ecx)).table[n].second : 0; }
static void tables() {
    findIn(); for (const auto& [at, name] : {std::pair<u32, const char*>{v::text::Equipments, "Equipments"}, {v::text::Platform, "Platform"}, {v::text::Ammo, "Ammo"}, {v::text::ReloadTime, "ReloadTime"}, {v::text::DeviceClass, "DeviceClass"}, {v::text::Platforms, "Platforms"}, {v::text::Gun, "Gun"}, {v::text::BombPlatform, "BombPlatform"}, {v::text::Catapult, "Catapult"}}) setText(at, name);
    static u32 globals; globals = table({{"DeviceClass", table({{"1", table({{"Type", string("bombplatform")}})}, {"2", table({{"Type", string("Bomb_Platform")}})}, {"3", table({})}})}});
    stub(fn::lua::globals, [](Cpu& c) { CHECK(c.ecx == word(v::theGame) + 0x1A0C); word(arg(c, 0)) = globals; }); stub(fn::lua::byName, [](Cpu& c) { word(arg(c, 0)) = in(c.ecx, chars(arg(c, 1))); answer(c, arg(c, 0)); }); stub(fn::lua::byIndex, [](Cpu& c) { word(arg(c, 0)) = in(c.ecx, std::to_string(s32(arg(c, 1)))); answer(c, arg(c, 0)); });
    stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, word(c.ecx) == 0); }); stub(fn::luaObject::isTable, [](Cpu& c) { answer(c, values.at(word(c.ecx)).isTable); }); stub(fn::script::BSP_LuaObject_IsString, [](Cpu& c) { answer(c, values.at(word(c.ecx)).string != nullptr); });
    stub(fn::script::BSP_LuaObject_IsNumber, [](Cpu& c) { const Lua& l = values.at(word(c.ecx)); answer(c, word(c.ecx) && !l.isTable && !l.string); }); stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, u32(s32(values.at(word(c.ecx)).number))); }); stub(fn::lua::text, [](Cpu& c) { answer(c, text(values.at(word(c.ecx)).string)); });
    stub(fn::mission::firstPair, [](Cpu& c) { pair(c, 0); }); stub(fn::mission::nextPair, [](Cpu& c) { pair(c, word(arg(c, 0) + 4) + 1); }); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, word(arg(c, 0)) == 0); }); stub(fn::other::stricmp, [](Cpu& c) { answer(c, u32(strcasecmp(chars(arg(c, 0)), chars(arg(c, 1))))); });
    stub(fn::luaReference::getFloatOrDefault, [](Cpu& c) { answerFloat(c, word(c.ecx) ? values.at(word(c.ecx)).number : 1.0); }); stub(fn::scriptArgs::toNumber, [](Cpu& c) { answerFloat(c, 1.0); }); stub(fn::script::BSP_LuaObject_GetVector3OrDefault, [](Cpu& c) { answer(c, block(12)); });
}
static u32 readClass(std::vector<std::pair<std::string, u32>> fields) {
    const u32 cls = block(0x400), entry = block(0x20); word(cls) = block(0x200); word(entry) = table(std::move(fields)); guest_test::logged = 0;
    game::h960230::VehicleClass_ReadLuaFields(pointer<game::h960230::VehicleClass>(cls), pointer<game::h960230::LuaObject>(entry)); return cls;
}
TEST("a loadout with a device that is none") {
    tables();
    const auto one = [](int device) { return table({{"Platform", number(device)}, {"Ammo", number(4)}, {"ReloadTime", number(60)}}); };
    const u32 loadouts = table({{"1", table({{"50", one(1)}})}, {"2", table({{"10", one(2)}, {"20", one(1)}, {"30", number(0)}, {"40", number(9)}})}, {"3", table({{"5", one(3)}, {"6", number(2)}})}, {"4", table({{"7", one(1)}})}});
    const u32 cls = readClass({{"Equipments", loadouts}});
    std::vector<std::vector<std::pair<u32, u32>>> read; for (u32 l = word(cls + 0x12C); l; l = word(l + 4)) { read.emplace_back(); for (u32 n = word(word(l + 8) + 4); n; n = word(n + 4)) read.back().push_back({word(word(n + 8)), word(word(n + 8) + 4)}); CHECK(word(word(l + 8)) == read.back().size()); }
    CHECK((read == std::vector<std::vector<std::pair<u32, u32>>>{{{50, 1}}, {{20, 1}, {30, 0}}})); CHECK(word(cls + 0x128) == 2); CHECK(guest_test::logged == 5);
}
static u32 platform, gun;                                                  // the platform that was read; the one device class there is
static u32 ring() { const u32 r = block(12); word(r) = word(r + 4) = r; return r; }
TEST("a gun platform whose Gun names a device that is none") {
    tables(); gun = block(0x100); word(gun + 4) = 5; stub(fn::weapons::BSP_DeviceClass_ResolveFromLua, [](Cpu& c) { answer(c, c.ecx == 1 ? gun : 0); });
    stub(fn::weapons::BSP_GunPlatform_Construct, [](Cpu& c) { platform = c.ecx; word(platform) = block(0x40); word(platform + 4) = 5; word(platform + 0x14) = ring(); word(platform + 0x20) = ring(); answer(c, platform); });
    for (const u32 f : {u32(fn::shared::makeValueNode), u32(fn::other::new_class_entry_00958e90)}) stub(f, [](Cpu& c) { const u32 n = block(12); word(n) = arg(c, 0); word(n + 4) = arg(c, 1); word(n + 8) = word(arg(c, 2)); answer(c, n); });
    stub(fn::mountArray::resize, [](Cpu& c) { word(c.ecx) = block(0x40); word(c.ecx + 4) = 16; });
    readClass({{"Platforms", table({{"1", table({{"Gun", table({{"1", number(1)}, {"2", number(3)}, {"3", number(1)}})}})}})}}); CHECK(guest_test::logged == 1);
    std::vector<u32> classes; for (u32 n = word(word(platform + 0x20)); n != word(platform + 0x20); n = word(n)) classes.push_back(word(n + 8)); CHECK((classes == std::vector<u32>{gun, gun}));
}
