// xshared51ed40_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared51ed40_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared51ed40 {
namespace {
// 51ED40
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_51ED40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x51EA20u, 0x51ED48u);  // HudBinocularsScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at51ED58;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x51ED55u);  // _free
at51ED58:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 51F040
s32 HudBinocularsScreen_CollectChildren(HudBinocularsScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_1C);
}

// 51F370
void function_51F370() {

}

// 51F380
void callback_noop_51F380() {

}

// 51F390
void callback_noop_51F390(u32) {

}

// 51F9E0
bool CheatMenuScreen_IsSelfManaged() {
    return true;
}

// 521160
s32 callback_collect_member(CheatMenuScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_1C);
}

// 5211B0
void HudScreenSlot2F_Register(HudScreenSlot2F* self) {
    exe::FrontEndScreen_Register(self);
    self->field_20 = 0;
}

// 521310
s32 HudScreenSlot2F_OnObservedDestroyed(HudScreenSlot2F* self, s32 arg1) {
    if (arg1 == self->field_14) {
        self->field_14 = 0;
        return arg1;
    }
    if (arg1 == self->field_18) self->field_18 = 0;
    return arg1;
}

// 521690
void function_521690() {

}

// 521F80
void SessionMessage87_Write(SessionMessage87* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
}

// 521FA0
void SessionMessage87_Read(SessionMessage87* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    exe::BitCursor_ReadBoolean(arg1 + 4, &self->field_1C);
}

// 522E90
s32 ReturnNull() {
    return 0;
}

// 522EC0
SessionMessage87* SessionMessage87_ScalarDelete(SessionMessage87* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 527D30
s32 ControlLayoutScreen_ScreenId() {
    return 14;
}

// 528C60
void HudCountersScreen_BindLayout() {

}

// 52B070
bool HudCountersScreen_IsSelfManaged() {
    return true;
}

// 530620
void Application_IgnoreMountFailure() {

}

// 530640
void MenuPromptScreen_OnListboxSelectionChangedNoOp(u32, u32) {

}

// 532320
bool MenuPromptScreen_IsSelfManaged() {
    return true;
}

// 532A00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_532A00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x5321F0u, 0x532A08u);  // MenuPromptScreen_Destruct_005321f0
    if ((part<u8>(arg1, 0) & 1) == 0) goto at532A18;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x532A15u);  // _free
at532A18:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 533B30
void HudFormationScreen_OnListboxActivateNoOp(u32, u32) {

}

// 533B80
s32 function_533B80(Object_6* self, s32 arg1) {
    return self->field_4 + arg1 * 4;
}

// 538CE0
bool HudFormationScreen_OccludesLowerLevels() {
    return true;
}

// 538F60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_538F60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x538A80u, 0x538F68u);  // HudFormationScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at538F78;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x538F75u);  // _free
at538F78:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x51ED40, "lanec_shared", "sub_51ED40", enter_51ED40},
    {0x51F040, "lanec_shared", "HudBinocularsScreen_CollectChildren", GAME_MEMBER(HudBinocularsScreen_CollectChildren)},
    {0x51F370, "lanec_shared", "function_51F370", GAME_STDCALL(function_51F370)},
    {0x51F380, "lanec_shared", "callback_noop_51F380", GAME_STDCALL(callback_noop_51F380)},
    {0x51F390, "lanec_shared", "callback_noop_51F390", GAME_STDCALL(callback_noop_51F390)},
    {0x51F9E0, "lanec_shared", "CheatMenuScreen_IsSelfManaged", GAME_STDCALL(CheatMenuScreen_IsSelfManaged)},
    {0x521160, "lanec_shared", "callback_collect_member", GAME_MEMBER(callback_collect_member)},
    {0x5211B0, "lanec_shared", "HudScreenSlot2F_Register", GAME_MEMBER(HudScreenSlot2F_Register)},
    {0x521310, "lanec_shared", "HudScreenSlot2F_OnObservedDestroyed", GAME_MEMBER(HudScreenSlot2F_OnObservedDestroyed)},
    {0x521690, "lanec_shared", "function_521690", GAME_STDCALL(function_521690)},
    {0x521F80, "lanec_shared", "SessionMessage87_Write", GAME_MEMBER(SessionMessage87_Write)},
    {0x521FA0, "lanec_shared", "SessionMessage87_Read", GAME_MEMBER(SessionMessage87_Read)},
    {0x522E90, "lanec_shared", "ReturnNull", GAME_STDCALL(ReturnNull)},
    {0x522EC0, "lanec_shared", "SessionMessage87_ScalarDelete", GAME_MEMBER(SessionMessage87_ScalarDelete)},
    {0x527D30, "lanec_shared", "ControlLayoutScreen_ScreenId", GAME_STDCALL(ControlLayoutScreen_ScreenId)},
    {0x528C60, "lanec_shared", "HudCountersScreen_BindLayout", GAME_STDCALL(HudCountersScreen_BindLayout)},
    {0x52B070, "lanec_shared", "HudCountersScreen_IsSelfManaged", GAME_STDCALL(HudCountersScreen_IsSelfManaged)},
    {0x530620, "lanec_shared", "Application_IgnoreMountFailure", GAME_STDCALL(Application_IgnoreMountFailure)},
    {0x530640, "lanec_shared", "MenuPromptScreen_OnListboxSelectionChangedNoOp", GAME_STDCALL(MenuPromptScreen_OnListboxSelectionChangedNoOp)},
    {0x532320, "lanec_shared", "MenuPromptScreen_IsSelfManaged", GAME_STDCALL(MenuPromptScreen_IsSelfManaged)},
    {0x532A00, "lanec_shared", "sub_532A00", enter_532A00},
    {0x533B30, "lanec_shared", "HudFormationScreen_OnListboxActivateNoOp", GAME_STDCALL(HudFormationScreen_OnListboxActivateNoOp)},
    {0x533B80, "lanec_shared", "function_533B80", GAME_MEMBER(function_533B80)},
    {0x538CE0, "lanec_shared", "HudFormationScreen_OccludesLowerLevels", GAME_STDCALL(HudFormationScreen_OccludesLowerLevels)},
    {0x538F60, "lanec_shared", "sub_538F60", enter_538F60},
};
const bool installed = install(rows);
}  // namespace
}
