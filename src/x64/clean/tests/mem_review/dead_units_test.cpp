// dead_units_test.cpp - script commands that get a unit which is dead (its table has no Ptr: 928C80) or a player's number no one has: they do nothing and go home by the
// usual way (own/script/dead_unit.h). The command is called as the game does, every other call answers 0.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_script/xscript894c00e_01.cpp"
#include "../../own/generated_script/xscript898490e_01.cpp"
#include "../../own/generated_script/xscript89faf0e_01.cpp"
#include "../../own/generated_script/xscript8a4300e_01.cpp"
#include "../../own/generated_script/xscript8ab850e_01.cpp"
#include "../../own/generated_script/xscript8bbe00e_01.cpp"
#include "../../own/generated_script/xscripta13a60e_01.cpp"
#include "../../own/generated_script/xscripta37650e_01.cpp"
#include "../../own/generated_script/xscripta37a00e_01.cpp"
#include "../../own/generated_script/xscript8ae760e_01.cpp"
#include "../../own/generated_script/xscripta38a50m_01.cpp"
#include "../../own/generated_script/xscript980e00e_01.cpp"
#include "../../own/generated_script/xscript8cc850e_01.cpp"
#include "../../own/generated_sound/xsound872670e_01.cpp"
#include "../../own/lanec_script/xscript88a720_01.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static u32 unit; static int number; static u32 closed;                       // what the arguments give; the calls of LuaStateOwner_Close
static void command(u32 address) {
    guest_test::lenient = true; closed = 0; guest_test::logged = 0;
    stub(fn::script::BSP_ObjectHandle_FromLuaTable, [](Cpu& c) { answer(c, unit); });
    stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, u32(number)); });
    stub(fn::mission::endScripts, [](Cpu&) { ++closed; });
    for (const u32 row : {u32(fn::planes::airBaseOf), u32(fn::other::BSP_AiGroup_SetCommand)}) stub(row, [](Cpu& c) { reads(c.ecx); answer(c, 0); });   // the game's own ones read the unit at once
    Cpu& c = *x32::cur(); const u32 esp = c.esp; c.esp -= 4; c.ecx = block(16); x32::call(c, address); CHECK(c.esp == esp); c.esp = esp;
}
#define DEAD(name, row) TEST("a dead unit: " name) { unit = 0; command(u32(row)); CHECK(guest_test::logged >= 1); CHECK(closed == 1); }
DEAD("RemoveAllAirBasePlanes", fn::script::LuaBinding_RemoveAllAirBasePlanes)
DEAD("ClearThink", fn::script::LuaBinding_ClearThink)
DEAD("JoinFormation", fn::script::LuaBinding_JoinFormation)
DEAD("Order", fn::script::LuaBinding_Order)
DEAD("SquadronSetBaseUnsupported", fn::script::LuaBinding_SquadronSetBaseUnsupported)
DEAD("EntityTurnToEntity", fn::script::LuaBinding_EntityTurnToEntity)
DEAD("PilotRetreat", fn::script::LuaBinding_PilotRetreat)
DEAD("SetRoleAvailable", fn::script::LuaBinding_SetRoleAvailable)
DEAD("FailureRepairEnable", fn::script::LuaBinding_FailureRepairEnable)
DEAD("GetCameraRelPosL", fn::script::LuaBinding_GetCameraRelPosL)
DEAD("EnableEngineSound", fn::sound::LuaBinding_EnableEngineSound)
DEAD("GetAirbaseOrders", fn::script::LuaBinding_GetAirbaseOrders)
DEAD("SetAirbaseOrders", fn::script::LuaBinding_SetAirbaseOrders)
DEAD("SortByDistance", fn::script::LuaBinding_SortByDistance)
TEST("a dead unit: AICreateGroup") {
    static int left = 1; const u32 list = block(4); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, u32(left-- <= 0)); }); stub(0x647A10, [=](Cpu& c) { word(c.ecx + 4) = list; word(c.ecx + 8) = list + 4; });
    command(u32(fn::script::LuaBinding_AICreateGroup)); CHECK(guest_test::logged == 2); CHECK(closed == 1);
}
DEAD("AIEnableGrouping", fn::script::LuaBinding_AIEnableGrouping)
DEAD("AIMergeGroups", fn::script::LuaBinding_AIMergeGroups)
DEAD("AISetCommand", fn::script::LuaBinding_AISetCommand)
TEST("a living unit still gets its command") {
    unit = block(0xA00); word(unit + 472) = 0; chars(unit)[476] = 1; command(u32(fn::script::LuaBinding_ClearThink)); CHECK(chars(unit)[476] == 0); CHECK(guest_test::logged == 0);
    static int joined, ordered; stub(fn::entity::requestJoinFormation, [](Cpu&) { ++joined; }); command(u32(fn::script::LuaBinding_JoinFormation)); CHECK(joined == 1); CHECK(guest_test::logged == 0);
}
TEST("a retreat from a map without a way out") { unit = block(0x200); command(u32(fn::script::LuaBinding_PilotRetreat)); CHECK(guest_test::logged == 1); CHECK(closed == 1); }
TEST("a dead unit in a list that is sorted") {
    static int left = 2; static u32 living; living = block(0x200); unit = block(0x200); static std::vector<float> far; stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, u32(left <= 0)); }); stub(fn::mission::nextPair, [](Cpu&) { --left; });
    stub(fn::mission::asUserdata, [](Cpu& c) { answer(c, left == 2 ? 0 : living); }); stub(u32(fn::other::fn_8CCA30), [](Cpu& c) { far.push_back(*x32::gp<float>(arg(c, 0) + 4)); });
    command(u32(fn::script::LuaBinding_SortByDistance)); CHECK((far == std::vector<float>{1e30f, 0.0f})); CHECK(closed == 1);
}
