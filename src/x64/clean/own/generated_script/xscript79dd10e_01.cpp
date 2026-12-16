// xscript79dd10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript79dd10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript79dd10e {
namespace {
// 79DD10
s32 function_79DD10(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_EntityObserverRange_UninitFillN(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 24;
}

// 79DF50
void function_79DF50() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 7A0650
GoAroundModifier* GoAroundModifier_Construct(GoAroundModifier* self) {
    self->radiusLinear8 = 0;
    self->owner4 = kTable_GoAroundModifier;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60 = 0;
    self->field_10 = 0.6f;
    self->rhoLinear10 = 0.6f;
    self->thetaLinearC = 0.6f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_79DD10), "auto_script", "function_79DD10", GAME_MEMBER(function_79DD10)},
    {EXE_ROW(fn::script::fn_79DF50), "auto_script", "function_79DF50", GAME_STDCALL(function_79DF50)},
    {EXE_ROW(fn::other::BSP_GoAroundModifier_Construct), "auto_script", "GoAroundModifier_Construct", GAME_MEMBER(GoAroundModifier_Construct)},
};
extern "C" const x32::Fn k3a_0079DD10 = GAME_MEMBER(function_79DD10); extern "C" void k3_0079DD10(x32::Cpu& c) { k3a_0079DD10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079DF50 = GAME_STDCALL(function_79DF50); extern "C" void k3_0079DF50(x32::Cpu& c) { k3a_0079DF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007A0650 = GAME_MEMBER(GoAroundModifier_Construct); extern "C" void k3_007A0650(x32::Cpu& c) { k3a_007A0650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
