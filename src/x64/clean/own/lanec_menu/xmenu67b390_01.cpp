// xmenu67b390_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu67b390_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu67b390 {
namespace {
// 67B390
void function_67B390(FrontEndScreen* self) {
    exe::FrontEndScreen_Register(self);
}

// 67B3F0
void HudCommonOverlayScreen_Register(HudCommonOverlayScreen* self) {
    exe::FrontEndScreen_Register(self);
}

// 67B400
void HudCommonOverlayScreen_Enter() {

}

// 67B410
void HudCommonOverlayScreen_Exit() {

}

// 67B780
void HudCursorScreen_Destruct(HudCursorScreen* self) {
    self->vtable = kTable_HudCursorScreen;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->page);
    exe::FrontEndScreen_Destruct(self);
}

// 67BD70
void HudCursorScreen_Enter(HudCursorScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_Cursor_Icon));
    const s32 childByName = exe::GuiWidget_FindChildByName(self->page, &string, 1);
    auto* characters = string.characters.get();
    self->buffers = childByName;
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
}

// 67BE20
s32 HudCursorScreen_CollectChildren(HudCursorScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->page);
}

// 67BE60
void HudFollowScreen49_CollectChildren(u32) {

}

// 67BEA0
void HudFollowScreen49_BindLayout() {

}

// 67BEB0
void HudFollowScreen49_Enter() {

}

// 67C870
void PressStartScreen_Exit() {

}

// 67D860
s32 PressStartScreen_PublishLayout(PressStartScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->promptElement);
}

// 67D9F0
void UnitLibraryScreen_OnListboxSelectionChangedNoOp(u32, u32) {

}

// 680760
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_680760(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_UnitLibraryScreen_Destruct, game::exe::fn::shared::fn_680760 + 0x8);  // UnitLibraryScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at680778;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_680760 + 0x15);  // _free
at680778:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 680DA0
s32 UnitLibraryScreen_CollectChildren(UnitLibraryScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->page);
}

// 687470
s32 function_687470(Object_8* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 689BD0
void AttractScreen_Virtual04NoOp() {

}

// 68A320
s32 HudScreenSlot24_GetScreenId() {
    return 36;
}

// 68A390
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_68A390(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudScreenSlot24_Destruct, game::exe::fn::shared::fn_68A390 + 0x8);  // HudScreenSlot24_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at68A3A8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_68A390 + 0x15);  // _free
at68A3A8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 68A410
void HudScreenSlot46_CollectChildrenNoOp(u32) {

}

// 68A480
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_68A480(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudScreenSlot46_Destruct, game::exe::fn::shared::fn_68A480 + 0x8);  // HudScreenSlot46_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at68A498;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_68A480 + 0x15);  // _free
at68A498:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 68A550
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_68A550(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudScreenSlot2F_Destruct, game::exe::fn::shared::fn_68A550 + 0x8);  // HudScreenSlot2F_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at68A568;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_68A550 + 0x15);  // _free
at68A568:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 68A5E0
void HudBinocularsOverlayScreen_CollectChildrenNoOp(u32) {

}

// 68A650
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_68A650(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudBinocularsOverlayScreen_Destruct, game::exe::fn::shared::fn_68A650 + 0x8);  // HudBinocularsOverlayScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at68A668;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_68A650 + 0x15);  // _free
at68A668:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 68A8F0
s32 HudCommonOverlayScreen_GetScreenId() {
    return 39;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_67B390), "lanec_menu", "function_67B390", GAME_MEMBER(function_67B390)},
    {EXE_ROW(fn::menu::HudCommonOverlayScreen_Register), "lanec_menu", "HudCommonOverlayScreen_Register", GAME_MEMBER(HudCommonOverlayScreen_Register)},
    {EXE_ROW(fn::menu::HudCommonOverlayScreen_Enter), "lanec_menu", "HudCommonOverlayScreen_Enter", GAME_STDCALL(HudCommonOverlayScreen_Enter)},
    {EXE_ROW(fn::menu::HudCommonOverlayScreen_Exit), "lanec_menu", "HudCommonOverlayScreen_Exit", GAME_STDCALL(HudCommonOverlayScreen_Exit)},
    {EXE_ROW(fn::menu::HudCursorScreen_Destruct), "lanec_menu", "HudCursorScreen_Destruct", GAME_MEMBER(HudCursorScreen_Destruct)},
    {EXE_ROW(fn::menu::HudCursorScreen_Enter), "lanec_menu", "HudCursorScreen_Enter", GAME_MEMBER(HudCursorScreen_Enter)},
    {EXE_ROW(fn::menu::HudCursorScreen_CollectChildren), "lanec_menu", "HudCursorScreen_CollectChildren", GAME_MEMBER(HudCursorScreen_CollectChildren)},
    {EXE_ROW(fn::menu::HudFollowScreen49_CollectChildren), "lanec_menu", "HudFollowScreen49_CollectChildren", GAME_STDCALL(HudFollowScreen49_CollectChildren)},
    {EXE_ROW(fn::menu::HudFollowScreen49_BindLayout), "lanec_menu", "HudFollowScreen49_BindLayout", GAME_STDCALL(HudFollowScreen49_BindLayout)},
    {EXE_ROW(fn::menu::HudFollowScreen49_Enter), "lanec_menu", "HudFollowScreen49_Enter", GAME_STDCALL(HudFollowScreen49_Enter)},
    {EXE_ROW(fn::menu::PressStartScreen_Exit), "lanec_menu", "PressStartScreen_Exit", GAME_STDCALL(PressStartScreen_Exit)},
    {EXE_ROW(fn::menu::PressStartScreen_PublishLayout), "lanec_menu", "PressStartScreen_PublishLayout", GAME_MEMBER(PressStartScreen_PublishLayout)},
    {EXE_ROW(fn::menu::UnitLibraryScreen_OnListboxSelectionChangedNoOp), "lanec_menu", "UnitLibraryScreen_OnListboxSelectionChangedNoOp", GAME_STDCALL(UnitLibraryScreen_OnListboxSelectionChangedNoOp)},
    {s32(game::exe::fn::shared::fn_680760), "lanec_menu", "sub_680760", enter_680760},
    {EXE_ROW(fn::menu::UnitLibraryScreen_CollectChildren), "lanec_menu", "UnitLibraryScreen_CollectChildren", GAME_MEMBER(UnitLibraryScreen_CollectChildren)},
    {EXE_ROW(fn::menu::function_687470), "lanec_menu", "function_687470", GAME_MEMBER(function_687470)},
    {EXE_ROW(fn::menu::AttractScreen_Virtual04NoOp), "lanec_menu", "AttractScreen_Virtual04NoOp", GAME_STDCALL(AttractScreen_Virtual04NoOp)},
    {EXE_ROW(fn::menu::HudScreenSlot24_GetScreenId), "lanec_menu", "HudScreenSlot24_GetScreenId", GAME_STDCALL(HudScreenSlot24_GetScreenId)},
    {s32(game::exe::fn::shared::fn_68A390), "lanec_menu", "sub_68A390", enter_68A390},
    {EXE_ROW(fn::menu::HudScreenSlot46_CollectChildrenNoOp), "lanec_menu", "HudScreenSlot46_CollectChildrenNoOp", GAME_STDCALL(HudScreenSlot46_CollectChildrenNoOp)},
    {s32(game::exe::fn::shared::fn_68A480), "lanec_menu", "sub_68A480", enter_68A480},
    {s32(game::exe::fn::shared::fn_68A550), "lanec_menu", "sub_68A550", enter_68A550},
    {EXE_ROW(fn::menu::HudBinocularsOverlayScreen_CollectChildrenNoOp), "lanec_menu", "HudBinocularsOverlayScreen_CollectChildrenNoOp", GAME_STDCALL(HudBinocularsOverlayScreen_CollectChildrenNoOp)},
    {s32(game::exe::fn::shared::fn_68A650), "lanec_menu", "sub_68A650", enter_68A650},
    {EXE_ROW(fn::menu::HudCommonOverlayScreen_GetScreenId), "lanec_menu", "HudCommonOverlayScreen_GetScreenId", GAME_STDCALL(HudCommonOverlayScreen_GetScreenId)},
};
const bool installed = install(rows);
}  // namespace
}
