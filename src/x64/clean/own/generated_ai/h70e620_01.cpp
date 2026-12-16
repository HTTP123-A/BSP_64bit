// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h70e620_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h70e620 {
namespace {
// 70E620
void UnitGroup_ReadSceneFields(UnitGroup* self, Object_4* reader) {
    Ref<Observer> unit{};
    callVirtual(reader, 4, {0, kText_leader, 4, &unit});
    self->observer_14 = unit;
    callVirtual(reader, 4, {0, kText_type, 1, &self->field_4FC});
    callVirtual(reader, 4, {0, kText_shape, 1, &self->field_500});
    callVirtual(reader, 4, {0, kText_maxSpeed, 2, &self->field_504});
    callVirtual(reader, 1, {0, kText_unitList});
    self->memberCount = 0;
    for (s32 i = 0; callVirtual<bool>(reader, 5, {1, i}); ++i) {
        auto* member = &self->items_18[self->memberCount];
        callVirtual(reader, 1, {1, i});
        callVirtual(reader, 4, {0, kText_unitID, 4, &unit});
        member->observer_0 = unit;
        if (unit) {
            unit->unitGroup_284.address = addressOf(self);
            exe::Observer_RegisterPair(unit, self);
        }
        callVirtual(reader, 4, {0, kText_relativePosition, 5, &member->field_4});
        callVirtual(reader, 1, {0, kText_dist});
        for (s32 k = 0; k < 4; ++k) {
            callVirtual(reader, 1, {1, k});
            callVirtual(reader, 4, {0, kText_x, 2, &member->distX[k]});
            callVirtual(reader, 4, {0, kText_z, 2, &member->distZ[k]});
            callVirtual(reader, 2);
        }
        ++self->memberCount;
        callVirtual(reader, 2);
        callVirtual(reader, 2);
    }
    callVirtual(reader, 2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_UnitGroup_ReadSceneFields), "auto_ai", "UnitGroup_ReadSceneFields", GAME_MEMBER(UnitGroup_ReadSceneFields)},
};
extern "C" const x32::Fn k3a_0070E620 = GAME_MEMBER(UnitGroup_ReadSceneFields); extern "C" void k3_0070E620(x32::Cpu& c) { k3a_0070E620(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
