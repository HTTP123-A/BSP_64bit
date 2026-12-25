// lua_numbers_test.cpp - numbers and names of mission scripts and class tables: Music_Control_SetLevel (generated_sound/xsounda782e0e_01.cpp A788A0), AddPowerup with a
// player or a class that does not exist (mr_rules3.h 8EDDC0), DamageSmoke without an effect (phy_port6_a831840.h 831840).
#include "guest_env.h"
#include "../../../../game/physics/physics_port/src/phy_port6_a831840.h"
#include "../../../../game/mission/mission_rules/src/mr_rules.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_sound/xsounda782e0e_01.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
TEST("a music level that does not exist") {
    const u32 stream = block(16), director = block(0x214); word(stream + 4) = 0; word(director + 8) = stream; stub(0x4254B0, [](Cpu&) {}); int asked = 0; stub(fn::files::BSP_StreamedDialogManager_RequestMusic, [&](Cpu& c) { ++asked; CHECK(arg(c, 0) >= director + 16 && arg(c, 0) < director + 448); if (const u32 held = arg(c, 1)) --word(held + 4); });
    for (u32 i = 0; i < 18; ++i) word(director + 16 + 24 * i) = 1; word(director + 0x208) = 100; for (const s32 side : {0, 1}) { word(director + 0x210) = u32(side); for (const s32 level : {8, 9, 17, -1, 1000000, 0}) game::call(0xA788A0, director, {level}); } CHECK(asked == 4); CHECK(guest_test::logged == 8); CHECK(word(director + 0x208) == 0);
}
static u32 klass; static std::vector<u32> dropped;
TEST("AddPowerup for nobody and of nothing") {
    using Env = GuestEnv<mr::CallRet>; guest_test::lenient = true; chars(v::modifiersOn)[0] = 1; word(mr::G_GAME) = block(0x3000); const u32 manager = block(0x400), head = block(0x24), node = block(0x24), klassRow = block(0x100); for (u32 k = 0; k < 8; ++k) word(manager + 0x20 + 12 * k + 4) = head;
    word(head) = word(head + 4) = head; stub(fn::mission::fn_8EBBE0, [=](Cpu& c) { word(node) = arg(c, 0); word(node + 4) = arg(c, 1); answer(c, node); }); stub(fn::script::BSP_PowerupItem_LoadLua, [](Cpu& c) { word(c.ecx + 4) = klass; }); int told = 0; stub(fn::other::BSP_WarningManager_ReportPowerup, [&](Cpu&) { ++told; });
    stub(fn::other::STL_List_BuyHeadNode_008E58C0, [](Cpu& c) { answer(c, block(12)); }); stub(fn::other::BSP_PowerUpManager_RemoveItem, [=](Cpu& c) { dropped.push_back(arg(c, 0)); word(head) = word(head + 4) = head; });
    for (const auto [side, known, wanted] : {std::tuple{0, true, 1}, {7, true, 1}, {8, true, 0}, {-1, true, 0}, {23, true, 0}, {1000000, true, 0}, {3, false, 0}}) { klass = known ? klassRow : 0; told = 0; dropped.clear(); word(head) = word(head + 4) = head; Env e; mr::powerup_grant_item_8eddc0(e, manager, u32(side), block(0x14)); CHECK(told == wanted); CHECK(dropped.size() == (known ? 0 : 1)); if (!known) CHECK(dropped[0] == node + 8); }
}
static std::map<u32, u32> names; static s32 number; static u32 effects;     // Lua object -> the name (or place) it was asked by
TEST("DamageSmoke without an effect") {
    using Env = GuestEnv<phy::CallRet>; guest_test::lenient = true; stub(fn::lua::byName, [](Cpu& c) { names[arg(c, 0)] = arg(c, 1); answer(c, arg(c, 0)); }); stub(fn::lua::byIndex, [](Cpu& c) { names[arg(c, 0)] = arg(c, 1); answer(c, arg(c, 0)); });
    stub(fn::luaObject::isTable, [](Cpu& c) { answer(c, names[c.ecx] == v::text::DamageSmoke); }); stub(fn::mission::isWhole, [](Cpu& c) { const u32 n = names[c.ecx]; answer(c, n >= 1 && n <= effects); }); stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, names[c.ecx] == v::text::MaxNumber ? u32(number) : 0); });
    stub(fn::units::effectByName, [](Cpu& c) { const u32 effect = block(16); word(effect + 4) = 5; word(c.ecx) = effect; answer(c, c.ecx); }); stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, 1); }); word(v::imports::interlockedDecrement) = 0x100; word(v::imports::interlockedIncrement) = 0x101; stub(0x100, [](Cpu& c) { answer(c, --word(arg(c, 0))); }); stub(0x101, [](Cpu& c) { answer(c, ++word(arg(c, 0))); });
    const u32 settings = block(0x800); stub(phy::p6a831840::GameSettings, [=](Cpu& c) { answer(c, settings); });
    for (const auto [most, count, wanted] : {std::array{5, 0, 0}, {5, 2, 5}, {-1, 2, 0}, {-1, 0, 0}}) { number = most; effects = u32(count); const u32 ship = block(0x1000); Env e; phy::ship_class_read_lua(e, ship, block(0x14)); CHECK(word(ship + 0x660) == u32(wanted)); }
}
TEST("a LandingShip whose class has an unknown Type") {
    using Env = GuestEnv<phy::CallRet>; guest_test::lenient = true; stub(fn::units::effectByName, [](Cpu& c) { word(c.ecx) = 0; answer(c, c.ecx); }); stub(fn::lua::byName, [](Cpu& c) { names[arg(c, 0)] = arg(c, 1); answer(c, arg(c, 0)); }); stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, 1); }); const u32 settings = block(0x800); stub(phy::p6a831840::GameSettings, [=](Cpu& c) { answer(c, settings); });
    stub(phy::p6a831840::GetIntOrDef, [](Cpu& c) { answer(c, names[c.ecx] == v::text::LandingShip ? 77 : arg(c, 0)); }); static u32 klass; const u32 boat = block(0x100), table = block(0x40); word(boat) = table; for (u32 i = 0; i < 16; ++i) word(table + 4 * i) = 0x200 + i; stub(0x206, [](Cpu& c) { answer(c, 1); });
    stub(fn::unitClass::byNumber, [](Cpu& c) { answer(c, c.ecx == 77 ? klass : 0); }); for (const u32 k : {0u, boat}) { klass = k; const u32 ship = block(0x1000); Env e; phy::ship_class_read_lua(e, ship, block(0x14)); CHECK(word(ship + 0x78C) == k); }
}
