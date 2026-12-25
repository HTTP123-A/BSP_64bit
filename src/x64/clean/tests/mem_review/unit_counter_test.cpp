// unit_counter_test.cpp - DisplayUnitHP with dead units, or with a list that has no living one (shipped: chg_7, 02_holding_ceylon): own/script/objective_targets.cpp, and the message
// that brings the numbers of the units to a player (hud_counters.h 52CF60): a unit may die on the way. An objective of a player that nobody is (for_players.h).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/script/objective_targets.cpp"
#include "../../own/gui_call.cpp"
#include "../../../../game/ui/gui/gui_common.h"
#include "../../../../game/ui/gui/pick_counters.h"
namespace x32 { void reg_fn(const char*, u32, Fn, const char*) {} }
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static std::vector<u32> listed; static size_t next; static int shown, count;    // the units of the list; what the counter was given
TEST("a list with dead units") {
    guest_test::lenient = true; stub(fn::script::BSP_LuaValue_IsEntityHandle, [](Cpu& c) { answer(c, 1); }); word(u32(v::view)) = block(0x200); stub(fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, [](Cpu& c) { answer(c, 1); }); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, next >= listed.size()); }); stub(fn::mission::nextPair, [](Cpu&) { ++next; }); stub(fn::mission::asUserdata, [](Cpu& c) { answer(c, listed.at(next)); }); stub(fn::luaObject::isTable, [](Cpu& c) { answer(c, 1); });
    static const u32 empty = text(""); stub(fn::lua::text, [](Cpu& c) { answer(c, empty); }); stub(fn::hudCounters::sendDisplayUnitHP, [](Cpu& c) { ++shown; count = s32(word(arg(c, 1) + 4)); for (int i = 0; i < count; ++i) CHECK(word(word(arg(c, 1)) + 4 * u32(i)) != 0); });
    const u32 a = block(0x200), b = block(0x200); alignas(16) static char room[sizeof(script::Call)]; auto& call = *new (room) script::Call(x32::gp<script::LuaState>(block(4)));
    for (const auto& [list, wanted] : {std::pair{std::vector<u32>{a, 0, b}, 2}, {std::vector<u32>{0, a}, 1}, {std::vector<u32>{}, 0}, {std::vector<u32>{0, 0}, 0}}) { listed = list; next = 0; shown = count = 0; script::displayUnitHp(call); CHECK(count == wanted); CHECK(shown == (wanted ? 1 : 0)); }
}
TEST("an objective of a player's number that nobody has") {
    guest_test::lenient = true; static u32 number; const u32 game = block(0x2A000); word(u32(v::theGame)) = game; for (u32 i = 0; i < 8; ++i) word(game + 6348 + 4 * i) = block(0x60); stub(fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, [](Cpu& c) { answer(c, 2); });   // two arguments: side, player
    stub(fn::scriptArgs::toInteger, [](Cpu& c) { answer(c, number); }); stub(fn::mission::isWhole, [](Cpu& c) { answer(c, 1); }); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, 1); }); static const u32 empty = text(""); stub(fn::lua::text, [](Cpu& c) { answer(c, empty); });
    alignas(16) static char room[sizeof(script::Call)]; auto& call = *new (room) script::Call(x32::gp<script::LuaState>(block(4)));
    for (const int n : {8, 4000000, -1}) for (const auto command : {script::addObjectiveOf, script::addUnit, script::removeUnit}) { number = u32(n); guest_test::logged = 0; command(call); CHECK(guest_test::logged == 1); }
}
TEST("a unit that dies on the way of the message") {
    guest_test::lenient = true; using namespace gui::pick_counters; const u32 screen = block(0x200), m = block(sizeof(CounterMessage)), numbers = block(6), a = block(0x200); chars(numbers)[0] = 5; chars(numbers)[2] = 6; chars(numbers)[4] = 7; auto* message = x32::gp<CounterMessage>(m); message->units.data = x32::gp<uint16_t>(numbers); message->units.size = 3;
    static u32 list; list = block(8 * 16); word(gui::game::kFirstUnitHandle) = 0; word(gui::game::kFirstUnitHandle + 4) = 16; word(gui::game::kFirstUnitHandle + 0x48) = list; stub(u32(fn::hud::BSP_HudCounters_ShowUnitHP), [](Cpu& c) { ++shown; count = s32(word(arg(c, 0) + 4)); });
    for (const int living : {0, 1}) { word(list + 6 * 16 + 12) = living ? a : 0; shown = count = 0; applyCounterMessage(x32::gp<HudCountersScreen>(screen), 0, message); CHECK(shown == living); CHECK(count == living); }
}
