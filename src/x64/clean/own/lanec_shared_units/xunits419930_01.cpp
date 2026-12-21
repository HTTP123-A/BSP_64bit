// xunits419930_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xunits419930_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout419930 {
namespace {
// 837DE0
void* GameplaySettings_GetShipTuningBlock(GameplaySettings* self) {
    void* p = &self->field_80;
    if (g_E188A8->sessionMode == 0) return p;
    void* p2 = &self->field_F0;
    return p2;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_GameplaySettings_GetShipTuningBlock), "lanec_shared_units", "GameplaySettings_GetShipTuningBlock", GAME_MEMBER(GameplaySettings_GetShipTuningBlock)},
};
const bool installed = install(rows);
}  // namespace
}
