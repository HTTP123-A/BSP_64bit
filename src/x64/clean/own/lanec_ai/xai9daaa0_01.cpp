// xai9daaa0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9daaa0_calls.h"
#include "own/ai/path_plan.h"

namespace game::xai9daaa0 {
namespace {
// 9DAB20
Vt00D056D0* function_9DAB20(Vt00D056D0* self, u32 arg1) {
    self->field_0 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DABF0
void ShipAi_SetSpeedCommandedFlag_Unused(ShipAi* self) {
    self->field_B38 = 1;
}

// 9DADA0
void function_9DADA0(u32, u32) {

}

// 9DAE20
s32 ShipAi_MoveToPosCommandObject() {
    return s32(game::exe::var::ai::moveOrder);
}

// 9DB550
bool function_9DB550() {
    return true;
}

// 9DB590
void function_9DB590() {

}

// 9DB5E0
Object_3* ShipAi_AttackMoveEngageSubStateEnter(ShipAi* self) {
    Object_3* object = pointer<Object_3>(self->field_4 + 8);
    for (int i = 0; i < 2; ++i) game::ai::planOfTwo(object, i).goalSquare = 1225.0f;
    self->navigation = 0;
    return object;
}

// 9DF160
Vt00D056D0* function_9DF160(Vt00D056D0* self, u32 arg1) {
    self->field_0 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF1A0
ShipAi* function_9DF1A0(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF1C0
ShipAi* Compiler_ShipAiStopStateDeletingDtor(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF6C0
ShipAi* function_9DF6C0(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF6E0
ShipAi* function_9DF6E0(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF700
ShipAi* function_9DF700(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF720
ShipAi* function_9DF720(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9DF740
ShipAi* function_9DF740(ShipAi* self, u32 arg1) {
    self->turnBudget08 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_9DAB20), "lanec_ai", "function_9DAB20", GAME_MEMBER(function_9DAB20)},
    {EXE_ROW(fn::ai::ShipAi_SetSpeedCommandedFlag_Unused), "lanec_ai", "ShipAi_SetSpeedCommandedFlag_Unused", GAME_MEMBER(ShipAi_SetSpeedCommandedFlag_Unused)},
    {EXE_ROW(fn::ai::function_9DADA0), "lanec_ai", "function_9DADA0", GAME_STDCALL(function_9DADA0)},
    {EXE_ROW(fn::ai::ShipAi_MoveToPosCommandObject), "lanec_ai", "ShipAi_MoveToPosCommandObject", GAME_STDCALL(ShipAi_MoveToPosCommandObject)},
    {EXE_ROW(fn::ai::function_9DB550), "lanec_ai", "function_9DB550", GAME_STDCALL(function_9DB550)},
    {EXE_ROW(fn::ai::function_9DB590), "lanec_ai", "function_9DB590", GAME_STDCALL(function_9DB590)},
    {EXE_ROW(fn::ai::ShipAi_AttackMoveEngageSubStateEnter), "lanec_ai", "ShipAi_AttackMoveEngageSubStateEnter", GAME_MEMBER(ShipAi_AttackMoveEngageSubStateEnter)},
    {EXE_ROW(fn::ai::function_9DF160), "lanec_ai", "function_9DF160", GAME_MEMBER(function_9DF160)},
    {EXE_ROW(fn::ai::function_9DF1A0), "lanec_ai", "function_9DF1A0", GAME_MEMBER(function_9DF1A0)},
    {EXE_ROW(fn::ai::Compiler_ShipAiStopStateDeletingDtor), "lanec_ai", "Compiler_ShipAiStopStateDeletingDtor", GAME_MEMBER(Compiler_ShipAiStopStateDeletingDtor)},
    {EXE_ROW(fn::ai::function_9DF6C0), "lanec_ai", "function_9DF6C0", GAME_MEMBER(function_9DF6C0)},
    {EXE_ROW(fn::ai::function_9DF6E0), "lanec_ai", "function_9DF6E0", GAME_MEMBER(function_9DF6E0)},
    {EXE_ROW(fn::ai::function_9DF700), "lanec_ai", "function_9DF700", GAME_MEMBER(function_9DF700)},
    {EXE_ROW(fn::ai::function_9DF720), "lanec_ai", "function_9DF720", GAME_MEMBER(function_9DF720)},
    {EXE_ROW(fn::ai::function_9DF740), "lanec_ai", "function_9DF740", GAME_MEMBER(function_9DF740)},
};
const bool installed = install(rows);
}  // namespace
}
