// xcamera_and_inputa92290b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa92290b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_inputa92290b {
namespace {
// A92290
// to be polished: plain form, because: plain form asked for
void enter_A92290(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = memory<u32>(ecx + 0x10);
    ecx = arg1;
    eax = memory<u32>(eax + ecx * 4);
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::camera::BSP_InputManager_GetContextLevel), "auto_camera_and_input", "InputManager_GetContextLevel", enter_A92290},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A92290 = &::game::xcamera_and_inputa92290b::enter_A92290; extern "C" void k3_00A92290(x32::Cpu& c) { k3a_00A92290(c); }   // K3 direct target (batch 6: adapter of this module)
