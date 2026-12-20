// xships723840e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships723840e_calls.h"

namespace game::xships723840e {
namespace {
// 723840
void UnitPartCollision_WalkAllSegments(UnitPartCollision* self, s32 arg1) {
    const s32 value_C = self->field_C;
    s32 value{};
    if (value_C == 0) {
        value = 0;
    }
    else {
        const s32 value2 = (self->field_10 - value_C) / 44;
        value = value2;
    }
    const s32 value3 = 0;
    for (s32 i = 0; i < value; ++i) {
        checked::checkIndex<44>(advance(self, 8), i);
        const s32 value4 = highProductUnsigned(0x24924925u, u32(i));
        const s32 value5 = u32(s32(u32(i - value4) >> 1) + value4) >> 2;
        exe::UnitPartCollision_SegmentWalk(s32(u32(self->field_C) + u32(i) * 44), arg1, i - value5 * 7);
    }
}

// 724510
bool UnitPartCollisionShape_TraceSegment(UnitPartCollisionShape* self, s32 arg1, s32 arg2, s32 arg3) {
    const s32 node = self->node;
    return exe::GeomMesh_TraceSegmentIntoHitRecord(self->owner, node + 80, node + 144, arg1, arg2, arg3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::meetAll), "auto_ships", "UnitPartCollision_WalkAllSegments", GAME_MEMBER(UnitPartCollision_WalkAllSegments)},
    {EXE_ROW(fn::ships::UnitPartCollisionShape_TraceSegment), "auto_ships", "UnitPartCollisionShape_TraceSegment", GAME_MEMBER(UnitPartCollisionShape_TraceSegment)},
};
const bool installed = install(rows);
}  // namespace
}
