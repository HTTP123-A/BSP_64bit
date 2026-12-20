// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h7fcd90_calls.h"
#include "own/auto/checked_iterators.h"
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
    for (;; exe::STL_NativeStringIntTree_IncrementIterator(&iterator)) {
        checked::checkIteratorOwner(iterator.field_0.address, addressOf(&record.field_6C));
        if (iterator.field_4.get() == record.field_70.get()) break;
        checked::checkIteratorNode(iterator.field_0.address, iterator.field_4.address);
        auto* badge = iterator.field_4.get();
        String name{};                                                     // the callee destroys it
        name.assign(badge->name);
        const bool earned = exe::ScoreTable_IsBadgeEarned(g_E188A8->scoreTable, name.length, name.characters);
        if (!onlyNew && earned) {
            checked::checkIterator(iterator.field_4.address != at<u32>(iterator.field_0.address, 4));
            auto* award = exe::STL_CaseInsensitiveStringIntMap_Index(awards, &badge->name);
            checked::checkIterator(iterator.field_4.address != at<u32>(iterator.field_0.address, 4));
            *award += badge->value;
            continue;
        }
        String rank{};
        rank.construct(pointer<char>(kText_RANK));
        checked::checkIterator(iterator.field_4.address != at<u32>(iterator.field_0.address, 4));
        bool isRank = false;
        if (badge->name.length == 0) isRank = rank.length == 0;
        else if (rank.length != 0) isRank = exe::stricmp(badge->name.characters, rank.characters) == 0;
        const bool take = !isRank && !earned;
        rank.destroy();
        if (take) {
            if (iterator.field_4.address == at<u32>(iterator.field_0.address, 4)) {
                checked::checkIterator(false);
                checked::checkIterator(iterator.field_4.address != at<u32>(iterator.field_0.address, 4));
            }
            const s32 value = badge->value;
            *exe::STL_CaseInsensitiveStringIntMap_Index(awards, &badge->name) = value;
            continue;
        }
        checked::checkIterator(iterator.field_4.address != at<u32>(iterator.field_0.address, 4));
        if (!badge->name.characters.get() || exe::stricmp(badge->name.characters, kText_RANK) != 0) continue;
        String key{};
        key.construct(pointer<char>(kText_RANK));
        checked::checkIterator(iterator.field_4.address != at<u32>(iterator.field_0.address, 4));
        auto* previous = exe::STL_CaseInsensitiveStringIntMap_Index(awards, &key);
        const bool higher = badge->value > *previous;
        key.destroy();
        if (!higher) continue;
        String key2{};
        key2.construct(pointer<char>(kText_RANK));
        checked::checkIterator(iterator.field_4.address != at<u32>(iterator.field_0.address, 4));
        auto* current = exe::STL_CaseInsensitiveStringIntMap_Index(awards, &key2);
        *current = badge->value;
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
