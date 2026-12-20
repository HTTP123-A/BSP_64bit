// by hand: fix_network, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h498790_calls.h"

namespace game::h498790 {
namespace {
// a number from 0 to 1 that depends on the seed alone
float randomFromSeed(s32 seed) { return float(s32(u32(seed * 0x7B913 + 0x67933) % 0x5A1C9u)) / 369097.0f; }

// 498790
// the member of the traffic at a cell; the first time it is asked for, it is made. Kind, place and direction depend on the cell alone
TrafficMember* TrafficCellTree_MemberAt(TrafficCellTree* self, s32 row, s32 column) {
    ::game::checked::checkIndexShift<4>(&self->rows, row);
    auto* cells = advance(self->rows.first, s32(u32(row) << 4));
    ::game::checked::checkIndex<4>(cells, column);
    if (auto* const there = advance(cells->first, s32(u32(column) * 4))->get()) return there;

    NumberList seed{};        // row, column, what the number is for
    exe::NumberList_Append(&seed, &row);
    exe::NumberList_Append(&seed, &column);
    const s32 none = 0;
    exe::NumberList_Append(&seed, &none);

    const float besideX = (randomFromSeed(exe::NumberList_Hash(&seed)) - 0.5f) * self->spread;
    const u32 end1 = seed.last.address;
    ::game::checked::checkIteratorRange(seed.first.address, end1);
    const u32 point1 = end1 - 4;
    ::game::checked::checkIterator(point1 <= seed.last.address && point1 >= seed.first.address);
    ::game::checked::checkIterator(point1 < seed.last.address);
    *pointer<s32>(point1) = 1;
    const s32 hash = exe::NumberList_Hash(&seed);
    const float x = float(row) * self->cellSize + self->originX + besideX;
    const float besideZ = (randomFromSeed(hash) - 0.5f) * self->spread;
    const float z = self->cellSize * float(column) + self->originZ + besideZ;
    const u32 end2 = seed.last.address;
    ::game::checked::checkIteratorRange(seed.first.address, end2);
    const u32 point2 = end2 - 4;
    ::game::checked::checkIterator(point2 <= seed.last.address && point2 >= seed.first.address);
    ::game::checked::checkIterator(point2 < seed.last.address);
    *pointer<s32>(point2) = 2;
    const s32 kind = exe::WeightedIndex_PickBySeed(exe::NumberList_Hash(&seed), &self->weights);

    ::game::checked::checkIndex<4>(&self->kinds, kind);
    auto* const member = callVirtual<TrafficMember*>(advance(self->kinds.first, s32(u32(kind) * 4))->get(), 2);
    Matrix still = kNoChange;
    callVirtual(member, 38, {0, g_E188A8->field_19CC, &still});
    callVirtual(member, 69, {self});
    callVirtual(member, 40);

    still = kNoChange;
    exe::Matrix_Copy4x4X87(&member->place, &still);
    const u32 end3 = seed.last.address;
    ::game::checked::checkIteratorRange(seed.first.address, end3);
    const u32 point3 = end3 - 4;
    ::game::checked::checkIterator(point3 <= seed.last.address && point3 >= seed.first.address);
    ::game::checked::checkIterator(point3 < seed.last.address);
    *pointer<s32>(point3) = 3;
    const float angle = randomFromSeed(exe::NumberList_Hash(&seed)) * 6.2831855f;
    exe::Matrix_SetRotationFromEuler(&member->place, 0.0f, angle, 0.0f);
    member->place.row[3][0] = x;
    member->place.row[3][1] = 0.0f;
    member->place.row[3][2] = z;
    ::game::checked::checkIndexShift<4>(&self->rows, row);
    auto* target = advance(self->rows.first, s32(u32(row) << 4));
    ::game::checked::checkIndex<4>(target, column);
    advance(target->first, s32(u32(column) * 4))->address = addressOf(member);
    if (seed.first) exe::free(seed.first);
    return member;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::trafficMember), "auto_scene", "TrafficCellTree_MemberAt", GAME_MEMBER(TrafficCellTree_MemberAt)},
};
const bool installed = install(rows);
}  // namespace
}
