// xscript885a30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript885a30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript885a30e {
namespace {
// 885A30
void MissionLuaResultSink_AppendAllAsText(MissionLuaResultSink* self, s32 arg1) {
    s32 i = self->variants;
    const s32 value = i + self->field_C * 20;
    for (; i != value; i += 20) exe::variant_append_text(i, arg1, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_MissionLuaResultSink_AppendAllAsText), "auto_script", "MissionLuaResultSink_AppendAllAsText", GAME_MEMBER(MissionLuaResultSink_AppendAllAsText)},
};
extern "C" const x32::Fn k3a_00885A30 = GAME_MEMBER(MissionLuaResultSink_AppendAllAsText); extern "C" void k3_00885A30(x32::Cpu& c) { k3a_00885A30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
