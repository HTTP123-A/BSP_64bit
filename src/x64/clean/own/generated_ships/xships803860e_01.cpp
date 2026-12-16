// xships803860e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships803860e_calls.h"

namespace game::xships803860e {
namespace {
// 803860
void ReconTableScope_Destruct(ReconTableScope* self) {
    self->vtable00 = kTable_ReconTableScope;
    auto* child_4 = self->field_4->field_4.get();
    child_4->field_8 -= 16;
}

// 803880
ReconTableScope* function_803880(ReconTableScope* self, u32 arg1) {
    auto* child_4 = self->field_4.get();
    self->vtable00 = kTable_ReconTableScope;
    exe::function_A673E0(child_4->field_4, -2, child_4);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 8039C0
void ReconScanClassIds_ResetSingletonBase(ReconScanClassIds* self) {
    g_F874C8 = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ReconTableScope_Destruct), "auto_ships", "ReconTableScope_Destruct", GAME_MEMBER(ReconTableScope_Destruct)},
    {EXE_ROW(fn::ships::function_803880), "auto_ships", "function_803880", GAME_MEMBER(function_803880)},
    {EXE_ROW(fn::ships::ReconScanClassIds_ResetSingletonBase), "auto_ships", "ReconScanClassIds_ResetSingletonBase", GAME_MEMBER(ReconScanClassIds_ResetSingletonBase)},
};
const bool installed = install(rows);
}  // namespace
}
