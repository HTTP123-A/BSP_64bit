// xscript8875a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8875a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript8875a0e {
namespace {
// 8875D0
MissionLuaResultSink* MissionLuaResultSink_Construct(MissionLuaResultSink* self) {
    self->vtable = kTable_MissionLuaResultSink;
    self->luaMachine = 0;
    self->variants = 0;
    self->field_C = 0;
    self->field_10 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_MissionLuaResultSink_Construct), "auto_script", "MissionLuaResultSink_Construct", GAME_MEMBER(MissionLuaResultSink_Construct)},
};
extern "C" const x32::Fn k3a_008875D0 = GAME_MEMBER(MissionLuaResultSink_Construct); extern "C" void k3_008875D0(x32::Cpu& c) { k3a_008875D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
