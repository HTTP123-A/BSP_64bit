// xscript7504c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript7504c0e_calls.h"

namespace game::xscript7504c0e {
namespace {
// 7504C0
s32 SquadOrdnanceTrigger_Attach(SquadOrdnanceTrigger* self, TickSubnode* tickSubnode) {
    exe::TickSubnode_Reparent(tickSubnode, self);
    const s32 value_28 = tickSubnode->field_28;
    self->field_30 = value_28;
    return value_28;
}

// 750520
SquadOrdnanceTrigger* function_750520(SquadOrdnanceTrigger* self, u32 arg1) {
    self->field_0 = kTable_SquadOrdnanceTrigger;
    exe::LuaTrigger_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::SquadOrdnanceTrigger_Attach), "auto_script", "SquadOrdnanceTrigger_Attach", GAME_MEMBER(SquadOrdnanceTrigger_Attach)},
    {EXE_ROW(fn::script::function_750520), "auto_script", "function_750520", GAME_MEMBER(function_750520)},
};
const bool installed = install(rows);
}  // namespace
}
