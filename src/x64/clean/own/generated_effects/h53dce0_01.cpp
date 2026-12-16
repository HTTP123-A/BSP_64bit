// by hand: fix_network, 15.12.2026; the judge: proven
#include "h53dce0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::camera::BSP_FreeCameraEffectEntry_Destruct), "auto_effects", "FreeCameraEffectEntry_Destruct", GAME_MEMBER(FreeCameraEffectEntry_Destruct)},
};
extern "C" const x32::Fn k3a_0053DCE0 = GAME_MEMBER(FreeCameraEffectEntry_Destruct); extern "C" void k3_0053DCE0(x32::Cpu& c) { k3a_0053DCE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
