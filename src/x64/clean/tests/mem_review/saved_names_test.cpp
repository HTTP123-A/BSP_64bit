// saved_names_test.cpp - the parts of a player's profile whose entries are not what this game writes: an entry without a name, a party or a category of other game data,
// a difficulty that does not exist (mission/archive.h, score_archive.cpp, profile_archive.cpp); the list of keys of a Lua table (shared/named_keys.h).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/mission/score_archive.cpp"
#define rows rows2
#define installed installed2
#include "../../own/mission/profile_archive.cpp"
#undef rows
#undef installed
#include "../../own/shared/named_keys.h"
namespace mission {                                                         // the parts of the profile that these tests do not look at
void Profile::newProgress() {} void Profile::reset() {} void Profile::useDefaultFilters() {} void MissionProgress::read(const Archive&) {} void MissionProgress::write(const Archive&) const {} s32 MissionProgress::onlineScore() const { return 0; }
static s32 nowhere; s32& valueOf(NamedNumbers&, const char*) { return nowhere; } s32& valueOf(NamedNumbers&, const String&) { return nowhere; }
}
struct Entry { u32 kind, value; };
static std::vector<std::vector<Entry>> levels; static size_t depth; static std::map<std::string, s32> numbers;
static const mission::Archive& archive() {                                 // levels[n]: the entries of the part that is n deep
    const u32 a = block(4), t = block(0x40); word(a) = t; for (u32 i = 0; i < 8; ++i) word(t + 4 * i) = 0x100 + i;
    stub(0x101, [](Cpu&) { ++depth; }); stub(0x102, [](Cpu&) { --depth; }); stub(0x105, [](Cpu& c) { answer(c, arg(c, 0) == 0 && (!strcmp(chars(arg(c, 1)), "x") || numbers.count(chars(arg(c, 1))))); });
    const auto number = [](Cpu& c) { if (arg(c, 0) == 0 && arg(c, 2) == 1) { const auto f = numbers.find(chars(arg(c, 1))); if (f != numbers.end()) word(arg(c, 3)) = u32(f->second); } };
    stub(0x103, number); stub(0x104, number);
    stub(0x106, [](Cpu& c) { const u32 list = arg(c, 0); word(list + 250 * 8) = 0; if (depth - 1 < levels.size()) for (const Entry& e : levels[depth - 1]) { const u32 n = word(list + 250 * 8)++; word(list + 8 * n) = e.kind; word(list + 8 * n + 4) = e.value; } });
    depth = 0; return *x32::gp<mission::Archive>(a);
}
TEST("an entry without a name is no name") {
    levels = {{{0, text("one")}, {1, 1}, {2, 0x3F800000}, {0, text("two")}, {0, 0}}}; const auto& a = archive(); depth = 1; std::string all;
    for (const auto& e : mission::Archive::Names(a)) all += e.name.get(); CHECK(all == "onetwo"); CHECK(guest_test::logged == 1); int n = 0; for (const auto& e : mission::Archive::Names(a, true)) { (void)e; ++n; } CHECK(n == 5);
}
TEST("the names of a Lua table without its numbers") {
    const u32 list = block(sizeof(game::KeyList)); auto* k = x32::gp<game::KeyList>(list); k->count = 3; k->keys[0] = {1, 1}; k->keys[1] = {0, text("a")}; k->keys[2] = {2, 7};
    game::dropUnnamedKeys(list, "test"); CHECK(k->count == 1); CHECK(!strcmp(chars(k->keys[0].value), "a")); CHECK(guest_test::logged == 1); game::dropUnnamedKeys(list, "test"); CHECK(guest_test::logged == 1);
}
TEST("a party of other game data") {
    static const char* const words[] = {"none", "allied", "japanese", "neutral"}; for (u32 i = 0; i < 4; ++i) word(::game::exe::var::mission::partyNames + 4 * i) = text(words[i]);
    numbers = {{"allied", 5}, {"martian", 6}}; levels = {{{0, text("martian")}, {0, text("allied")}}}; auto* map = x32::gp<mission::Counts>(block(sizeof(mission::Counts))); map->construct();
    mission::readCounts(archive(), "x", *map, {mission::kParty}); int n = 0; for (const auto& item : *map) { ++n; CHECK(item.key == 1); CHECK(item.value == 5); } CHECK(n == 1); CHECK(guest_test::lastLog.find("martian") != std::string::npos);
}
TEST("a difficulty that does not exist") {
    guest_test::lenient = true; levels = {}; auto* profile = x32::gp<mission::Profile>(block(sizeof(mission::Profile))); profile->unlocks.construct(); profile->seenUnlocks.construct(); profile->achievements.construct(); profile->lobbyFilters.construct(); profile->seenHints.construct(); profile->checkpoints.construct();
    stub(::game::exe::fn::mission::hintsOwner, [profile](Cpu& c) { answer(c, ::game::addressOf(&profile->seenHints)); }); const auto& a = archive();
    for (const auto [d, s, wantedD, wantedS] : {std::array{1, 2, 1, 2}, {7, -3, 2, 0}, {3, 1000000, 2, 2}}) { depth = 0; numbers = {{"Difficulty", d}, {"SelectedDifficulty", s}}; profile->read(a); CHECK(profile->difficulty == wantedD); CHECK(profile->selectedDifficulty == wantedS); }
}
TEST("a rank the game does not have") {
    guest_test::lenient = true; auto* profile = x32::gp<mission::Profile>(block(sizeof(mission::Profile))); profile->unlocks.construct(); profile->seenUnlocks.construct(); profile->achievements.construct(); profile->lobbyFilters.construct(); profile->seenHints.construct(); profile->checkpoints.construct();
    stub(::game::exe::fn::mission::hintsOwner, [profile](Cpu& c) { answer(c, ::game::addressOf(&profile->seenHints)); }); const auto& a = archive();
    for (const auto [name, saved, wanted] : {std::tuple{"RANK", 7, 7}, {"RANK", 20, 20}, {"RANK", 21, 20}, {"RANK", 250, 20}, {"GA_DB", 250, 250}}) { levels = {{}, {{0, text(name)}}}; depth = 0; mission::nowhere = -1; numbers = {{name, saved}, {"Achievements", 1}}; profile->read(a); CHECK(mission::nowhere == wanted); }
}
