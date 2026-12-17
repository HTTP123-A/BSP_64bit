// xscript6b7e80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b7e80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6b7e80e {
namespace {
// 6B7E80
void LuaMachine_SetTop(LuaMachine* self, s32 extra, s32 arg1) {
    exe::function_A673E0(self->state, arg1, extra);
}

// 6B7E90
void LuaMachine_PushValue(LuaMachine* self, s32 index) {
    exe::function_A67570(self->state, index);
}

// ---- functions whose arguments come in registers
void enter_6B7E80(Cpu& c) { enterPrivate(c, 1, [&] { return LuaMachine_SetTop(incoming<LuaMachine*>(c.ecx), incoming<s32>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_LuaMachine_SetTop), "auto_script", "LuaMachine_SetTop", enter_6B7E80},
    {EXE_ROW(fn::script::BSP_LuaMachine_PushValue), "auto_script", "LuaMachine_PushValue", GAME_MEMBER(LuaMachine_PushValue)},
};
extern "C" const x32::Fn k3a_006B7E90 = GAME_MEMBER(LuaMachine_PushValue); extern "C" void k3_006B7E90(x32::Cpu& c) { k3a_006B7E90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006B7E80 = &::game::xscript6b7e80e::enter_6B7E80; extern "C" void k3_006B7E80(x32::Cpu& c) { k3a_006B7E80(c); }   // K3 direct target (batch 6: adapter of this module)
