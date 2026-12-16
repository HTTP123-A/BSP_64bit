// xmenu4fa150_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu4fa150_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu4fa150 {
namespace {
// 4FA150
void GuiWidgetListener_Empty14(u32) {

}

// 4FA160
void GuiWidgetListener_Empty18(u32, u32) {

}

// 4FA170
void GuiWidgetListener_Empty1C() {

}

// 4FA230
Vector3f* Vector3f_AssignCross(Vector3f* self, s32 extra, s32 arg1) {
    Vector3f vector3f{};
    auto* cross2 = exe::Vector3f_Cross(&vector3f, extra, arg1);
    self->field_0 = cross2->x;
    self->field_4 = cross2->y;
    self->field_8 = cross2->z;
    return self;
}

// 4FA380
Session* SessionMessage221_ScalarDelete(Session* self, u32 arg1) {
    self->mode = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4FA3D0
s32 function_4FA3D0(Object_3* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 50D8E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_50D8E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_TacticalLibraryScreen_Destruct_0050af20, game::exe::fn::shared::fn_50D8E0 + 0x8);  // TacticalLibraryScreen_Destruct_0050af20
    if ((part<u8>(arg1, 0) & 1) == 0) goto at50D8F8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_50D8E0 + 0x15);  // _free
at50D8F8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 517680
s32 InGameScreen23_GetScreenId() {
    return 35;
}

// 517690
void InGameScreen23_CollectChildren(u32) {

}

// 517790
s32 CG_scalar_deleting_dtor_00517880_Adjustor10(AirfieldCamera* self, s32 arg1) {
    return exe::AirfieldCamera_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 5177A0
s32 CG_scalar_deleting_dtor_00517880_Adjustor170(AirfieldCamera* self, s32 arg1) {
    return exe::AirfieldCamera_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 5177B0
s32 CG_scalar_deleting_dtor_00517880_Adjustor24(AirfieldCamera* self, s32 arg1) {
    return exe::AirfieldCamera_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 517800
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_517800(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_InGameScreen23_Destruct, game::exe::fn::shared::fn_517800 + 0x8);  // InGameScreen23_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at517818;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_517800 + 0x15);  // _free
at517818:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5178A0
void InGameScreen23_Update(u32) {

}

// 517D40
bool FrontEndFrame_IsSelfManaged() {
    return true;
}

// 517EB0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_517EB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::app::BSP_FrontEndFrame_Destruct, game::exe::fn::shared::fn_517EB0 + 0x8);  // FrontEndFrame_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at517EC8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_517EB0 + 0x15);  // _free
at517EC8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5190A0
s32 HudBomberScreenObserver_OnReleased(HudBomberScreen* self, s32 arg1) {
    if (arg1 == self->field_14) {
        self->field_14 = 0;
        return arg1;
    }
    if (arg1 == self->field_20) self->field_20 = 0;
    return arg1;
}

// 519450
s32 HudBomberScreen_GetScreenId() {
    return 37;
}

// 519470
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_519470(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::weapons::BSP_HudBomberScreen_Destruct, game::exe::fn::shared::fn_519470 + 0x8);  // HudBomberScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at519488;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_519470 + 0x15);  // _free
at519488:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 5194C0
s32 CG_scalar_deleting_dtor_00519500_Adjustor170(BomberViewCamera* self, s32 arg1) {
    return exe::BomberViewCamera_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 5194D0
s32 CG_scalar_deleting_dtor_00519500_Adjustor24(BomberViewCamera* self, s32 arg1) {
    return exe::BomberViewCamera_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 5194E0
s32 CG_scalar_deleting_dtor_00519500_Adjustor10(BomberViewCamera* self, s32 arg1) {
    return exe::BomberViewCamera_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 519D50
s32 function_519D50(Object_7* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 51E250
s32 BriefingScreen_GetScreenId() {
    return 3;
}

// 51E990
s32 function_51E990() {
    return 38;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiWidgetListener_Empty14), "lanec_menu", "GuiWidgetListener_Empty14", GAME_STDCALL(GuiWidgetListener_Empty14)},
    {EXE_ROW(fn::menu::GuiWidgetListener_Empty18), "lanec_menu", "GuiWidgetListener_Empty18", GAME_STDCALL(GuiWidgetListener_Empty18)},
    {EXE_ROW(fn::menu::GuiWidgetListener_Empty1C), "lanec_menu", "GuiWidgetListener_Empty1C", GAME_STDCALL(GuiWidgetListener_Empty1C)},
    {EXE_ROW(fn::other::BSP_Vector3f_AssignCross), "lanec_menu", "Vector3f_AssignCross", GAME_REGISTERS(Vector3f_AssignCross)},
    {EXE_ROW(fn::menu::SessionMessage221_ScalarDelete), "lanec_menu", "SessionMessage221_ScalarDelete", GAME_MEMBER(SessionMessage221_ScalarDelete)},
    {EXE_ROW(fn::menu::fn_4FA3D0), "lanec_menu", "function_4FA3D0", GAME_MEMBER(function_4FA3D0)},
    {s32(game::exe::fn::shared::fn_50D8E0), "lanec_menu", "sub_50D8E0", enter_50D8E0},
    {EXE_ROW(fn::menu::InGameScreen23_GetScreenId), "lanec_menu", "InGameScreen23_GetScreenId", GAME_STDCALL(InGameScreen23_GetScreenId)},
    {EXE_ROW(fn::menu::InGameScreen23_CollectChildren), "lanec_menu", "InGameScreen23_CollectChildren", GAME_STDCALL(InGameScreen23_CollectChildren)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_00517880_Adjustor10), "lanec_menu", "CG_scalar_deleting_dtor_00517880_Adjustor10", GAME_MEMBER(CG_scalar_deleting_dtor_00517880_Adjustor10)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_00517880_Adjustor170), "lanec_menu", "CG_scalar_deleting_dtor_00517880_Adjustor170", GAME_MEMBER(CG_scalar_deleting_dtor_00517880_Adjustor170)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_00517880_Adjustor24), "lanec_menu", "CG_scalar_deleting_dtor_00517880_Adjustor24", GAME_MEMBER(CG_scalar_deleting_dtor_00517880_Adjustor24)},
    {s32(game::exe::fn::shared::fn_517800), "lanec_menu", "sub_517800", enter_517800},
    {EXE_ROW(fn::menu::InGameScreen23_Update), "lanec_menu", "InGameScreen23_Update", GAME_STDCALL(InGameScreen23_Update)},
    {EXE_ROW(fn::menu::FrontEndFrame_IsSelfManaged), "lanec_menu", "FrontEndFrame_IsSelfManaged", GAME_STDCALL(FrontEndFrame_IsSelfManaged)},
    {s32(game::exe::fn::shared::fn_517EB0), "lanec_menu", "sub_517EB0", enter_517EB0},
    {EXE_ROW(fn::menu::HudBomberScreenObserver_OnReleased), "lanec_menu", "HudBomberScreenObserver_OnReleased", GAME_MEMBER(HudBomberScreenObserver_OnReleased)},
    {EXE_ROW(fn::menu::HudBomberScreen_GetScreenId), "lanec_menu", "HudBomberScreen_GetScreenId", GAME_STDCALL(HudBomberScreen_GetScreenId)},
    {s32(game::exe::fn::shared::fn_519470), "lanec_menu", "sub_519470", enter_519470},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_00519500_Adjustor170), "lanec_menu", "CG_scalar_deleting_dtor_00519500_Adjustor170", GAME_MEMBER(CG_scalar_deleting_dtor_00519500_Adjustor170)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_00519500_Adjustor24), "lanec_menu", "CG_scalar_deleting_dtor_00519500_Adjustor24", GAME_MEMBER(CG_scalar_deleting_dtor_00519500_Adjustor24)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_00519500_Adjustor10), "lanec_menu", "CG_scalar_deleting_dtor_00519500_Adjustor10", GAME_MEMBER(CG_scalar_deleting_dtor_00519500_Adjustor10)},
    {EXE_ROW(fn::menu::fn_519D50), "lanec_menu", "function_519D50", GAME_MEMBER(function_519D50)},
    {EXE_ROW(fn::menu::BriefingScreen_GetScreenId), "lanec_menu", "BriefingScreen_GetScreenId", GAME_STDCALL(BriefingScreen_GetScreenId)},
    {EXE_ROW(fn::menu::function_51E990), "lanec_menu", "function_51E990", GAME_STDCALL(function_51E990)},
};
extern "C" const x32::Fn k3a_00519D50 = GAME_MEMBER(function_519D50); extern "C" void k3_00519D50(x32::Cpu& c) { k3a_00519D50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
