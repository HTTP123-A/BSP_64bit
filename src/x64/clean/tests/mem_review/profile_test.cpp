// profile_test.cpp - a player's profile of other game data or changed by hand: a difficulty the game does not have, a rank above the last. The reader that runs:
// generated_save/xsave7fdf00a_01.cpp (7FDF00); its archive functions take their arguments off the stack.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_save/xsave7fdf00a_01.cpp"
namespace fn = ::game::exe::fn;
static void does(u32 f, int n, std::function<void(Cpu&)> what) { stub(f, [n, what](Cpu& c) { what(c); const u32 back = word(c.esp); c.esp += 4 + 4 * n; (void)back; }); }
static std::map<std::string, s32> numbers; static std::string inside; static u32 rank;
namespace v = ::game::exe::var;
static u32 profile(const char* achievement) {
    for (const auto [at, name] : {std::pair{v::text::Difficulty, "Difficulty"}, {v::text::SelectedDifficulty, "SelectedDifficulty"}, {v::text::Achievements, "Achievements"}, {v::text::SavedLobbyFilters, "SavedLobbyFilters"}, {v::text::Unlocks, "Unlocks"}}) setText(at, name);
    const u32 archive = block(4), table = block(0x40), self = block(0x200), name = text(achievement); word(archive) = table; for (u32 i = 0; i < 8; ++i) word(table + 4 * i) = 0x100 + i;
    for (const u32 at : {0x14u, 8u, 0x70u, 0x88u, 0xA0u, 0xACu, 0xB8u, 0x94u, 0x7Cu, 0xC4u}) { const u32 head = block(0x40); word(self + at + 4) = head; word(head) = word(head + 4) = word(head + 8) = head; }
    const auto put = [](Cpu& c) { if (arg(c, 0) == 0 && arg(c, 2) == 1) if (const auto f = numbers.find(chars(arg(c, 1))); f != numbers.end()) word(arg(c, 3)) = u32(f->second); };
    does(0x101, 2, [](Cpu& c) { inside = arg(c, 0) == 0 ? chars(arg(c, 1)) : ""; }); does(0x102, 0, [](Cpu&) {}); does(0x103, 6, put); does(0x104, 4, put); does(0x105, 2, [](Cpu& c) { answer(c, arg(c, 0) == 0 && (!strcmp(chars(arg(c, 1)), "Achievements") || !strcmp(chars(arg(c, 1)), "SavedLobbyFilters"))); });
    does(0x106, 1, [name](Cpu& c) { const u32 l = arg(c, 0); word(l + 250 * 8) = inside == "Achievements"; word(l) = 0; word(l + 4) = name; });
    does(fn::other::BSP_NativeStringSet_EraseSubtree, 1, [](Cpu&) {}); does(fn::other::STL_NativeStringIntTree_EraseSubtree, 1, [](Cpu&) {}); static u32 hints; hints = block(0x20); does(fn::mission::hintsOwner, 0, [](Cpu& c) { answer(c, hints); }); does(fn::awards::counterFor, 1, [](Cpu& c) { answer(c, rank); });
    does(fn::other::BSP_NativeString_Resize, 2, [](Cpu& c) { word(c.ecx) = arg(c, 0); word(c.ecx + 4) = block(arg(c, 0) + 1); }); does(fn::other::memcpy, 0, [](Cpu& c) { std::memcpy(chars(arg(c, 0)), chars(arg(c, 1)), arg(c, 2)); });
    does(fn::app::BSP_SizedStoragePool_GetSingleton, 0, [](Cpu& c) { answer(c, 0x5000); }); does(fn::other::BSP_SizedStoragePool_ReturnBlock, 3, [](Cpu&) {}); does(fn::crt::newMemory, 0, [](Cpu&) { throw 1; });   // the scores behind it are another test
    Cpu& c = *x32::cur(); const u32 esp = c.esp; c.ecx = self; c.esp -= 8; word(c.esp) = 0; word(c.esp + 4) = archive; bool read = false; try { game::xsave7fdf00a::enter_7FDF00(c); } catch (int) { read = true; } CHECK(read); c.esp = esp; return self;
}
TEST("a difficulty the game does not have") {
    for (const auto [d, s, wantedD, wantedS] : {std::array{1, 2, 1, 2}, {0, 0, 0, 0}, {7, -3, 2, 0}, {3, 1000000, 2, 2}}) { rank = block(4); numbers = {{"Difficulty", d}, {"SelectedDifficulty", s}}; const u32 p = profile("GA_DB"); CHECK(s32(word(p + 0x5C)) == wantedD); CHECK(s32(word(p + 0x60)) == wantedS); }
}
TEST("a rank the game does not have") {
    for (const auto [name, saved, wanted] : {std::tuple{"RANK", 7, 7}, {"RANK", 20, 20}, {"RANK", 21, 20}, {"rank", 250, 20}, {"RANK", -1, 0}, {"RANKS", 250, 250}, {"GA_DB", 250, 250}}) { rank = block(4); numbers = {{name, saved}}; profile(name); CHECK(s32(word(rank)) == wanted); }
}
