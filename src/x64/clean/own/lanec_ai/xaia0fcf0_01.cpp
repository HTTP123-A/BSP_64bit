// xaia0fcf0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia0fcf0_calls.h"

namespace game::xaia0fcf0 {
namespace {
// A0FCF0
bool AiCommand_NonControl_IsType(s32 arg1) {
    return arg1 == 0;
}

// A0FD30
s32 AiCommand_Selling_GetType() {
    return 14;
}

// A0FD80
s32 AiCommand_Idle_GetType() {
    return 1;
}

// A0FD90
bool AiCommand_Idle_IsType(s32 arg1) {
    return arg1 == 1;
}

// A0FE50
bool AiCommand_Defend_IsType(s32 arg1) {
    return arg1 == 10;
}

// A0FE90
s32 AiCommand_DefendPosition_GetType() {
    return 11;
}

// A0FEF0
s32 AiCommand_Retreat_GetType() {
    return 13;
}

// A0FFB0
void function_A0FFB0() {

}

// A0FFF0
void function_A0FFF0() {

}

// A10030
void function_A10030() {

}

// A10180
AiCommand* function_A10180(AiCommand* self, u32 arg1) {
    self->type = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A101A0
AiGroup* function_A101A0(AiGroup* self, u32 arg1) {
    self->vtable = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A101C0
AiCommand* function_A101C0(AiCommand* self, u32 arg1) {
    self->type = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A10220
AiGroup* function_A10220(AiGroup* self, u32 arg1) {
    self->vtable = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A10240
AiCommand* AiCommand_MoveTo_Construct(AiCommand* self, s32 arg1, Vec3* to) {
    self->ownerGroup = arg1;
    const float x = to->x;
    self->type = kTable_AiCommand_;
    self->field_8 = x;
    self->targetPosition = to->y;
    self->field_10 = to->z;
    return self;
}

// A10270
s32 AiCommand_MoveTo_GetType() {
    return 3;
}

// A10280
s32 AiCommand_MoveTo_IsType(s32 arg1) {
    if (arg1 != 3 && arg1 != 2) return 0;
    return 1;
}

// A102B0
AiCommand* function_A102B0(AiCommand* self, u32 arg1) {
    self->type = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A10310
s32 AiCommand_CautiousMove_GetType() {
    return 4;
}

// A10350
AiCommand* function_A10350(AiCommand* self, u32 arg1) {
    self->type = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A103A0
s32 AiCommand_RegroupingMove_GetType() {
    return 5;
}

// A103E0
AiCommand* function_A103E0(AiCommand* self, u32 arg1) {
    self->type = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A10400
AiCommand* function_A10400(AiCommand* self, u32 arg1) {
    self->type = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A10420
AiCommand* function_A10420(AiCommand* self, u32 arg1) {
    self->type = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A10470
s32 AiCommand_PatrolTo_GetType() {
    return 12;
}

x32::Rep rows[] = {
    {0xA0FCF0, "lanec_ai", "AiCommand_NonControl_IsType", GAME_STDCALL(AiCommand_NonControl_IsType)},
    {0xA0FD30, "lanec_ai", "AiCommand_Selling_GetType", GAME_STDCALL(AiCommand_Selling_GetType)},
    {0xA0FD80, "lanec_ai", "AiCommand_Idle_GetType", GAME_STDCALL(AiCommand_Idle_GetType)},
    {0xA0FD90, "lanec_ai", "AiCommand_Idle_IsType", GAME_STDCALL(AiCommand_Idle_IsType)},
    {0xA0FE50, "lanec_ai", "AiCommand_Defend_IsType", GAME_STDCALL(AiCommand_Defend_IsType)},
    {0xA0FE90, "lanec_ai", "AiCommand_DefendPosition_GetType", GAME_STDCALL(AiCommand_DefendPosition_GetType)},
    {0xA0FEF0, "lanec_ai", "AiCommand_Retreat_GetType", GAME_STDCALL(AiCommand_Retreat_GetType)},
    {0xA0FFB0, "lanec_ai", "function_A0FFB0", GAME_STDCALL(function_A0FFB0)},
    {0xA0FFF0, "lanec_ai", "function_A0FFF0", GAME_STDCALL(function_A0FFF0)},
    {0xA10030, "lanec_ai", "function_A10030", GAME_STDCALL(function_A10030)},
    {0xA10180, "lanec_ai", "function_A10180", GAME_MEMBER(function_A10180)},
    {0xA101A0, "lanec_ai", "function_A101A0", GAME_MEMBER(function_A101A0)},
    {0xA101C0, "lanec_ai", "function_A101C0", GAME_MEMBER(function_A101C0)},
    {0xA10220, "lanec_ai", "function_A10220", GAME_MEMBER(function_A10220)},
    {0xA10240, "lanec_ai", "AiCommand_MoveTo_Construct", GAME_MEMBER(AiCommand_MoveTo_Construct)},
    {0xA10270, "lanec_ai", "AiCommand_MoveTo_GetType", GAME_STDCALL(AiCommand_MoveTo_GetType)},
    {0xA10280, "lanec_ai", "AiCommand_MoveTo_IsType", GAME_STDCALL(AiCommand_MoveTo_IsType)},
    {0xA102B0, "lanec_ai", "function_A102B0", GAME_MEMBER(function_A102B0)},
    {0xA10310, "lanec_ai", "AiCommand_CautiousMove_GetType", GAME_STDCALL(AiCommand_CautiousMove_GetType)},
    {0xA10350, "lanec_ai", "function_A10350", GAME_MEMBER(function_A10350)},
    {0xA103A0, "lanec_ai", "AiCommand_RegroupingMove_GetType", GAME_STDCALL(AiCommand_RegroupingMove_GetType)},
    {0xA103E0, "lanec_ai", "function_A103E0", GAME_MEMBER(function_A103E0)},
    {0xA10400, "lanec_ai", "function_A10400", GAME_MEMBER(function_A10400)},
    {0xA10420, "lanec_ai", "function_A10420", GAME_MEMBER(function_A10420)},
    {0xA10470, "lanec_ai", "AiCommand_PatrolTo_GetType", GAME_STDCALL(AiCommand_PatrolTo_GetType)},
};
const bool installed = install(rows);
}  // namespace
}
