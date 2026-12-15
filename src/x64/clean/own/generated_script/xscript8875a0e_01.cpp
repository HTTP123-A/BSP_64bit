// xscript8875a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8875a0e_calls.h"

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
    {0x8875D0, "auto_script", "MissionLuaResultSink_Construct", GAME_MEMBER(MissionLuaResultSink_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
