// xmenu5ef4f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5ef4f0_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5ef4f0 {
namespace {
// 5EF4F0
void function_5EF4F0() {

}

// 5EF5F0
void function_5EF5F0() {

}

// 5EF810
s32 function_5EF810(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 5EFCD0
void PromptResult_OptionsDefaults(PromptResult* self) {
    auto* object_4 = g_E198B8.get();
    if (object_4 && self == pointer<PromptResult>(0x2)) exe::OptionsScreen_ResetToDefaults(object_4->optionsScreen_40);
}

// 5F9640
void function_5F9640() {

}

// 5F96B0
void SessionMessage81_Write(SessionMessage81* self, BitCursor* c) {
    exe::SessionMessage_WriteExtendedHeader(self, c);
    exe::BitCursor_WriteBoolean(c, self->field_1C);
}

// 5F96D0
void SessionMessage81_Read(SessionMessage81* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    exe::BitCursor_ReadBoolean(arg1 + 4, &self->field_1C);
}

// 5F97D0
HudOrder* SessionMessage188_ScalarDelete(HudOrder* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 5F9A00
SessionMessage81* SessionMessage81_ScalarDelete(SessionMessage81* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 5FAD60
s32 HudOrderScreen_CollectChildren(HudOrderScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->page);
}

// 5FC640
void PromptResult_SetQuitFlag(PromptResult* self) {
    if (self == pointer<PromptResult>(0x1)) g_E1AE75 = addressOf(self);
}

// 5FFA90
bool HudPauseScreen_IsSelfManaged() {
    return true;
}

// 5FFD80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5FFD80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudPauseScreen_Destruct, game::exe::fn::shared::fn_5FFD80 + 0x8);  // HudPauseScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5FFD98;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_5FFD80 + 0x15);  // _free
at5FFD98:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 6047B0
bool HudPauseCheatScreen_IsSelfManaged() {
    return true;
}

// 6047C0
void HudPauseCheatScreen_Enter() {

}

// 6047D0
void HudPauseCheatScreen_Exit() {

}

// 604800
void HudPauseCheatScreen_Update(u32) {

}

// 604950
s32 HudPauseCheatScreen_CollectChildren(HudPauseCheatScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_8);
}

// 604EC0
s32 HudPlaneEffectsScreen_OnObjectReleased(HudPlaneEffectsScreen* self, s32 arg1) {
    if (arg1 == self->field_B0) {
        self->field_B0 = 0;
        return arg1;
    }
    if (arg1 == self->field_8C) {
        self->field_8C = 0;
        return arg1;
    }
    if (arg1 == self->field_90) self->field_90 = 0;
    return arg1;
}

// 605190
s32 PlaneChaseCamera_GetViewKind() {
    return 1;
}

// 6051B0
s32 CG_scalar_deleting_dtor_00605250_Adjustor10(PlaneChaseCamera* self, s32 arg1) {
    return exe::PlaneChaseCamera_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 6051C0
s32 CG_scalar_deleting_dtor_00605250_Adjustor170(PlaneChaseCamera* self, s32 arg1) {
    return exe::PlaneChaseCamera_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 6051D0
s32 CG_scalar_deleting_dtor_00605250_Adjustor24(PlaneChaseCamera* self, s32 arg1) {
    return exe::PlaneChaseCamera_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 6052E0
void SessionMessage196_Write(SessionMessage196* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
}

// 605300
void SessionMessage196_Read(SessionMessage196* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    exe::BitCursor_ReadBoolean(arg1 + 4, &self->field_1C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_5EF4F0), "lanec_menu", "function_5EF4F0", GAME_STDCALL(function_5EF4F0)},
    {EXE_ROW(fn::menu::function_5EF5F0), "lanec_menu", "function_5EF5F0", GAME_STDCALL(function_5EF5F0)},
    {EXE_ROW(fn::menu::function_5EF810), "lanec_menu", "function_5EF810", GAME_MEMBER(function_5EF810)},
    {EXE_ROW(fn::other::BSP_PromptResult_OptionsDefaults_005efcd0), "lanec_menu", "PromptResult_OptionsDefaults", GAME_MEMBER(PromptResult_OptionsDefaults)},
    {EXE_ROW(fn::shared::fn_5F9640), "lanec_menu", "function_5F9640", GAME_STDCALL(function_5F9640)},
    {EXE_ROW(fn::menu::SessionMessage81_Write), "lanec_menu", "SessionMessage81_Write", GAME_MEMBER(SessionMessage81_Write)},
    {EXE_ROW(fn::menu::SessionMessage81_Read), "lanec_menu", "SessionMessage81_Read", GAME_MEMBER(SessionMessage81_Read)},
    {EXE_ROW(fn::menu::SessionMessage188_ScalarDelete), "lanec_menu", "SessionMessage188_ScalarDelete", GAME_MEMBER(SessionMessage188_ScalarDelete)},
    {EXE_ROW(fn::menu::SessionMessage81_ScalarDelete), "lanec_menu", "SessionMessage81_ScalarDelete", GAME_MEMBER(SessionMessage81_ScalarDelete)},
    {EXE_ROW(fn::menu::HudOrderScreen_CollectChildren), "lanec_menu", "HudOrderScreen_CollectChildren", GAME_MEMBER(HudOrderScreen_CollectChildren)},
    {EXE_ROW(fn::other::BSP_PromptResult_SetQuitFlag_005fc640), "lanec_menu", "PromptResult_SetQuitFlag", GAME_MEMBER(PromptResult_SetQuitFlag)},
    {EXE_ROW(fn::menu::HudPauseScreen_IsSelfManaged), "lanec_menu", "HudPauseScreen_IsSelfManaged", GAME_STDCALL(HudPauseScreen_IsSelfManaged)},
    {s32(game::exe::fn::shared::fn_5FFD80), "lanec_menu", "sub_5FFD80", enter_5FFD80},
    {EXE_ROW(fn::menu::HudPauseCheatScreen_IsSelfManaged), "lanec_menu", "HudPauseCheatScreen_IsSelfManaged", GAME_STDCALL(HudPauseCheatScreen_IsSelfManaged)},
    {EXE_ROW(fn::menu::HudPauseCheatScreen_Enter), "lanec_menu", "HudPauseCheatScreen_Enter", GAME_STDCALL(HudPauseCheatScreen_Enter)},
    {EXE_ROW(fn::menu::HudPauseCheatScreen_Exit), "lanec_menu", "HudPauseCheatScreen_Exit", GAME_STDCALL(HudPauseCheatScreen_Exit)},
    {EXE_ROW(fn::menu::HudPauseCheatScreen_Update), "lanec_menu", "HudPauseCheatScreen_Update", GAME_STDCALL(HudPauseCheatScreen_Update)},
    {EXE_ROW(fn::menu::HudPauseCheatScreen_CollectChildren), "lanec_menu", "HudPauseCheatScreen_CollectChildren", GAME_MEMBER(HudPauseCheatScreen_CollectChildren)},
    {EXE_ROW(fn::menu::HudPlaneEffectsScreen_OnObjectReleased), "lanec_menu", "HudPlaneEffectsScreen_OnObjectReleased", GAME_MEMBER(HudPlaneEffectsScreen_OnObjectReleased)},
    {EXE_ROW(fn::menu::PlaneChaseCamera_GetViewKind), "lanec_menu", "PlaneChaseCamera_GetViewKind", GAME_STDCALL(PlaneChaseCamera_GetViewKind)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_00605250_Adjustor10), "lanec_menu", "CG_scalar_deleting_dtor_00605250_Adjustor10", GAME_MEMBER(CG_scalar_deleting_dtor_00605250_Adjustor10)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_00605250_Adjustor170), "lanec_menu", "CG_scalar_deleting_dtor_00605250_Adjustor170", GAME_MEMBER(CG_scalar_deleting_dtor_00605250_Adjustor170)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_00605250_Adjustor24), "lanec_menu", "CG_scalar_deleting_dtor_00605250_Adjustor24", GAME_MEMBER(CG_scalar_deleting_dtor_00605250_Adjustor24)},
    {EXE_ROW(fn::menu::SessionMessage196_Write), "lanec_menu", "SessionMessage196_Write", GAME_MEMBER(SessionMessage196_Write)},
    {EXE_ROW(fn::menu::SessionMessage196_Read), "lanec_menu", "SessionMessage196_Read", GAME_MEMBER(SessionMessage196_Read)},
};
const bool installed = install(rows);
}  // namespace
}
