// xai9daaa0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9daaa0_calls.h"

namespace game::xai9daaa0 {
namespace {
// 9DAAA0
bool VirtualReturnFalse(u32) {
    return false;
}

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
    return 0xe08f68;
}

// 9DAF50
s32 ShipAiLand_Command() {
    return 0xe08fa0;
}

// 9DB000
void VirtualNoOp() {

}

// 9DB050
s32 ShipAiMoveOnPath_Command() {
    return 0xe08f80;
}

// 9DB310
bool ShipAiKamikazeAttack_WantsPeriscope() {
    return true;
}

// 9DB350
s32 ShipAiKamikazeAttack_Command() {
    return 0xe08f78;
}

// 9DB550
bool function_9DB550() {
    return true;
}

// 9DB590
void function_9DB590() {

}

// 9DB5A0
s32 ShipAiAttackSubState2171C_Command() {
    return 0xe08f78;
}

// 9DB5E0
Object_3* ShipAi_AttackMoveEngageSubStateEnter(ShipAi* self) {
    Object_3* object = pointer<Object_3>(self->field_4 + 8);
    object->field_234 = 1225.0f;
    object->field_29C = 1225.0f;
    self->navigation = 0;
    return object;
}

// 9DB610
s32 ShipAiAttackSubState2174C_Command() {
    return 0xe08f78;
}

// 9DB690
s32 ShipAiAttackSubState2177C_Command() {
    return 0xe08f78;
}

// 9DB7E0
s32 ShipAiAttackSubState217AC_Command() {
    return 0xe08f78;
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
    {0x9DAAA0, "lanec_ai", "VirtualReturnFalse", GAME_STDCALL(VirtualReturnFalse)},
    {0x9DAB20, "lanec_ai", "function_9DAB20", GAME_MEMBER(function_9DAB20)},
    {0x9DABF0, "lanec_ai", "ShipAi_SetSpeedCommandedFlag_Unused", GAME_MEMBER(ShipAi_SetSpeedCommandedFlag_Unused)},
    {0x9DADA0, "lanec_ai", "function_9DADA0", GAME_STDCALL(function_9DADA0)},
    {0x9DAE20, "lanec_ai", "ShipAi_MoveToPosCommandObject", GAME_STDCALL(ShipAi_MoveToPosCommandObject)},
    {0x9DAF50, "lanec_ai", "ShipAiLand_Command", GAME_STDCALL(ShipAiLand_Command)},
    {0x9DB000, "lanec_ai", "VirtualNoOp", GAME_STDCALL(VirtualNoOp)},
    {0x9DB050, "lanec_ai", "ShipAiMoveOnPath_Command", GAME_STDCALL(ShipAiMoveOnPath_Command)},
    {0x9DB310, "lanec_ai", "ShipAiKamikazeAttack_WantsPeriscope", GAME_STDCALL(ShipAiKamikazeAttack_WantsPeriscope)},
    {0x9DB350, "lanec_ai", "ShipAiKamikazeAttack_Command", GAME_STDCALL(ShipAiKamikazeAttack_Command)},
    {0x9DB550, "lanec_ai", "function_9DB550", GAME_STDCALL(function_9DB550)},
    {0x9DB590, "lanec_ai", "function_9DB590", GAME_STDCALL(function_9DB590)},
    {0x9DB5A0, "lanec_ai", "ShipAiAttackSubState2171C_Command", GAME_STDCALL(ShipAiAttackSubState2171C_Command)},
    {0x9DB5E0, "lanec_ai", "ShipAi_AttackMoveEngageSubStateEnter", GAME_MEMBER(ShipAi_AttackMoveEngageSubStateEnter)},
    {0x9DB610, "lanec_ai", "ShipAiAttackSubState2174C_Command", GAME_STDCALL(ShipAiAttackSubState2174C_Command)},
    {0x9DB690, "lanec_ai", "ShipAiAttackSubState2177C_Command", GAME_STDCALL(ShipAiAttackSubState2177C_Command)},
    {0x9DB7E0, "lanec_ai", "ShipAiAttackSubState217AC_Command", GAME_STDCALL(ShipAiAttackSubState217AC_Command)},
    {0x9DF160, "lanec_ai", "function_9DF160", GAME_MEMBER(function_9DF160)},
    {0x9DF1A0, "lanec_ai", "function_9DF1A0", GAME_MEMBER(function_9DF1A0)},
    {0x9DF1C0, "lanec_ai", "Compiler_ShipAiStopStateDeletingDtor", GAME_MEMBER(Compiler_ShipAiStopStateDeletingDtor)},
    {0x9DF6C0, "lanec_ai", "function_9DF6C0", GAME_MEMBER(function_9DF6C0)},
    {0x9DF6E0, "lanec_ai", "function_9DF6E0", GAME_MEMBER(function_9DF6E0)},
    {0x9DF700, "lanec_ai", "function_9DF700", GAME_MEMBER(function_9DF700)},
    {0x9DF720, "lanec_ai", "function_9DF720", GAME_MEMBER(function_9DF720)},
    {0x9DF740, "lanec_ai", "function_9DF740", GAME_MEMBER(function_9DF740)},
};
const bool installed = install(rows);
}  // namespace
}
