// xscript6b80c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b80c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6b80c0e {
namespace {
// 6B80C0
void LuaMachine_PushBoolean(LuaMachine* self, s32 arg1) {
    exe::function_A67BC0(self->state, u8(arg1) != 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaMachine_PushBoolean), "auto_script", "LuaMachine_PushBoolean", GAME_MEMBER(LuaMachine_PushBoolean)},
};
extern "C" const x32::Fn k3a_006B80C0 = GAME_MEMBER(LuaMachine_PushBoolean); extern "C" void k3_006B80C0(x32::Cpu& c) { k3a_006B80C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
