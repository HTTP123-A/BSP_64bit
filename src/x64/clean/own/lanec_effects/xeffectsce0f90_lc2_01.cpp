// xeffectsce0f90_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsce0f90_lc2_calls.h"

namespace game::xeffectsce0f90_lc2 {
namespace {
// CE0F90
s32 Static_DestroyTracerPool() {
    return exe::NativeTracerPool_Destroy(game::exe::var::data::data_109049C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_Static_DestroyTracerPool), "lanec_effects", "Static_DestroyTracerPool", GAME_STDCALL(Static_DestroyTracerPool)},
};
const bool installed = install(rows);
}  // namespace
}
