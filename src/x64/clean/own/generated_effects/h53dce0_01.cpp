// by hand: fix_network, 15.12.2026; the judge: proven
#include "h53dce0_calls.h"

namespace game::h53dce0 {
namespace {
// 53DCE0
void FreeCameraEffectEntry_Destruct(FreeCameraEffectEntry* self) {
    self->field_0 = kTable_FreeCameraEffectEntry;
    auto* pointEffect_2C = self->pointEffect_2C.get();
    if (pointEffect_2C) {
        exe::PointEffect_StopChildren(pointEffect_2C);
        pointEffect_2C->field_9 = 1;
    }
    auto* pointEffect_2C2 = self->pointEffect_2C.get();
    if (pointEffect_2C2) {
        letGo(pointEffect_2C2);
        self->pointEffect_2C.address = 0;
    }
}

x32::Rep rows[] = {
    {0x53DCE0, "auto_effects", "FreeCameraEffectEntry_Destruct", GAME_MEMBER(FreeCameraEffectEntry_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
