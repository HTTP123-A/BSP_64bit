// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h7fcd90_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7fcd90 {
namespace {
// 7FCD90
void Rewards_EvaluateRankAward(Rewards* self, bool onlyNew) {
    struct { MissionScoreRecord part; u8 rest[528]; } record_{};
    MissionScoreRecord& record = record_.part;
    exe::MissionScoreRecord_Assign(&record, exe::MissionScoring_GetCommitRecord(g_E188A8));
    auto* awards = &self->field_A0;
    Object_3 iterator{};
    iterator.field_0.address = addressOf(&record.field_6C);
    iterator.field_4 = record.field_70->field_0;
    for (; iterator.field_4.get() != record.field_70.get(); exe::STL_NativeStringIntTree_IncrementIterator(&iterator)) {
        auto* badge = iterator.field_4.get();
        String name{};                                                     // the callee destroys it
        name.assign(badge->name);
        const bool earned = exe::ScoreTable_IsBadgeEarned(g_E188A8->scoreTable, name.length, name.characters);
        if (!onlyNew && earned) {
            *exe::STL_CaseInsensitiveStringIntMap_Index(awards, &badge->name) += badge->value;
            continue;
        }
        String rank{};
        rank.construct(pointer<char>(kText_RANK));
        bool isRank = false;
        if (badge->name.length == 0) isRank = rank.length == 0;
        else if (rank.length != 0) isRank = exe::stricmp(badge->name.characters, rank.characters) == 0;
        const bool take = !isRank && !earned;
        rank.destroy();
        if (take) {
            const s32 value = badge->value;
            *exe::STL_CaseInsensitiveStringIntMap_Index(awards, &badge->name) = value;
            continue;
        }
        if (!badge->name.characters.get() || exe::stricmp(badge->name.characters, kText_RANK) != 0) continue;
        String key{};
        key.construct(pointer<char>(kText_RANK));
        const bool higher = badge->value > *exe::STL_CaseInsensitiveStringIntMap_Index(awards, &key);
        key.destroy();
        if (!higher) continue;
        String key2{};
        key2.construct(pointer<char>(kText_RANK));
        *exe::STL_CaseInsensitiveStringIntMap_Index(awards, &key2) = badge->value;
        key2.destroy();
    }
    exe::MissionScoreRecord_Destruct(&record);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_Rewards_EvaluateRankAward), "auto_menu", "Rewards_EvaluateRankAward", GAME_MEMBER(Rewards_EvaluateRankAward)},
};
extern "C" const x32::Fn k3a_007FCD90 = GAME_MEMBER(Rewards_EvaluateRankAward); extern "C" void k3_007FCD90(x32::Cpu& c) { k3a_007FCD90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
