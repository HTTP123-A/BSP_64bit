// xscript8882d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8882d0e_calls.h"

namespace game::xscript8882d0e {
namespace {
// 8882D0
MissionLuaHost* MissionLuaHost_Construct(MissionLuaHost* self) {
    auto* object = &self->deferredCalls;
    self->vptr = kTable_MissionLuaHost;
    object->field_4 = exe::STL_GameList_AllocateHead();
    object->field_8 = 0;
    self->luaMachine = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::MissionLuaHost_Construct), "auto_script", "MissionLuaHost_Construct", GAME_MEMBER(MissionLuaHost_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
