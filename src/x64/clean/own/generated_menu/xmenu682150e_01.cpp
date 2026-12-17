// xmenu682150e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu682150e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu682150e {
namespace {
// 682150
u32 HudWarningScreen_Exit(HudWarningScreen* self) {
    callVirtual(self->sign.get(), 13 /* SetVisible */, {0});
    const s32 global_CE2220 = g_CE2220;
    auto* object = &self->sounds;
    s32 value = 4;
    for (;;) {
        auto* child_0 = object->field_0.get();
        u32 result = child_0 ? -1 : 0;
        if (result & 0xE19311u) {
            result = callVirtual<u32>(child_0, 2, {0});
            auto* child_02 = object->field_0.get();
            if (child_02) {
                result = call<u32>(u32(global_CE2220), 0, {&child_02->field_4});
                if (result == 0u) result = callVirtual<u32>(child_02, 0);
                object->field_0.address = 0;
            }
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return result;
        value = value2;
    }
}

// 6821C0
Unknown* Unknown_VtCF7184_Construct(Unknown* self) {
    Object_7 local{};
    local.unknown_8.address = addressOf(self);
    exe::FrontEndScreen_Construct(self);
    auto* object = &self->field_30;
    self->vtable = kText_h;
    exe::function_BF7CD1(object, 4, 4, kFunction_PointerSlot_ConstructNull, kFunction_RefCountedPointerSlot_Destroy);
    exe::function_BF7CD1(&self->field_40, 4, 4, kFunction_PointerSlot_ConstructNull_, kFunction_RefCountedPointerSlot_Destroy_);
    auto* object2 = as<Object_5>(self->items_28);
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_74 = 0;
    local.field_4.address = addressOf(pointer<s32>(game::exe::var::data::data_E08CC4));
    auto* p = pointer<s32>(game::exe::var::data::data_E08CC4);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    for (;;) {
        at<float>(object, -40) = 0.0f;
        object2->field_0 = 0;
        const s32 p2 = *p;
        if (p2 == 0) {
            auto* child_0 = object->field_0.get();
            if (child_0) {
                letGo(child_0);
                object->field_0.address = 0;
            }
            object->field_0.address = 0;
        }
        else {
            string.construct(pointer<char>(p2));
            auto* acquireByName = exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string);
            auto* acquireByName2 = (*acquireByName).get();
            auto* child_02 = object->field_0.get();
            if (child_02 != acquireByName2) {
                object->field_0.address = addressOf(acquireByName2);
                hold(acquireByName2);
                if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
            }
            auto* child_03 = local.field_0.get();
            if (child_03) {
                letGo(child_03);
                local.field_0.address = 0;
            }
            string.destroy();
        }
        object2 = advance(object2, 1);
        p = local.field_4.get() + 1;
        object = advance(object, 4);
        local.field_4.address = addressOf(p);
        if (s32(addressOf(p)) >= s32(game::exe::var::data::data_E08CD4)) return self;
    }
}

// 6823C0
void HudWarningScreen_Layout(HudWarningScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_first_Group));
    self->sign.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_70, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_warning_text));
    self->guiWidget_50.address = addressOf(exe::GuiWidget_FindChildByName(self->sign, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_warning_1_Icon));
    self->guiWidget_54.address = addressOf(exe::GuiWidget_FindChildByName(self->sign, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_warning_2_Icon));
    self->guiWidget_58.address = addressOf(exe::GuiWidget_FindChildByName(self->sign, &string, 1));
    string.destroy();
    self->field_6C = 1.0f;
    string.construct(pointer<char>(kText_second_Group));
    self->guiWidget_60.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_70, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_third_Group));
    self->guiWidget_64.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_70, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_warning_2_text));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiWidget_64, &string2, 1);
    Object_11 local{};
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = 1.0f;
    callVirtual(childByName, 20 /* SetColor */, {&local});
    string2.destroy();
}

// 682740
s32 HudWarningScreen_Register(HudWarningScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_Warning));
    self->guiWidget_70.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    const s32 result = callVirtual<s32>(self, 5);
    self->keepWidgets = 0;
    return result;
}

// 682990
void HudWarningScreen_ShowSecondText(HudWarningScreen* self, s32 extra, String* string, s32 arg2, s32 arg3) {
    String string2{};
    string2.construct(pointer<char>(kText_second_Text));
    callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string2, 1), 20 /* SetColor */, {arg2});
    string2.destroy();
    string2.construct(pointer<char>(kText_second_Text));
    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string2, 1), extra, string, 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_second_1_Icon));
    callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string2, 1), 34, {arg3, 0, 1.0f});
    string2.destroy();
    String string3{};
    string3.construct(pointer<char>(kText_second_2_Icon));
    callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string3, 1), 34, {arg3, 0, 1.0f});
    string3.destroy();
    callVirtual(self->guiWidget_60.get(), 13 /* SetVisible */, {1});
}

// 682BD0
void HudWarningScreen_SetWarning2Text(HudWarningScreen* self, s32 arg1, char* to) {
    String& string2 = argumentObject<String>(1);
    String string{};
    string.construct(pointer<char>(kText_warning_2_text));
    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->guiWidget_64, &string, 1), 0, &string2, 1);
    string.destroy();
    string2.destroy();
}

// 682CB0
void HudWarningScreen_ShowOxygen(HudWarningScreen* self, s32 extra) {
    self->field_1C = self->frameSeconds + self->field_1C;
    callVirtual(self->sign.get(), 13 /* SetVisible */, {1});
    exe::GuiText_SetLocalisedCString(self->guiWidget_50, extra, kText_ingame_warning_o2, 1);
    const float x = (float(std::sin(double(self->field_1C * 6.2831855f))) + 1.0f) * 0.5f * 0.7f + 0.3f;
    callVirtual(self->guiWidget_50.get(), 19 /* SetAlpha */, {x});
    callVirtual(self->guiWidget_54.get(), 19 /* SetAlpha */, {x});
    callVirtual(self->guiWidget_58.get(), 19 /* SetAlpha */, {x});
    exe::HudWarningScreen_PlayWarningSound(self, 1);
}

// 682E10
void HudWarningScreen_ShowExitZone(HudWarningScreen* self, s32 extra) {
    self->field_24 = self->frameSeconds + self->field_24;
    callVirtual(self->sign.get(), 13 /* SetVisible */, {1});
    exe::GuiText_SetLocalisedCString(self->guiWidget_50, extra, kText_ingame_warning_exitezone, 1);
    const float x = (float(std::sin(double(self->field_24 * 6.2831855f))) + 1.0f) * 0.5f * 0.7f + 0.3f;
    callVirtual(self->guiWidget_50.get(), 19 /* SetAlpha */, {x});
    callVirtual(self->guiWidget_54.get(), 19 /* SetAlpha */, {x});
    callVirtual(self->guiWidget_58.get(), 19 /* SetAlpha */, {x});
    exe::HudWarningScreen_PlayWarningSound(self, 3);
}

// 682ED0
void HudWarningScreen_ShowStall(HudWarningScreen* self, s32 extra) {
    self->field_18 = self->frameSeconds + self->field_18;
    callVirtual(self->sign.get(), 13 /* SetVisible */, {1});
    exe::GuiText_SetLocalisedCString(self->guiWidget_50, extra, kText_ingame_warning_stall, 1);
    const float x = (float(std::sin(double(self->field_18 * 6.2831855f))) + 1.0f) * 0.5f * 0.7f + 0.3f;
    callVirtual(self->guiWidget_50.get(), 19 /* SetAlpha */, {x});
    callVirtual(self->guiWidget_54.get(), 19 /* SetAlpha */, {x});
    callVirtual(self->guiWidget_58.get(), 19 /* SetAlpha */, {x});
    String string{};
    string.construct(pointer<char>(kText_Advanced_Hint_Stall));
    exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string, 0);
    string.destroy();
    exe::HudWarningScreen_PlayWarningSound(self, 0);
}

// 683300
void GuiScroller_SetAutoScroll(GuiScroller* self, s32 a, float speed, s32 b) {
    self->field_20 = a;
    self->field_24 = speed;
    self->field_58 = u8(b);
}

// 683320
void GuiScroller_EndThumbDrag(GuiScroller* self) {
    self->dragging = 0;
}

// 683330
void GuiScroller_SetWidgetAlphas(GuiScroller* self, float x1, float x2, s32 arg3) {
    callVirtual(self->field_28.get(), 19, {x1});
    if (self->field_4) callVirtual(self->field_4.get(), 19, {x2});
    if (self->field_8) callVirtual(self->field_8.get(), 19, {arg3});
}

// ---- functions whose arguments come in registers
void enter_682990(Cpu& c) { enterPrivate(c, 3, [&] { return HudWarningScreen_ShowSecondText(incoming<HudWarningScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<String*>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2)); }); }
void enter_682CB0(Cpu& c) { enterPrivate(c, 0, [&] { return HudWarningScreen_ShowOxygen(incoming<HudWarningScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_682E10(Cpu& c) { enterPrivate(c, 0, [&] { return HudWarningScreen_ShowExitZone(incoming<HudWarningScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_682ED0(Cpu& c) { enterPrivate(c, 0, [&] { return HudWarningScreen_ShowStall(incoming<HudWarningScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudWarningScreen_Exit), "auto_menu", "HudWarningScreen_Exit", GAME_MEMBER(HudWarningScreen_Exit)},
    {EXE_ROW(fn::other::Unknown_VtCF7184_Construct_006821c0), "auto_menu", "Unknown_VtCF7184_Construct", GAME_MEMBER(Unknown_VtCF7184_Construct)},
    {EXE_ROW(fn::menu::HudWarningScreen_Layout), "auto_menu", "HudWarningScreen_Layout", GAME_MEMBER(HudWarningScreen_Layout)},
    {EXE_ROW(fn::menu::HudWarningScreen_Register), "auto_menu", "HudWarningScreen_Register", GAME_MEMBER(HudWarningScreen_Register)},
    {s32(game::exe::fn::hud::BSP_HudWarningScreen_ShowSecondText), "auto_menu", "HudWarningScreen_ShowSecondText", enter_682990},
    {EXE_ROW(fn::hud::BSP_HudWarningScreen_SetWarning2Text), "auto_menu", "HudWarningScreen_SetWarning2Text", GAME_MEMBER(HudWarningScreen_SetWarning2Text)},
    {s32(game::exe::fn::hud::BSP_HudWarningScreen_ShowOxygen), "auto_menu", "HudWarningScreen_ShowOxygen", enter_682CB0},
    {s32(game::exe::fn::hud::BSP_HudWarningScreen_ShowExitZone), "auto_menu", "HudWarningScreen_ShowExitZone", enter_682E10},
    {s32(game::exe::fn::planes::BSP_HudWarningScreen_ShowStall), "auto_menu", "HudWarningScreen_ShowStall", enter_682ED0},
    {EXE_ROW(fn::hud::BSP_GuiScroller_SetAutoScroll), "auto_menu", "GuiScroller_SetAutoScroll", GAME_MEMBER(GuiScroller_SetAutoScroll)},
    {EXE_ROW(fn::hud::BSP_GuiScroller_EndThumbDrag), "auto_menu", "GuiScroller_EndThumbDrag", GAME_MEMBER(GuiScroller_EndThumbDrag)},
    {EXE_ROW(fn::hud::BSP_GuiScroller_SetWidgetAlphas), "auto_menu", "GuiScroller_SetWidgetAlphas", GAME_MEMBER(GuiScroller_SetWidgetAlphas)},
};
extern "C" const x32::Fn k3a_006821C0 = GAME_MEMBER(Unknown_VtCF7184_Construct); extern "C" void k3_006821C0(x32::Cpu& c) { k3a_006821C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00682BD0 = GAME_MEMBER(HudWarningScreen_SetWarning2Text); extern "C" void k3_00682BD0(x32::Cpu& c) { k3a_00682BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683330 = GAME_MEMBER(GuiScroller_SetWidgetAlphas); extern "C" void k3_00683330(x32::Cpu& c) { k3a_00683330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683300 = GAME_MEMBER(GuiScroller_SetAutoScroll); extern "C" void k3_00683300(x32::Cpu& c) { k3a_00683300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683320 = GAME_MEMBER(GuiScroller_EndThumbDrag); extern "C" void k3_00683320(x32::Cpu& c) { k3a_00683320(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00682990 = &::game::xmenu682150e::enter_682990; extern "C" void k3_00682990(x32::Cpu& c) { k3a_00682990(c); }   // K3 direct target (batch 6: adapter of this module)
