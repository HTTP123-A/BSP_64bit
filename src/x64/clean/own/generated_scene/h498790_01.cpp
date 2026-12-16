// by hand: fix_network, 15.12.2026; the judge: weak
#include "h498790_calls.h"

namespace game::h498790 {
namespace {
// a number from 0 to 1 that depends on the seed alone
float randomFromSeed(s32 seed) { return float(s32(u32(seed * 0x7B913 + 0x67933) % 0x5A1C9u)) / 369097.0f; }

// 498790
// the member of the traffic at a cell; the first time it is asked for, it is made. Kind, place and direction depend on the cell alone
TrafficMember* TrafficCellTree_MemberAt(TrafficCellTree* self, s32 row, s32 column) {
    if (auto* const there = self->rows.first.get()[row].first.get()[column].get()) return there;

    NumberList seed{};        // row, column, what the number is for
    exe::NumberList_Append(&seed, &row);
    exe::NumberList_Append(&seed, &column);
    const s32 none = 0;
    exe::NumberList_Append(&seed, &none);

    const float besideX = (randomFromSeed(exe::NumberList_Hash(&seed)) - 0.5f) * self->spread;
    seed.last.get()[-1] = 1;
    const s32 hash = exe::NumberList_Hash(&seed);
    const float x = float(row) * self->cellSize + self->originX + besideX;
    const float besideZ = (randomFromSeed(hash) - 0.5f) * self->spread;
    const float z = self->cellSize * float(column) + self->originZ + besideZ;
    seed.last.get()[-1] = 2;
    const s32 kind = exe::WeightedIndex_PickBySeed(exe::NumberList_Hash(&seed), &self->weights);

    auto* const member = callVirtual<TrafficMember*>(self->kinds.first.get()[kind].get(), 2);
    Matrix still = kNoChange;
    callVirtual(member, 38, {0, g_E188A8->field_19CC, &still});
    callVirtual(member, 69, {self});
    callVirtual(member, 40);

    still = kNoChange;
    exe::Matrix_Copy4x4X87(&member->place, &still);
    seed.last.get()[-1] = 3;
    const float angle = randomFromSeed(exe::NumberList_Hash(&seed)) * 6.2831855f;
    exe::Matrix_SetRotationFromEuler(&member->place, 0.0f, angle, 0.0f);
    member->place.row[3][0] = x;
    member->place.row[3][1] = 0.0f;
    member->place.row[3][2] = z;
    self->rows.first.get()[row].first.get()[column].address = addressOf(member);
    if (seed.first) exe::free(seed.first);
    return member;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::trafficMember), "auto_scene", "TrafficCellTree_MemberAt", GAME_MEMBER(TrafficCellTree_MemberAt)},
};
const bool installed = install(rows);
}  // namespace
}
