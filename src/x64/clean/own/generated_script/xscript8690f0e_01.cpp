// xscript8690f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8690f0e_calls.h"

namespace game::xscript8690f0e {
namespace {
// 8690F0
s32 FadingForceEventDefinition_Create(EffectSlopeRumble* self, s32 arg1) {
    auto* allocate2 = as<FadingForceEvent>(allocate(32u));
    if (!allocate2) return 0;
    return exe::FadingForceEvent_Construct(allocate2, self, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::FadingForceEventDefinition_Create), "auto_script", "FadingForceEventDefinition_Create", GAME_MEMBER(FadingForceEventDefinition_Create)},
};
const bool installed = install(rows);
}  // namespace
}
