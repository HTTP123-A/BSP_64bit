// xscript6b80e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b80e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6b80e0e {
namespace {
// 6B80E0
void LuaMachine_PushNumber(LuaMachine* self, float x1) {
    exe::function_A679D0(self->state, lowWord(x1), highWord(x1));
}

// 6B8130
void LuaMachine_PushNil(LuaMachine* self) {
    auto* state = self->state.get();
    state->field_8->field_8 = 0;
    state->field_8.address = addressOf(advance(state->field_8.get(), 16));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_LuaMachine_PushNumber), "auto_script", "LuaMachine_PushNumber", GAME_MEMBER(LuaMachine_PushNumber)},
    {EXE_ROW(fn::script::BSP_LuaMachine_PushNil), "auto_script", "LuaMachine_PushNil", GAME_MEMBER(LuaMachine_PushNil)},
};
extern "C" const x32::Fn k3a_006B80E0 = GAME_MEMBER(LuaMachine_PushNumber); extern "C" void k3_006B80E0(x32::Cpu& c) { k3a_006B80E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B8130 = GAME_MEMBER(LuaMachine_PushNil); extern "C" void k3_006B8130(x32::Cpu& c) { k3a_006B8130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
