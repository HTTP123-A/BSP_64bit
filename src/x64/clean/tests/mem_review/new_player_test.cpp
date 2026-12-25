// new_player_test.cpp - the profile of a player who has nothing yet: the first save of a new player, the first mission won, the first unlock, bonus and hint, another new player
// behind him in the same start of the game. What is written is read again by the two readers (generated_save/xsave7fdf00a_01.cpp 7FDF00, the one that runs, and Profile::read).
// The archive here is strict: a part or a value that is asked for and is not there ends the game's script with "attempt to index a nil value" - here it is a FAIL.
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#define rows progressRows
#define installed progressInstalled
#include "../../own/mission/mission_progress.cpp"
#undef rows
#undef installed
#define rows scoreRows
#define installed scoreInstalled
#include "../../own/mission/score_archive.cpp"
#undef rows
#undef installed
#define rows recordRows
#define installed recordInstalled
#include "../../own/mission/score_record.cpp"
#undef rows
#undef installed
#define rows profileRows
#define installed profileInstalled
#include "../../own/mission/profile.cpp"
#undef rows
#undef installed
#define rows archiveRows
#define installed archiveInstalled
#include "../../own/mission/profile_archive.cpp"
#undef rows
#undef installed
#include "../../own/generated_save/xsave7fdf00a_01.cpp"
namespace fn = ::game::exe::fn; namespace var = ::game::exe::var;
using mission::Profile; using mission::ScoreRecord; using game::OwnedString; using game::String; using game::addressOf;

// ---- the archive: a tree of named values
struct Part { std::string key; u32 kind = 9; std::string text; u32 value = 0; std::vector<Part> parts; Part* find(const std::string& k) { for (Part& p : parts) if (p.key == k) return &p; return nullptr; } };
static Part file; static std::vector<Part*> open;
static std::string key(Cpu& c) { return arg(c, 0) == 1 ? "#" + std::to_string(s32(arg(c, 1))) : chars(arg(c, 1)); }
static void missing(const std::string& k) { std::string where; for (Part* p : open) where += p->key + "."; printf("FAIL %s%s is asked for and is not there\n", where.c_str(), k.c_str()); ++guest_test::failed; }
static void takeOut(Cpu& c, Part* p, const std::string& k) {                    // kind and place are the 3rd and 4th argument
    const u32 kind = arg(c, 2), to = arg(c, 3);
    if (!p) return missing(k);
    if (kind == 0) { CHECK(p->kind == 0); x32::gp<String>(to)->assign(p->text); } else if (kind == 3) { CHECK(p->kind == 3); *chars(to) = char(p->value); } else if (kind == 2 && p->kind == 1) { const float f = float(s32(p->value)); word(to) = std::bit_cast<u32>(f); } else { CHECK(p->kind == kind); word(to) = p->value; }
}
static void does(u32 f, int n, std::function<void(Cpu&)> what) { stub(f, [n, what](Cpu& c) { what(c); c.esp += 4 + 4 * n; }); }
static const mission::Archive& archive(bool writes) {
    const u32 a = block(16), t = block(0x40), first = writes ? 0x100 : 0x110; word(a) = t; for (u32 i = 0; i < 8; ++i) word(t + 4 * i) = first + i;
    if (writes) file = {}; open = {&file};
    does(0x101, 2, [](Cpu& c) { const std::string k = key(c); Part* p = open.back(); CHECK(!p->find(k)); p->parts.push_back({k}); open.push_back(p->find(k)); }); does(0x102, 0, [](Cpu&) { open.pop_back(); CHECK(!open.empty()); });
    does(0x103, 4, [](Cpu& c) { const std::string k = key(c); CHECK(!k.empty()); CHECK(!open.back()->find(k)); Part p{k, arg(c, 2)}; if (p.kind == 0) { CHECK(arg(c, 3) != 0); p.text = chars(arg(c, 3)); } else p.value = arg(c, 3); open.back()->parts.push_back(p); });
    does(0x111, 2, [](Cpu& c) { const std::string k = key(c); Part* p = open.back()->find(k); if (!p || p->kind != 9) { missing(k); static Part none; p = &none; } open.push_back(p); }); does(0x112, 0, [](Cpu&) { open.pop_back(); CHECK(!open.empty()); });
    does(0x113, 6, [](Cpu& c) { Part* p = open.back()->find(key(c)); if (p) return takeOut(c, p, ""); if (arg(c, 4) == 3) *chars(arg(c, 3)) = char(arg(c, 5)); else word(arg(c, 3)) = arg(c, 5); });
    does(0x114, 4, [](Cpu& c) { const std::string k = key(c); takeOut(c, open.back()->find(k), k); }); does(0x115, 2, [](Cpu& c) { answer(c, open.back()->find(key(c)) != nullptr); });
    does(0x116, 1, [](Cpu& c) { const u32 l = arg(c, 0); u32 n = 0; for (Part& p : open.back()->parts) { const bool number = p.key[0] == '#'; word(l + 8 * n) = number; word(l + 8 * n++ + 4) = number ? u32(std::stoi(p.key.substr(1))) : text(p.key.c_str()); } word(l + 250 * 8) = n; });
    return *x32::gp<mission::Archive>(a);
}
static Part* at(std::initializer_list<const char*> path) { Part* p = &file; for (const char* k : path) if (!(p = p->find(k))) return nullptr; return p; }

// ---- the game round the profile: the lists and trees of its library over the containers of own/shared
static int refreshed;
static Profile& newGame() {
    static const char* const parties[] = {"none", "allied", "japanese", "neutral"}; for (u32 i = 0; i < 4; ++i) word(var::mission::partyNames + 4 * i) = text(parties[i]);
    for (u32 i = 0; i < 19; ++i) word(var::ship::categoryNamed + 4 * i) = text(("category" + std::to_string(i)).c_str());
    for (const auto [a, s] : {std::pair{var::text::Achievements, "Achievements"}, {var::text::AlliedNoseArt, "AlliedNoseArt"}, {var::text::AllSeenHints, "AllSeenHints"}, {var::text::arraySize, "arraySize"}, {var::text::Bonus, "Bonus"}, {var::text::Difficulty, "Difficulty"},
             {var::text::DropRateDC, "DropRateDC"}, {var::text::DropRateTC, "DropRateTC"}, {var::text::filterFreeSlots, "filterFreeSlots"}, {var::text::filterLatency, "filterLatency"}, {var::text::filterPlayerCount, "filterPlayerCount"}, {var::text::JapanNoseArt, "JapanNoseArt"},
             {var::text::PlayerProfile, "PlayerProfile"}, {var::text::SavedLobbyFilters, "SavedLobbyFilters"}, {var::text::Score, "Score"}, {var::text::SeenUnlocks, "SeenUnlocks"}, {var::text::SelectedDifficulty, "SelectedDifficulty"}, {var::text::SelectedMissionID, "SelectedMissionID"},
             {var::text::Unlocks, "Unlocks"}, {var::text::Version, "Version"}, {var::text::Voice, "Voice"}}) setText(a, s);
    using Strings = mission::Tree<String>; using Texts = mission::List<String>; using Bytes = mission::List<u8>;
    does(fn::awards::counterFor, 1, [](Cpu& c) { answer(c, addressOf(&mission::valueOf(*x32::gp<mission::NamedNumbers>(c.ecx), *x32::gp<String>(arg(c, 0))))); });
    does(fn::stl::nativeStringSetCIInsert, 2, [](Cpu& c) { x32::gp<Strings>(c.ecx)->insert(*x32::gp<String>(arg(c, 1)), mission::NameOrder()); answer(c, arg(c, 0)); });
    does(fn::other::BSP_NativeStringSet_EraseSubtree, 1, [](Cpu& c) { x32::gp<Strings>(c.ecx)->clear(); }); does(fn::other::STL_NativeStringIntTree_EraseSubtree, 1, [](Cpu& c) { x32::gp<mission::NamedNumbers>(c.ecx)->clear(); });
    does(fn::other::BSP_PooledStringList_ClearStorage, 0, [](Cpu& c) { x32::gp<Texts>(c.ecx)->clear(); });
    does(fn::other::BSP_AllocateNativeFileblockGateNode, 3, [](Cpu& c) { const u32 n = take(12); word(n) = arg(c, 0); word(n + 4) = arg(c, 1); *chars(n + 8) = *chars(arg(c, 2)); answer(c, n); });
    does(fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 3, [](Cpu& c) { const u32 n = take(16); word(n) = arg(c, 0); word(n + 4) = arg(c, 1); x32::gp<String>(n + 8)->construct(*x32::gp<String>(arg(c, 2))); answer(c, n); });
    for (const u32 f : {u32(fn::other::STL_list_GrowSizeChecked_007fa3a0), u32(fn::other::BSP_NativeAliasList_GrowCount)}) does(f, 1, [](Cpu& c) { word(c.ecx + 8) += arg(c, 0); });
    does(fn::other::STL_CheckedNativeStringVector_Append_00450540, 1, [](Cpu& c) { x32::gp<mission::Vector<String>>(c.ecx)->append(*x32::gp<String>(arg(c, 0))); });
    does(fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, 5, [](Cpu& c) { x32::gp<mission::Vector<String>>(c.ecx)->clear(); });
    does(fn::other::STL_ProfileTransientTree_EraseSubtree, 1, [](Cpu& c) { printf("FAIL a checkpoint before the first one\n"); ++guest_test::failed; });
    does(fn::crt::newMemory, 0, [](Cpu& c) { answer(c, take(arg(c, 0))); }); does(fn::ship::deleteSlot, 0, [](Cpu& c) { give(arg(c, 0)); }); does(fn::other::memcpy, 0, [](Cpu& c) { std::memcpy(chars(arg(c, 0)), chars(arg(c, 1)), arg(c, 2)); });
    does(fn::app::BSP_SizedStoragePool_GetSingleton, 0, [](Cpu& c) { answer(c, 0x5000); }); does(fn::other::BSP_SizedStoragePool_ReturnBlock, 3, [](Cpu& c) { give(arg(c, 0)); });
    does(fn::script::BSP_MissionProgress_SumMultiScores, 0, [](Cpu& c) { answer(c, u32(x32::gp<mission::MissionProgress>(c.ecx)->onlineScore())); });
    static u32 hints; hints = block(0x20); does(fn::mission::hintsOwner, 0, [](Cpu& c) { answer(c, hints); }); does(fn::mission::checkpoints, 0, [](Cpu& c) { answer(c, 0x20); }); does(fn::mission::refreshCheckpoint, 0, [](Cpu&) { ++refreshed; });
    does(fn::mission::resetControls, 0, [](Cpu&) {}); does(fn::mission::resetGameSettings, 0, [](Cpu&) {});
    word(var::theGame) = block(0x3000); refreshed = 0; return *mission::profile().construct();
}
static void save(Profile& p) { p.write(archive(true)); CHECK(open.size() == 1); }
enum Reader { kRuns, kOurs };
static void load(Profile& p, Reader r) {                                    // a player signs in: first everything is empty (67CC60), then the file is read
    p.reset(); const mission::Archive& a = archive(false); const int before = refreshed; Cpu& c = *x32::cur(); const u32 esp = c.esp;
    if (r == kOurs) p.read(a); else { c.ecx = addressOf(&p); c.esp -= 8; word(c.esp) = 0; word(c.esp + 4) = addressOf(&a); game::xsave7fdf00a::enter_7FDF00(c); CHECK(c.esp == esp); c.esp = esp; }
    CHECK(open.size() == 1); CHECK(refreshed == before + 1);
}
static bool same(const Part& a, const Part& b) { if (a.key != b.key || a.kind != b.kind || a.text != b.text || a.value != b.value || a.parts.size() != b.parts.size()) { printf("different: %s / %s\n", a.key.c_str(), b.key.c_str()); return false; } for (size_t i = 0; i < a.parts.size(); ++i) if (!same(a.parts[i], b.parts[i])) return false; return true; }
static ScoreRecord& won(s32 difficulty, s32 total, s32 medal) {
    ScoreRecord& r = *x32::gp<ScoreRecord>(block(sizeof(ScoreRecord))); r.construct(); r.completed = 1; r.ranking = medal; r.difficulty = difficulty; r.playTime = 600; r.completionTime = 500; r.total = total; r.winnerMode = 1 << difficulty; r.mapUsage = 0.5f; r.usedSlot = 0; return r;
}

TEST("a new player: the first save is whole and the next start reads it") {
    for (const Reader r : {kRuns, kOurs}) {
        Profile& p = newGame(); p.setName(OwnedString("Nimitz")); save(p);
        const Part* v = at({"PlayerProfile", "Version"}); CHECK(v && v->value == 2); const Part* n = at({"PlayerProfile", "Name"}); CHECK(n && n->text == "Nimitz"); const Part* rank = at({"PlayerProfile", "Achievements", "RANK"}); CHECK(rank && rank->value == 1);
        CHECK(at({"PlayerProfile", "Unlocks"})); CHECK(at({"PlayerProfile", "Bonus"})); CHECK(!at({"PlayerProfile", "SeenUnlocks"})); CHECK(!at({"PlayerProfile", "AllSeenHints"})); CHECK(at({"PlayerProfile", "Score", "missionScores"}));
        const Part first = file; load(p, r); CHECK(p.unlocks.isEmpty()); CHECK(p.seenHints.isEmpty()); CHECK(p.progress->missions.isEmpty()); CHECK(p.difficulty == 1); CHECK(p.selectedDifficulty == 1); CHECK(p.onlineScore == 0);
        CHECK(p.lobbyFilters.count == 9); p.setName(OwnedString("Nimitz")); save(p); CHECK(same(first, file));
    }
}
TEST("the first mission won") {
    for (const Reader r : {kRuns, kOurs}) for (const s32 difficulty : {0, 1, 2}) {
        Profile& p = newGame(); const OwnedString jm01("jm01"), jm02("jm02"); CHECK(!p.progress->isCompleted(jm01));
        p.progress->commit(jm01, won(difficulty, 4200, 2)); CHECK(p.progress->isCompleted(jm01)); CHECK(!p.progress->isCompleted(jm02)); CHECK(p.progress->missions.count == 1); save(p);
        const auto in = [](const char* what) { const Part* v = at({"PlayerProfile", "Score", "missionScores", "jm01", "sum", what}); return v ? s32(v->value) : -1; };
        CHECK(in("mission_completed") == 1); CHECK(in("ranking") == 2); CHECK(in("difficulty") == (difficulty ? difficulty : -1)); CHECK(in("completion_time") == std::bit_cast<s32>(500.0f));   // a 0 is not written
        load(p, r); CHECK(p.progress->isCompleted(jm01)); const ScoreRecord& s = p.progress->missionOf(jm01).sum; CHECK(p.progress->missions.count == 1); CHECK(s.ranking == 2); CHECK(s.completionTime == 500); CHECK(s.difficulty == difficulty); CHECK(s.winnerMode == 1 << difficulty);
        for (s32 d = 0; d < 3; ++d) { CHECK(s.bestCompleted[d] == (d == difficulty)); CHECK(s.bestTotal[d] == (d == difficulty ? 4200 : 0)); } CHECK(mission::valueOf(p.progress->bestAlone, jm01) == 4200);
        p.progress->commit(jm01, won(difficulty, 5000, 1)); CHECK(p.progress->missionOf(jm01).count == 2); CHECK(p.progress->missionOf(jm01).sum.ranking == 2); CHECK(mission::valueOf(p.progress->bestAlone, jm01) == 5000);   // and once more
    }
}
TEST("the first loss, and a mission that is only looked at in the menu") {       // 594B60 asks for the sum of the selected mission: an empty one is made
    for (const Reader r : {kRuns, kOurs}) {
        Profile& p = newGame(); const OwnedString jm01("jm01"), jm02("jm02"); ScoreRecord& lost = won(1, 0, 0); lost.completed = 0; p.progress->commit(jm01, lost); p.progress->missionOf(jm02); save(p); CHECK(!at({"PlayerProfile", "Score", "missionScores", "jm01", "sum", "mission_completed"}));
        load(p, r); CHECK(p.progress->missions.count == 2); CHECK(!p.progress->isCompleted(jm01)); CHECK(!p.progress->isCompleted(jm02)); CHECK(p.progress->missionOf(jm01).count == 1); CHECK(p.progress->missionOf(jm02).count == 0);
    }
}
TEST("the first unlock, bonus, hint and medal") {
    for (const Reader r : {kRuns, kOurs}) {
        Profile& p = newGame(); CHECK(!p.hasNewUnlock()); const OwnedString unlock("vc_166"), hint("BASICSHIP"), bonus("JM2_GOLD"), title("t"); p.newUnlocks.insert(unlock, mission::NameOrder()); CHECK(p.hasNewUnlock()); p.unlocks.insert(unlock, mission::NameOrder()); CHECK(!p.hasNewUnlock());
        p.addBonus(bonus, title, title, title); p.addBonus(bonus, title, title, title); CHECK(p.bonusNames.size() == 1); CHECK(p.newBonuses.size() == 1); p.seenHints.append(hint); p.seenUnlocks.insert(unlock, mission::NameOrder()); mission::valueOf(p.achievements, "GA_DB") = 3; save(p);
        load(p, r); CHECK(p.unlocks.count == 1); CHECK(p.unlocks.find(unlock, mission::NameOrder()) != p.unlocks.endNode()); CHECK(p.seenUnlocks.count == 1); CHECK(p.seenHints.count == 1); CHECK(p.bonusNames.size() == 1); CHECK(mission::valueOf(p.achievements, "GA_DB") == 3); CHECK(mission::valueOf(p.achievements, "RANK") == 1);
    }
}
TEST("a second new player in the same start of the game") {
    for (const Reader r : {kRuns, kOurs}) {
        Profile& p = newGame(); p.setName(OwnedString("Halsey")); save(p); const Part empty = file; p.setName(OwnedString("Nimitz")); const OwnedString jm01("jm01"), some("x"); p.progress->commit(jm01, won(1, 4200, 2)); p.unlocks.insert(some, mission::NameOrder()); p.seenUnlocks.insert(some, mission::NameOrder());
        p.seenHints.append(some); p.addBonus(some, some, some, some); p.difficulty = p.selectedDifficulty = 2; p.selectedMission.assign("jm01"); p.japaneseNoseArt = p.alliedNoseArt = 4; p.dropRateTC = p.dropRateDC = 5; p.filterCount = 9; p.filterLatency = 3; mission::valueOf(p.achievements, "GA_DB") = 3; save(p); const Part nimitz = file;
        p.reset(); p.setName(OwnedString("Halsey")); save(p); CHECK(same(empty, file)); file = nimitz; load(p, r); p.setName(OwnedString("Nimitz")); save(p); CHECK(same(nimitz, file));          // and back to the first one
    }
}
