// xscript889920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript889920e_calls.h"

namespace game::xscript889920e {
namespace {
// 889920
ScriptEntity* function_889920(LuaBinding* self, u32 arg1) {
    auto* scriptEntity = as<ScriptEntity>(advance(self, -16));
    exe::ScriptEntity_Destruct(scriptEntity);
    if (arg1 & 1) exe::free(scriptEntity);
    return scriptEntity;
}

// 889930
ScriptEntity* function_889930(LuaBinding* self, u32 arg1) {
    auto* scriptEntity = as<ScriptEntity>(advance(self, -36));
    exe::ScriptEntity_Destruct(scriptEntity);
    if (arg1 & 1) exe::free(scriptEntity);
    return scriptEntity;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::function_889920), "auto_script", "function_889920", GAME_MEMBER(function_889920)},
    {EXE_ROW(fn::script::function_889930), "auto_script", "function_889930", GAME_MEMBER(function_889930)},
};
const bool installed = install(rows);
}  // namespace
}
