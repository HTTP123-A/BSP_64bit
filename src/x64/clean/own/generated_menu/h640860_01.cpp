// by hand: fix_network, 15.12.2026; the judge: weak
#include "h640860_calls.h"

namespace game::h640860 {
namespace {
// 640860
s32 InGameHudMarkers_AcquireObjectiveMarker(InGameHudMarkers* self) {
    auto* child_4 = self->commandMarkers.field_4.get();
    auto* object = &self->commandMarkers;
    const u32 value = child_4 ? u32(object->field_8 - s32(addressOf(child_4)) >> 2) : 0u;
    if (self->usedCommandMarkers == value) {
        auto* allocate2 = as<HudColourIconSet>(allocate(24u));
        Ref<HudColourIconSet> local{};
        local.address = addressOf(allocate2);
        HudColourIconSet* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::HudColourIconSet_Construct(allocate2, self->page);
        }
        local.address = addressOf(construct);
        exe::function_640250(object, &local);
    }
    const u32 usedCommandMarkers = self->usedCommandMarkers;
    self->usedCommandMarkers = usedCommandMarkers + 1;
    auto* child_42 = object->field_4.get();
    if (child_42 && usedCommandMarkers < u32(object->field_8 - s32(addressOf(child_42)) >> 2)) {
        return child_42[s32(usedCommandMarkers)];
    }
    return object->field_4.get()[s32(usedCommandMarkers)];
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::freeArrow), "auto_menu", "InGameHudMarkers_AcquireObjectiveMarker", GAME_MEMBER(InGameHudMarkers_AcquireObjectiveMarker)},
};
const bool installed = install(rows);
}  // namespace
}
