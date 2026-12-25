// names_and_kinds_test.cpp - what a script or a table names and is not there: shape 4 of a formation (shipped: chg_2_java, chg_9_coup; ports_ai_b2.h 70EFD0), a score player 9
// (lua_cpp/mission.h), a sound Category that is none (A7ACF0); and a command for ships or vehicles given to a squadron, a shorter object (script_bindings.h, devices.cpp).
// flags: -I../game/ui/gui/support_rings
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../../../game/ui/gui/gui_abi.h"
#include "../../own/gui_call.cpp"
#include "../../own/generated_sound/xsounda7abf0e_01.cpp"
#include "../../own/script/devices.cpp"
#include "../../../../game/script/lua_cpp/mission.h"
#include "../../../../game/script/lua_cpp/script_bindings.h"
#include "../../../../game/ai/ai/planner/ports_ai_b2.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
struct Machine {                                                           // what ports_ai_b2.h asks of its machine
    u32 theSettings = 0; static u32 most;
    u32 local(u32 n) { return block(n); } u32 u32_(u32 a) { return word(a); } u32 call(u32, u32) { return theSettings; } double r(double x) { return x; }
    uint32_t u32(uint32_t a) { return word(a); } float f32(uint32_t a) { if (a >= 0xE08FE0 && a < 0xE10000 && a > most) most = a; return *x32::gp<float>(a); } double f64(uint32_t a) { return *x32::gp<double>(a); } void w32(uint32_t a, uint32_t x) { word(a) = x; } void wf(uint32_t a, float x) { *x32::gp<float>(a) = x; }
};
uint32_t Machine::most = 0;
TEST("a formation has three shapes") {
    const u32 g = block(0x500); word(g + 0x4F8) = 24; word(g + 0x14) = 0x111; for (u32 i = 0; i < 24; ++i) word(g + 0x18 + 0x34 * i) = 0x111 + i; Machine m; m.theSettings = block(0x500); *x32::gp<float>(m.theSettings + 0x42C) = 100; for (u32 a = 0xE08FE0; a < 0xE09238; a += 4) *x32::gp<float>(a) = 1.0f;
    for (const u32 shape : {1u, 3u, 4u, 1000000u, 0xFFFFFFFFu}) { Machine::most = 0; *x32::gp<float>(g + 0x18 + 0x34 + 0x10) = 0; aip::grp_formshape_70efd0(m, g, &shape); CHECK(Machine::most < 0xE09238); CHECK(*x32::gp<float>(g + 0x28 + 0x34) == 100.0f); }
}
TEST("a score player who is not there") {                                  // any call of the game would end the test
    const u32 s = block(8 * 0x284); auto* scoring = x32::gp<lua_cpp::Scoring>(s); for (const u32 player : {8u, 9u, 0xFFFFFFFFu}) { lua_cpp::mission::setActionMedal(scoring, 0, player, nullptr, 1); lua_cpp::mission::forceRefresh(scoring, 0, player); }
}
TEST("a class of sounds that is none") {
    const u32 m = block(0xA0), list = block(12); word(m + 0x98) = list; word(m + 0x9C) = 3; const char* names[] = {"Warnings", "3DEffect", "Sonar"}; for (u32 i = 0; i < 3; ++i) { const u32 c = block(0x40); word(list + 4 * i) = c; word(c + 0x18) = u32(strlen(names[i])); word(c + 0x1C) = ::text(names[i]); } setText(v::text::n3DEffect, "3DEffect");
    stub(fn::other::stricmp, [](Cpu& c) { answer(c, u32(strcasecmp(chars(arg(c, 0)), chars(arg(c, 1))))); }); const auto find = [m](const char* n) { const u32 s = block(8); word(s) = u32(strlen(n)); word(s + 4) = *n ? ::text(n) : 0; return game::call<s32>(fn::mission::findSoundClass, m, {s}); };
    CHECK(find("Warnings") == 0); CHECK(find("sonar") == 2); CHECK(guest_test::logged == 0); CHECK(find("3DEfect") == 1); CHECK(find("") == 1); CHECK(guest_test::logged == 2); word(word(list + 4) + 0x18) = 0; CHECK(find("x") == 0);
}
static s32 kind; static u32 body;                                          // the unit that the script hands over: its kind, the object of its real length
template <class F> static void command(F work, s32 ofKind, u32 length) {
    guest_test::lenient = true; kind = ofKind; body = block(length); const u32 table = block(0x60); word(body) = table; word(table + 0x5C) = 0x00F10000; stub(0x00F10000, [](Cpu& c) { answer(c, u32(s32(arg(c, 0)) == kind)); });
    stub(u32(fn::script::BSP_ObjectHandle_FromLuaTable), [](Cpu& c) { answer(c, body); }); stub(u32(fn::scriptArgs::toNumber), [](Cpu& c) { answerFloat(c, 25.0); }); work();
}
TEST("a command for a ship, a squadron or a submarine that another unit gets") {
    auto* L = x32::gp<lua_cpp::LuaState>(block(0x100)); constexpr u32 anyUnit = 0x288;
    command([&] { lua_cpp::script_bindings::setShipMaxSpeed(L, 0); }, lua_cpp::kSquadron, 0x3E0); command([&] { lua_cpp::script_bindings::setShipMaxSpeed(L, 0); }, lua_cpp::kShip, 0xA00); CHECK(*x32::gp<float>(body + 0x9C0) == 25.0f);
    command([&] { lua_cpp::script_bindings::squadronSetTravelAlt(L, 0); }, lua_cpp::kShipOrWeaponUnit, anyUnit); command([&] { lua_cpp::script_bindings::squadronSetTravelAlt(L, 0); }, lua_cpp::kSquadron, 0x3E0); CHECK(*x32::gp<float>(body + 0x394) == 25.0f);
    command([&] { lua_cpp::script_bindings::squadronSetSpeed(L, 0); }, lua_cpp::kShipOrWeaponUnit, anyUnit); command([&] { lua_cpp::script_bindings::getSubmarineDepthLevel(L, 0); }, lua_cpp::kShip, 0xA00);
}
TEST("a vehicle's movement asked of a squadron") {
    auto* L = x32::gp<lua_cpp::LuaState>(block(0x100)); for (const s32 k : {0x18, 0x1A}) { command([&] { script::Call call(L); script::startVehicleAnim(call); }, k, 0x3E0); command([&] { script::Call call(L); script::stopVehicleAnim(call); }, k, 0x3E0); }
    command([&] { word(body + 0x70C) = 1; script::Call call(L); script::stopVehicleAnim(call); }, 7, 0x720); CHECK(word(body + 0x70C) == 0);
}
TEST("a number where a script text is expected") {                         // MissionNarrative("x", 5.0), Countdown(5, ...)
    const u32 given = block(sizeof(::script::CallValues)), list = block(3 * 20); auto* values = x32::gp<::script::CallValues>(given); values->values.first = decltype(values->values.first){x32::gp<void>(list)}; values->values.count = 3; const u32 string = block(8); word(string) = 4; word(string + 4) = text("Fire");
    word(list + 4) = 1; word(list + 8) = string; word(list + 20 + 4) = 3; word(list + 20 + 8) = 0x40A00000; word(list + 40 + 4) = 1; CHECK(values->text(0).view() == "Fire"); CHECK(values->text(1).view().empty()); CHECK(values->text(2).view().empty());
}
