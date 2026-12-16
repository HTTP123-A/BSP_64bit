// xphysicsc377f0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc377f0_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysicsc377f0_lc2 {
namespace {
// C377F0
s32 DynMath_Ccw(float x0, float y0, float x1, float y1, float x2, float y2) {
    const float x = (y2 - y0) * (x1 - x0) - (y1 - y0) * (x2 - x0);
    if (!(x > 0.0f)) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_DynMath_Ccw_00C377F0), "lanec_physics", "DynMath_Ccw", GAME_STDCALL(DynMath_Ccw)},
};
extern "C" const x32::Fn k3a_00C377F0 = GAME_STDCALL(DynMath_Ccw); extern "C" void k3_00C377F0(x32::Cpu& c) { k3a_00C377F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
