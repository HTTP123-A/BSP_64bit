// script_places_test.cpp - numbers of a mission script that choose one of a list (slot of an air base, side, score player, weapon and target, unit number):
// outside the list nothing happens. lua_types.h place(), script/bases.cpp, mission/scoring.cpp, xscript8566b0e (856A30), game_calls.h unitByNumber.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_script/xscript8566b0e_01.cpp"
#include "../../own/generated_script/xscript8bbe00e_01.cpp"
#include "../../own/script/bases.cpp"
#include "../../own/mission/scoring.cpp"
#include "../../own/gui_call.cpp"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace mission {                                                         // the lists of a record: nobody may ask for one here
s32& valueOf(game::Tree<NamedNumber>&, const game::String&) { static s32 none; printf("FAIL a list of a player who does not exist\n"); return none; }
s32 valueOrZero(const game::Tree<NamedNumber>&, const game::String&) { printf("FAIL a list of a player who does not exist\n"); return 0; }
}
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static std::vector<int> numbers; static u32 base;                          // the arguments of the call; argument 0 is the unit
static void arguments(std::vector<int> n) {
    numbers = n;
    for (const u32 f : {u32(fn::script::BSP_LuaStateOwner_ConstructBorrowed), u32(fn::script::BSP_LuaObject_OpenCallFrame), u32(fn::lua::end), u32(fn::mission::endScripts), u32(fn::luaObject::construct)}) stub(f, [](Cpu&) {});
    stub(u32(::game::exe::fn::scriptArgs::argument), [](Cpu& c) { word(arg(c, 0) + 8) = arg(c, 1); answer(c, arg(c, 0)); });
    stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, u32(numbers.at(word(c.ecx + 8)))); });
    stub(fn::script::BSP_ObjectHandle_FromLuaTable, [](Cpu& c) { answer(c, base); }); stub(fn::planes::airBaseOf, [](Cpu& c) { answer(c, c.ecx); });
}
static script::Call& theCall() { alignas(16) static char room[sizeof(script::Call)]; return *new (room) script::Call(::game::pointer<script::LuaState>(block(4))); }
TEST("a slot of an air base") {
    base = block(0x100); const u32 slots = block(3 * 0x58); word(base + 0x4C) = slots; word(base + 0x50) = 3;
    for (const int n : {0, -1, 4, 50, -2147483647 - 1, 2147483647}) { arguments({0, n, 1}); script::setAirBaseSlotReady(theCall()); }
    for (int i = 0; i < 3; ++i) CHECK(word(slots + i * 0x58 + 0x2C) == 0);
    arguments({0, 3, 1}); script::setAirBaseSlotReady(theCall()); CHECK(word(slots + 2 * 0x58 + 0x2C) != 0);
}
TEST("an input that does not exist is not on") {                             // the generated row runs, not that of script/screens.cpp
    using namespace game::xscript8bbe00e; const u32 manager = block(16), contexts = block(2 * 48); word(manager + 4) = contexts; word(manager + 8) = 2; static int on; guest_test::lenient = true; word(u32(v::data::data_F885EC)) = 1;
    word(contexts + 48 + 0x28) = 1; const float weight = 1.0f; std::memcpy(chars(contexts + 48 + 0x24), &weight, 4); stub(fn::input::get, [=](Cpu& c) { answer(c, manager); }); stub(fn::planes::pushYesNo, [](Cpu& c) { on = u8(arg(c, 0)); });
    for (const auto [n, wanted] : {std::pair{0, 0}, {1, 1}, {2, 0}, {-5, 0}, {100000, 0}, {-2147483647 - 1, 0}}) { arguments({n}); on = -1; LuaBinding_GetInputOn(::game::pointer<LuaBinding>(block(4))); CHECK(on == wanted); }
}
TEST("the place of a number in a list") {
    arguments({0, 1, 3, 4, -1}); auto& call = theCall(); CHECK(call.place(1, 3) == 1); CHECK(call.place(2, 3) == -1); CHECK(call.place(2, 3, 1) == 2); CHECK(call.place(0, 3, 1) == -1); CHECK(call.place(4, 3) == -1);
}
TEST("a weapon and target outside the table") {
    const u32 grid = block(0xCC + 12 * 97); auto* g = ::game::pointer<game::xscript8566b0e::FlagGridCC>(grid);
    for (const int column : {-1000, -1, 97, 5000}) { game::xscript8566b0e::FlagGridCC_SetCell(g, column, 0, 1); game::xscript8566b0e::FlagGridCC_SetCell(g, column, -1, 1); }
    game::xscript8566b0e::FlagGridCC_SetCell(g, 0, 12, 1); for (u32 a = 0; a < 0xCC + 12 * 97; ++a) CHECK(chars(grid)[a] == 0);
    game::xscript8566b0e::FlagGridCC_SetCell(g, 96, 11, 1); CHECK(chars(grid)[0xCC + 12 * 97 - 1] == 1);
}
TEST("a unit number that no table has") {
    const u32 low = block(16 * 16), high = block(4 * 16), unit = block(4); word(v::planes::lowNumbers) = 0; word(v::data::endOfFirstUnits) = 16; word(v::data::firstUnitTable) = low;
    word(v::planes::highNumbers) = 16; word(v::planes::highNumbers + 4) = 4; word(v::data::secondUnitTable) = high; word(low + 15 * 16 + 12) = unit; word(high + 3 * 16 + 12) = unit;
    for (const int n : {20, 21, 4000, 65535, -1}) CHECK(lua_cpp::unitByNumber(n) == nullptr);
    CHECK(::game::addressOf(lua_cpp::unitByNumber(15)) == unit); CHECK(::game::addressOf(lua_cpp::unitByNumber(19)) == unit);
}
TEST("the score of a player who does not exist") {
    auto* s = ::game::pointer<mission::Scoring>(block(sizeof(mission::Scoring))); game::String name{};
    for (const u32 player : {8u, 100u, 0xFFFFFFFFu}) {
        s->setCompleted(player, true); s->setMissionScore(player, name, 5); s->addMissionScore(player, name, 5); s->setActionScore(player, name, 5); s->addActionScore(player, name, 5);
        s->setCommandScore(player, name, 5); s->addCommandScore(player, name, 5); s->setMissionMedal(player, name, 1); s->setRanking(player, 1); CHECK(s->missionScore(player, name) == 0);
    }
}
