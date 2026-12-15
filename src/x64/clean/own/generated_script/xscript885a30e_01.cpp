// xscript885a30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript885a30e_calls.h"

namespace game::xscript885a30e {
namespace {
// 885A30
void MissionLuaResultSink_AppendAllAsText(MissionLuaResultSink* self, s32 arg1) {
    s32 i = self->variants;
    const s32 value = i + self->field_C * 20;
    for (; i != value; i += 20) exe::variant_append_text(i, arg1, arg1);
}

x32::Rep rows[] = {
    {0x885A30, "auto_script", "MissionLuaResultSink_AppendAllAsText", GAME_MEMBER(MissionLuaResultSink_AppendAllAsText)},
};
const bool installed = install(rows);
}  // namespace
}
