// xshared51ed40_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared51ed40_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudBinocularsScreen_Destruct, game::exe::fn::shared::fn_51ED40 + 0x8);  // HudBinocularsScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at51ED58;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_51ED40 + 0x15);  // _free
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
    enter(c, entry - 4, game::exe::fn::hud::BSP_MenuPromptScreen_Destruct_005321f0, game::exe::fn::shared::fn_532A00 + 0x8);  // MenuPromptScreen_Destruct_005321f0
    if ((part<u8>(arg1, 0) & 1) == 0) goto at532A18;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_532A00 + 0x15);  // _free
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
    enter(c, entry - 4, game::exe::fn::ai::BSP_HudFormationScreen_Destruct, game::exe::fn::shared::fn_538F60 + 0x8);  // HudFormationScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at538F78;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_538F60 + 0x15);  // _free
at538F78:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_51ED40), "lanec_shared", "sub_51ED40", enter_51ED40},
    {EXE_ROW(fn::shared::HudBinocularsScreen_CollectChildren), "lanec_shared", "HudBinocularsScreen_CollectChildren", GAME_MEMBER(HudBinocularsScreen_CollectChildren)},
    {EXE_ROW(fn::shared::function_51F370), "lanec_shared", "function_51F370", GAME_STDCALL(function_51F370)},
    {EXE_ROW(fn::shared::callback_noop_51F380), "lanec_shared", "callback_noop_51F380", GAME_STDCALL(callback_noop_51F380)},
    {EXE_ROW(fn::shared::callback_noop_51F390), "lanec_shared", "callback_noop_51F390", GAME_STDCALL(callback_noop_51F390)},
    {EXE_ROW(fn::shared::CheatMenuScreen_IsSelfManaged), "lanec_shared", "CheatMenuScreen_IsSelfManaged", GAME_STDCALL(CheatMenuScreen_IsSelfManaged)},
    {EXE_ROW(fn::shared::callback_collect_member), "lanec_shared", "callback_collect_member", GAME_MEMBER(callback_collect_member)},
    {EXE_ROW(fn::shared::HudScreenSlot2F_Register), "lanec_shared", "HudScreenSlot2F_Register", GAME_MEMBER(HudScreenSlot2F_Register)},
    {EXE_ROW(fn::shared::HudScreenSlot2F_OnObservedDestroyed), "lanec_shared", "HudScreenSlot2F_OnObservedDestroyed", GAME_MEMBER(HudScreenSlot2F_OnObservedDestroyed)},
    {EXE_ROW(fn::shared::function_521690), "lanec_shared", "function_521690", GAME_STDCALL(function_521690)},
    {EXE_ROW(fn::shared::SessionMessage87_Write), "lanec_shared", "SessionMessage87_Write", GAME_MEMBER(SessionMessage87_Write)},
    {EXE_ROW(fn::shared::SessionMessage87_Read), "lanec_shared", "SessionMessage87_Read", GAME_MEMBER(SessionMessage87_Read)},
    {EXE_ROW(fn::shared::ReturnNull), "lanec_shared", "ReturnNull", GAME_STDCALL(ReturnNull)},
    {EXE_ROW(fn::shared::SessionMessage87_ScalarDelete), "lanec_shared", "SessionMessage87_ScalarDelete", GAME_MEMBER(SessionMessage87_ScalarDelete)},
    {EXE_ROW(fn::shared::ControlLayoutScreen_ScreenId), "lanec_shared", "ControlLayoutScreen_ScreenId", GAME_STDCALL(ControlLayoutScreen_ScreenId)},
    {EXE_ROW(fn::shared::HudCountersScreen_BindLayout), "lanec_shared", "HudCountersScreen_BindLayout", GAME_STDCALL(HudCountersScreen_BindLayout)},
    {EXE_ROW(fn::shared::HudCountersScreen_IsSelfManaged), "lanec_shared", "HudCountersScreen_IsSelfManaged", GAME_STDCALL(HudCountersScreen_IsSelfManaged)},
    {EXE_ROW(fn::app::BSP_Application_IgnoreMountFailure), "lanec_shared", "Application_IgnoreMountFailure", GAME_STDCALL(Application_IgnoreMountFailure)},
    {EXE_ROW(fn::shared::MenuPromptScreen_OnListboxSelectionChangedNoOp), "lanec_shared", "MenuPromptScreen_OnListboxSelectionChangedNoOp", GAME_STDCALL(MenuPromptScreen_OnListboxSelectionChangedNoOp)},
    {EXE_ROW(fn::shared::MenuPromptScreen_IsSelfManaged), "lanec_shared", "MenuPromptScreen_IsSelfManaged", GAME_STDCALL(MenuPromptScreen_IsSelfManaged)},
    {s32(game::exe::fn::shared::fn_532A00), "lanec_shared", "sub_532A00", enter_532A00},
    {EXE_ROW(fn::shared::HudFormationScreen_OnListboxActivateNoOp), "lanec_shared", "HudFormationScreen_OnListboxActivateNoOp", GAME_STDCALL(HudFormationScreen_OnListboxActivateNoOp)},
    {EXE_ROW(fn::AI::fn_533B80), "lanec_shared", "function_533B80", GAME_MEMBER(function_533B80)},
    {EXE_ROW(fn::shared::HudFormationScreen_OccludesLowerLevels), "lanec_shared", "HudFormationScreen_OccludesLowerLevels", GAME_STDCALL(HudFormationScreen_OccludesLowerLevels)},
    {s32(game::exe::fn::shared::fn_538F60), "lanec_shared", "sub_538F60", enter_538F60},
};
extern "C" const x32::Fn k3a_00533B80 = GAME_MEMBER(function_533B80); extern "C" void k3_00533B80(x32::Cpu& c) { k3a_00533B80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
