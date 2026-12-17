// xscriptbd7a20q_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptbd7a20q_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscriptbd7a20q {
namespace {
// BD7A20
// to be polished: plain form, because: plain form asked for
void enter_BD7A20(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx += 4;
    { leaveTo(c, entry, game::exe::fn::script::BSP_LuaObjectVector_PopBack); return; }  // LuaObjectVector_PopBack
}

x32::Rep rows[] = {
    {s32(game::exe::fn::saved::leaveKey), "auto_script", "LuaReader_LeaveKeyThunk", enter_BD7A20},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BD7A20 = &::game::xscriptbd7a20q::enter_BD7A20; extern "C" void k3_00BD7A20(x32::Cpu& c) { k3a_00BD7A20(c); }   // K3 direct target (batch 6: adapter of this module)
