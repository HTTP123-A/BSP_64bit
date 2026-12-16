// xscene4f17e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4f17e0_calls.h"

namespace game::xscene4f17e0 {
namespace {
// 4F17E0
void function_4F17E0(u32) {

}

// 4F17F0
void Stub_Ret8(u32, u32) {

}

// 4F24F0
s32 function_4F24F0() {
    return 1;
}

// 4F2510
void function_4F2510(u32) {

}

// 4F2520
void function_4F2520(u32) {

}

// 4F25B0
bool Unit_IsLocalPlayerObjective_Dup(Unit* self) {
    auto* object_2 = g_E188A8.get();
    return exe::SzurkeNyil_ContainsUnit(object_2->szurkeNyil_21A4[object_2->field_18EC], self);
}

// 4F3090
float Rect2f_SeparationDistance(Rect2f* self, Object_4* object) {
    const float minX = self->minX;
    const float x_8 = object->field_8;
    const bool yes = x_8 >= minX && self->maxX >= object->field_0;
    const float minY = self->minY;
    const float x_C = object->field_C;
    const bool yes2 = x_C >= minY && self->maxY >= object->field_4;
    float x{};
    float x2{};
    if (!yes) {
        x2 = object->field_0 - self->maxX;
        const float x3 = minX - x_8;
        if (x3 > x2) x2 = x3;
        if (yes2) {
            x = 0.0f;
            return std::sqrt(x * x + x2 * x2);
        }
    }
    else {
        if (yes2) return 0.0f;
        x2 = 0.0f;
    }
    x = object->field_4 - self->maxY;
    const float x4 = minY - x_C;
    if (x4 > x) x = x4;
    return std::sqrt(x * x + x2 * x2);
}

// 4F7570
bool FrontEndScreen_IsSelfManaged() {
    return false;
}

// 4F7580
bool function_4F7580() {
    return false;
}

// 4F7590
void function_4F7590() {

}

// 4F75A0
void FrontEndScreen_BaseEnter() {

}

// 4F75B0
void FrontEndScreen_BaseExit() {

}

// 4F75C0
void FrontEndScreen_BaseUpdate(u32) {

}

// 4F75D0
void FrontEndScreen_BaseCollectChildren(u32) {

}

// 4F8940
void MoviePlayer_Virtual18_NoOp() {

}

// 4F8950
void function_4F8950() {

}

// 4F8B40
bool function_4F8B40() {
    return true;
}

// 4F8F20
void MainMenu_ListboxListenerNoOp0C(u32, u32, u32) {

}

// 4F8F30
void GuiListboxListener_Empty10(u32, u32) {

}

// 4F9190
void function_4F9190(u32) {

}

// 4FA100
void GuiWidgetListener_Empty00(u32) {

}

// 4FA110
void GuiWidgetListener_Empty04(u32) {

}

// 4FA120
void GuiWidgetListener_Empty08(u32) {

}

// 4FA130
void GuiWidgetListener_Empty0C(u32) {

}

// 4FA140
void GuiWidgetListener_Empty10(u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_4F17E0), "lanec_scene", "function_4F17E0", GAME_STDCALL(function_4F17E0)},
    {EXE_ROW(fn::scene::Stub_Ret8), "lanec_scene", "Stub_Ret8", GAME_STDCALL(Stub_Ret8)},
    {EXE_ROW(fn::scene::function_4F24F0), "lanec_scene", "function_4F24F0", GAME_STDCALL(function_4F24F0)},
    {EXE_ROW(fn::scene::function_4F2510), "lanec_scene", "function_4F2510", GAME_STDCALL(function_4F2510)},
    {EXE_ROW(fn::scene::function_4F2520), "lanec_scene", "function_4F2520", GAME_STDCALL(function_4F2520)},
    {EXE_ROW(fn::scene::Unit_IsLocalPlayerObjective_Dup), "lanec_scene", "Unit_IsLocalPlayerObjective_Dup", GAME_MEMBER(Unit_IsLocalPlayerObjective_Dup)},
    {EXE_ROW(fn::scene::Rect2f_SeparationDistance), "lanec_scene", "Rect2f_SeparationDistance", GAME_MEMBER(Rect2f_SeparationDistance)},
    {EXE_ROW(fn::scene::FrontEndScreen_IsSelfManaged), "lanec_scene", "FrontEndScreen_IsSelfManaged", GAME_STDCALL(FrontEndScreen_IsSelfManaged)},
    {EXE_ROW(fn::scene::function_4F7580), "lanec_scene", "function_4F7580", GAME_STDCALL(function_4F7580)},
    {EXE_ROW(fn::scene::function_4F7590), "lanec_scene", "function_4F7590", GAME_STDCALL(function_4F7590)},
    {EXE_ROW(fn::scene::FrontEndScreen_BaseEnter), "lanec_scene", "FrontEndScreen_BaseEnter", GAME_STDCALL(FrontEndScreen_BaseEnter)},
    {EXE_ROW(fn::scene::FrontEndScreen_BaseExit), "lanec_scene", "FrontEndScreen_BaseExit", GAME_STDCALL(FrontEndScreen_BaseExit)},
    {EXE_ROW(fn::scene::FrontEndScreen_BaseUpdate), "lanec_scene", "FrontEndScreen_BaseUpdate", GAME_STDCALL(FrontEndScreen_BaseUpdate)},
    {EXE_ROW(fn::scene::FrontEndScreen_BaseCollectChildren), "lanec_scene", "FrontEndScreen_BaseCollectChildren", GAME_STDCALL(FrontEndScreen_BaseCollectChildren)},
    {EXE_ROW(fn::scene::MoviePlayer_Virtual18_NoOp), "lanec_scene", "MoviePlayer_Virtual18_NoOp", GAME_STDCALL(MoviePlayer_Virtual18_NoOp)},
    {EXE_ROW(fn::scene::function_4F8950), "lanec_scene", "function_4F8950", GAME_STDCALL(function_4F8950)},
    {EXE_ROW(fn::scene::function_4F8B40), "lanec_scene", "function_4F8B40", GAME_STDCALL(function_4F8B40)},
    {EXE_ROW(fn::scene::MainMenu_ListboxListenerNoOp0C), "lanec_scene", "MainMenu_ListboxListenerNoOp0C", GAME_STDCALL(MainMenu_ListboxListenerNoOp0C)},
    {EXE_ROW(fn::scene::GuiListboxListener_Empty10), "lanec_scene", "GuiListboxListener_Empty10", GAME_STDCALL(GuiListboxListener_Empty10)},
    {EXE_ROW(fn::scene::function_4F9190), "lanec_scene", "function_4F9190", GAME_STDCALL(function_4F9190)},
    {EXE_ROW(fn::scene::GuiWidgetListener_Empty00), "lanec_scene", "GuiWidgetListener_Empty00", GAME_STDCALL(GuiWidgetListener_Empty00)},
    {EXE_ROW(fn::scene::GuiWidgetListener_Empty04), "lanec_scene", "GuiWidgetListener_Empty04", GAME_STDCALL(GuiWidgetListener_Empty04)},
    {EXE_ROW(fn::scene::GuiWidgetListener_Empty08), "lanec_scene", "GuiWidgetListener_Empty08", GAME_STDCALL(GuiWidgetListener_Empty08)},
    {EXE_ROW(fn::scene::GuiWidgetListener_Empty0C), "lanec_scene", "GuiWidgetListener_Empty0C", GAME_STDCALL(GuiWidgetListener_Empty0C)},
    {EXE_ROW(fn::scene::GuiWidgetListener_Empty10), "lanec_scene", "GuiWidgetListener_Empty10", GAME_STDCALL(GuiWidgetListener_Empty10)},
};
const bool installed = install(rows);
}  // namespace
}
