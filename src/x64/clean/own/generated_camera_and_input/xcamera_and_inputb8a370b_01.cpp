// xcamera_and_inputb8a370b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputb8a370b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_inputb8a370b {
namespace {
// B8A370
// to be polished: plain form, because: plain form asked for
void enter_B8A370(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    eax = memory<u32>(ecx + 8);
    ecx = arg1;
    eax = memory<u32>(eax + ecx * 4);
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_TrackItem_GetTrackUnchecked), "auto_camera_and_input", "TrackItem_GetTrackUnchecked", enter_B8A370},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B8A370 = &::game::xcamera_and_inputb8a370b::enter_B8A370; extern "C" void k3_00B8A370(x32::Cpu& c) { k3a_00B8A370(c); }   // K3 direct target (batch 6: adapter of this module)
