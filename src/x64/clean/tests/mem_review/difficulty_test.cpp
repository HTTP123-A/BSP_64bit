// difficulty_test.cpp - Globals.Difficulty of globals.lua with fewer numbers than there are difficulties: the loader fills the lists (87D7B0), a ship's damage asks the length (ships/hits.cpp 826F10).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/ships/hits.cpp"
#include "../../own/generated_script/xscript87d7b0f_01.cpp"
namespace fn = ::game::exe::fn; namespace v = ::game::exe::var;
static u32 settings;
TEST("the damage of a ship") {
    const u32 list = block(8), theGame = block(0x3000); settings = block(0x100); *x32::gp<float>(list) = 0.5f; *x32::gp<float>(list + 4) = 2.0f; word(settings + 0x20) = list; word(settings + 0x24) = list + 8; stub(fn::score::settings, [](Cpu& c) { answer(c, settings); });
    word(v::theGame) = theGame; auto* game = x32::gp<ships::Game>(theGame); game->sessionMode = 0; const u32 player = block(0x100), ship = block(0x1000); (&game->players[0])[0].address = player; game->localPlayer = 0;
    for (const auto& [difficulty, wanted] : {std::pair{0, 5.0f}, {1, 20.0f}, {2, 10.0f}, {-1, 10.0f}, {1000000, 10.0f}}) { game->difficulty = difficulty; CHECK(ships::byDifficulty(x32::gp<ships::Ship>(ship), 10.0f) == wanted); }
    word(settings + 0x20) = word(settings + 0x24) = 0; game->difficulty = 0; CHECK(ships::byDifficulty(x32::gp<ships::Ship>(ship), 10.0f) == 10.0f); game->sessionMode = 1; CHECK(ships::byDifficulty(x32::gp<ships::Ship>(ship), 10.0f) == 10.0f);
}
struct Reached {}; static int have, asked;                                 // Reached: the part after the lists
TEST("a list of the difficulties is too short") {
    guest_test::lenient = true; x32::cur()->cw = 0x27F; stub(fn::scriptArgs::toNumber, [](Cpu& c) { answerFloat(c, 2.0); }); stub(fn::mission::pairsOver, [](Cpu& c) { answer(c, 1); }); stub(fn::lua::byIndex, [](Cpu& c) { asked = s32(arg(c, 1)); answer(c, arg(c, 0)); });
    stub(fn::luaReference::getFloatOrDefault, [](Cpu&) { throw Reached{}; }); stub(fn::planes::luaIsNil, [](Cpu& c) { answer(c, asked > have); });
    stub(fn::other::STL_CheckedFloatVector_InsertOne_0045A120, [](Cpu& c) { const u32 l = c.ecx, n = (word(l + 8) - word(l + 4)) / 4, room = block(4 * n + 4); if (n) std::memcpy(chars(room), chars(word(l + 4)), 4 * n); word(room + 4 * n) = word(arg(c, 3)); word(l + 4) = room; word(l + 8) = word(l + 12) = room + 4 * n + 4; answer(c, word(l + 8)); });
    for (const int n : {0, 1, 3, 4}) { have = n; const u32 config = block(0x200); guest_test::logged = 0; try { game::call(fn::script::GlobalConfig_LoadFromLuaGlobals, config); } catch (Reached) {} for (const u32 l : {0x1Cu, 0x2Cu, 0x3Cu, 0x4Cu}) { CHECK((word(config + l + 8) - word(config + l + 4)) / 4 == u32(n > 3 ? n : 3)); CHECK(*x32::gp<float>(word(config + l + 4) + 8) == (n >= 3 ? (l == 0x1C || l == 0x4C ? 0.5f : 2.0f) : 1.0f)); } CHECK(guest_test::logged == (n < 3 ? 4 * (3 - n) : 0)); }
}
