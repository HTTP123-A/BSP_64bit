// xcamera_and_inputcd7dd0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputcd7dd0_lc3_calls.h"

namespace game::xcamera_and_inputcd7dd0_lc3 {
namespace {
// CD7DD0
s32 CameraPool_InitializeStatic() {
    exe::CameraPool_Construct(0x108FFB0u);
    return exe::function_BF6FF5(kFunction_CameraPool_DestroyStatic);
}

x32::Rep rows[] = {
    {0xCD7DD0, "lanec_camera_and_input", "CameraPool_InitializeStatic", GAME_STDCALL(CameraPool_InitializeStatic)},
};
const bool installed = install(rows);
}  // namespace
}
