// script_orders_test.cpp - script commands that met something that is not there: PilotGunFire of a squadron whose last plane is gone, the weapon of the player before a unit is bound to the
// weapon page, SpawnNew while a unit stands at a place that is no number, GetShipSpeed of a dead unit. script/orders.cpp, lua_binding_get_player_act_weapon.cpp, script/spawning.cpp, phy_port5.h 890EF0.
#include "guest_env.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/physics/physics_port/src/phy_port5.h"
#include "../../own/script/orders.cpp"
#define kRows kRowsOfSpawning                                             // two units of one namespace: their file-local tables
#include "../../own/script/spawning.cpp"
#undef kRows
#include "../../own/script/lua_binding_get_player_act_weapon.cpp"
#include "../../../../game/ui/gui/gui_abi.h"
#include "../../own/gui_call.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var; using Env = GuestEnv<phy::CallRet>;
static u32 thing(u32 bytes) { const u32 t = block(bytes), table = block(0x200); for (u32 i = 0; i < 0x200; i += 4) word(table + i) = 0x00F10000 + i; word(t) = table; return t; }
static u32 first, second;                                                  // the arguments 0 and 1 of the command
static script::Call& theCall() { alignas(16) static char room[sizeof(script::Call)]; return *new (room) script::Call(x32::gp<script::LuaState>(block(4))); }
TEST("PilotGunFire of a squadron without planes") {
    guest_test::lenient = true; first = thing(0x600); second = thing(0x600); static int orders; static u32 given; stub(fn::unit::orderGiven, [](Cpu& c) { ++orders; given = arg(c, 0); });
    stub(fn::scriptArgs::argument, [](Cpu& c) { word(arg(c, 0) + 8) = arg(c, 1); answer(c, arg(c, 0)); }); stub(fn::script::BSP_ObjectHandle_FromLuaTable, [](Cpu& c) { answer(c, word(c.ecx + 8) == 0 ? first : second); });
    stub(fn::ai::BSP_LuaObject_ReadCommandTarget, [](Cpu& c) { *x32::gp<u8>(c.ecx) = 1; word(c.ecx + 4) = second; answer(c, c.ecx); }); static u32 kinds; stub(0x00F1005C, [](Cpu& c) { answer(c, c.ecx == word(first + 0x3D0) ? kinds : 0); });
    orders = 0; word(first + 0x3CC) = 0; script::pilotGunFire(theCall()); CHECK(orders == 0);
    const u32 leader = thing(0xA00); word(first + 0x3CC) = 1; word(first + 0x3D0) = leader; kinds = 1; script::pilotGunFire(theCall()); CHECK(orders == 1); CHECK(given == u32(script::Order::Strafe)); kinds = 0; script::pilotGunFire(theCall()); CHECK(orders == 2); CHECK(given == u32(script::Order::StrafeWithTurrets));
}
TEST("the weapon of the player before a unit is bound") {
    guest_test::lenient = true; for (u32 k = 0; k < 7; ++k) word(v::data::data_E0CFC4 + 4 * k) = 1000 + k; static u32 name; stub(fn::script::BSP_LuaObject_PushCString, [](Cpu& c) { name = arg(c, 0); }); const auto ask = [] { Cpu& c = *x32::cur(); c.ecx = 0; name = 0; x32::call(c, 0x8BE2F0); return name; };
    const u32 view = block(0x100), selection = block(0x80); CHECK(ask() == 1000); word(v::view) = view; CHECK(ask() == 1000); word(view + 0x50) = selection; word(selection + 0x44) = 3; CHECK(ask() == 1003); word(selection + 0x44) = 7; CHECK(ask() == 1000);
}
TEST("a unit at a place that is no number while SpawnNew looks for one") {
    guest_test::lenient = true; const u32 theWorld = block(0x3000), world = block(0x700), unit = thing(0x400), node = block(12); word(v::theGame) = theWorld; owners::game<::game::Ref<script::Game>>().get()->world.address = world;
    auto* list = &x32::gp<script::World>(world)->lists[script::kVehicleList]; list->last.address = node; word(node + 8) = unit; auto* u = x32::gp<script::Unit>(unit); u->worldIsFresh = 1; u->side = 1;
    script::Vec3 out{}; const script::Vec3 from{0, 100, 0}, to{4000, 100, 0};
    const auto stands = [&](float x) { u->world.place = {x, 100, 0}; }; stands(0.0f); CHECK(script::findOnLine(from, to, 0, &out)); CHECK(out.x > 1900.0f && out.x < 2100.0f);      // 2000 m away from an enemy
    stands(__builtin_nanf("")); CHECK(script::findOnLine(from, to, 0, &out)); CHECK(out.x == 0.0f);
}
TEST("GetShipSpeed of a dead unit") {
    guest_test::lenient = true; static u32 unit; static float speed; static int pushed; stub(fn::script::BSP_ObjectHandle_FromLuaTable, [](Cpu& c) { answer(c, unit); }); stub(0x00F10038, [](Cpu& c) { answerFloat(c, 12.5); }); stub(fn::script::BSP_LuaObject_PushFloat, [](Cpu& c) { ++pushed; const u32 w = arg(c, 0); std::memcpy(&speed, &w, 4); });
    Env e; unit = thing(0x100); phy::lua_get_ship_speed(e, 0); CHECK(speed == 12.5f); unit = 0; phy::lua_get_ship_speed(e, 0); CHECK(speed == 0.0f); CHECK(pushed == 2);
}
