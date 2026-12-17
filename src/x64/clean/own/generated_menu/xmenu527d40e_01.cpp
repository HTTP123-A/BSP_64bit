// xmenu527d40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu527d40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu527d40e {
namespace {
// 527D40
s32 ControlLayoutScreen_Destroy_Adjustor8(ControlLayoutScreen* self, s32 arg1) {
    return exe::ControlLayoutScreen_Destroy(advance(self, -8), arg1);
}

// 527E60
s32 ControlLayoutScreen_Register(ControlLayoutScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_FE_controls_X360_listbox));
    self->guiWidget_10.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_FE_controls_X360));
    self->guiWidget_14.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string2, 1, 0));
    string2.destroy();
    self->field_2C = 0;
    return callVirtual<s32>(self, 5 /* Empty14 */);
}

// 528240
// to polish: 79 places without a name
void ControlLayoutScreen_Enter(ControlLayoutScreen* self) {
    const s32 value_61F = g_E188A8->field_61F;
    struct { String part; u8 rest[48]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 32) = addressOf(self);
    if (u8(value_61F) == 0) {
        exe::NativeString_Assign(advance(&string, 36), kText_FE_opt_title_control);
        exe::FrontEndFrame_Select(6, 0, 0, advance(&string, 36));
        advance(&string, 36)->destroy();
        exe::NativeString_Assign(advance(&string, 36), kText_Main_Listbox);
        self->guiListbox_18.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_10, advance(&string, 36), 1));
        advance(&string, 36)->destroy();
        exe::NativeString_Assign(advance(&string, 36), kText_ingame_Listbox);
        callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_10, advance(&string, 36), 1), 13 /* SetVisible */, {0});
        advance(&string, 36)->destroy();
    }
    else {
        exe::NativeString_Assign(advance(&string, 36), kText_ingame_Listbox);
        self->guiListbox_18.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_10, advance(&string, 36), 1));
        advance(&string, 36)->destroy();
        exe::NativeString_Assign(advance(&string, 36), kText_Main_Listbox);
        callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_10, advance(&string, 36), 1), 13 /* SetVisible */, {0});
        advance(&string, 36)->destroy();
        exe::FrontEndFrame_SelectDefault();
    }
    callVirtual(self->guiListbox_18.get(), 13 /* SetVisible */, {1});
    exe::GuiListbox_ClearRows(self->guiListbox_18);
    advance(&string, 24)->construct(pointer<char>(kText_MainListbox_Text));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiListbox_18, advance(&string, 24), 1);
    advance(&string, 24)->destroy();
    auto* object = pointer<Object_8>(game::exe::var::data::data_E08664);
    do {
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(childByName, 0);
        exe::GuiText_SetLocalisedCString(cloneSubtree, self, object->field_0, 1);
        exe::GuiListbox_InsertRow(self->guiListbox_18, cloneSubtree, 0, 0);
        object = advance(object, 4);
    } while (s32(addressOf(object)) < s32(game::exe::var::menu::layoutSelectedValue));
    exe::GuiListbox_SetListener(self->guiListbox_18, &self->field_8);
    exe::GuiListbox_SelectIndex(self->guiListbox_18, g_E08670);
    callVirtual(self->guiListbox_18.get(), 24 /* SetActive */, {1});
    callVirtual(self->guiListbox_18.get(), 32 /* RefreshSelection */, {1});
    exe::GuiListbox_ResetHighlight(self->guiListbox_18, 1, 1);
    at<s32>(&string, 24) = game::exe::var::data::labelNames;
    at<s32>(&string, 16) = at<s32>(&string, 32) + 28;
    string.length = 0;
    at<s32>(&string, 8) = at<s32>(&string, 24);
    s32 length2 = 0;
    s32 value = 0;
    s32 value2 = 0;
    for (;;) {
        if (pointer<u8>(at<s32>(&string, 32))[40] != 0) length2 = length2 == 0;
        const s32 value3 = at<s32>(pointer<u8>(at<s32>(&string, 8)), 0);
        advance(&string, 36)->construct(pointer<char>(value3));
        const s32 value4 = value + length2 * 2 + length2;
        exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(at<s32>(pointer<u8>(at<s32>(&string, 16)), 0), advance(&string, 36), 1), value, (value2 + value4 * 2 + value4) * 8 + s32(game::exe::var::data::repeatKey), 1);
        advance(&string, 36)->destroy();
        at<s32>(&string, 8) += 4;
        ++value2;
        if (value2 < 3) {
            length2 = string.length;
        }
        else {
            at<s32>(&string, 16) += 4;
            ++value;
            if (value < 3) {
                length2 = string.length;
                at<s32>(&string, 8) = at<s32>(&string, 24);
                value2 = 0;
            }
            else {
                ++string.length;
                Object_10* object2 = pointer<Object_10>(at<s32>(&string, 24) + 12);
                at<s32>(&string, 24) = addressOf(object2);
                if (s32(addressOf(object2)) >= s32(game::exe::var::data::data_E0868C)) break;
                length2 = string.length;
                at<s32>(&string, 16) = at<s32>(&string, 32) + 28;
                at<s32>(&string, 8) = at<s32>(&string, 24);
                value = 0;
                value2 = 0;
            }
        }
    }
    string.construct(pointer<char>(kText_globals_back));
    advance(&string, 8)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 16)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 24)->construct(pointer<char>(kText_globals_navigate));
    advance(&string, 36)->construct(pointer<char>(game::exe::var::strings::empty));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, 0, advance(&string, 36), 1, -77, advance(&string, 24), 1, 0, advance(&string, 16), 1, 0, advance(&string, 8), 1, -93, &string, 2);
    advance(&string, 36)->destroy();
    advance(&string, 24)->destroy();
    advance(&string, 16)->destroy();
    advance(&string, 8)->destroy();
    string.destroy();
    advance(&string, 44)->construct(pointer<char>(kText_ingame_FrameBox));
    auto* childByName2 = exe::GuiWidget_FindChildByName(at<s32>(pointer<u8>(at<s32>(&string, 32)), 20), advance(&string, 44), 1);
    at<u8>(&string, 32) = g_E188A8->field_61F;
    callVirtual(childByName2, 13 /* SetVisible */, {at<s32>(&string, 32)});
    advance(&string, 44)->destroy();
}

// 5289E0
u8* ControlLayoutWidgetListener_Current04(Object_12* object) {
    auto* result = callVirtual<u8*>(object, 23);
    if (result != pointer<u8>(0x3)) return result;
    callVirtual(object, 19, {1.0f});
    auto* child_F0 = object->field_F0.get();
    if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E18DB8);
    if (*child_F0 == 167) return child_F0;
    auto* child_F02 = object->field_F0.get();
    if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E18DB8);
    if (*child_F02 != 162) {
        auto* child_F03 = object->field_F0.get();
        if (!child_F03) child_F03 = pointer<u8>(game::exe::var::data::data_E18DB8);
        if (*child_F03 == 163) {
            auto* pushInterfaceRequest = exe::FrontEndManager_PushInterfaceRequest(g_E198B8, 12, 0);
            return pushInterfaceRequest;
        }
    }
    return child_F02;
}

// 528B00
void HudCounter_FormatTime(HudCounter* self, ControlLayoutScreen* controlLayoutScreen, float x1) {
    const float x = self->field_98 - x1;
    self->field_98 = x;
    if (0.0f >= x) {
        callVirtual(self->root.get(), 13, {0});
        return;
    }
    const s32 value_A0 = self->field_A0;
    u32 local[32]{};
    if (value_A0 == 0) {
        const s32 value = s32(x);
        const s32 value2 = value % 3600;
        exe::sprintf(local, kText__02d_02d_02d, value / 3600, value2 / 60, value2 % 60);
    }
    else {
        const s32 value3 = value_A0 - 1;
        if (value_A0 == 1) {
            const s32 value4 = s32(x);
            exe::sprintf(local, kText__02d_02d, value4 / 60, value4 % 60);
        }
        else if (value3 == 1) exe::sprintf(local, kText__02d, s32(x));
    }
    exe::GuiText_SetLocalisedCString(self->secondText, controlLayoutScreen, local, 1);
}

// 529060
Object_15* HudCounters_RestoreHiddenA5(HudCounters* self, Object_15* object) {
    if (self->field_24 <= 0) return object;
    s32 value = 0;
    for (;;) {
        auto* result = callVirtual<Object_15*>(self->maxWaitUs->items_0[value]->field_0.get(), 14);
        if (u8(addressOf(result)) == 0) {
            auto* maxWaitUs = self->maxWaitUs.get();
            auto* child_0 = maxWaitUs->items_0[value].get();
            result = as<Object_15>(&maxWaitUs->items_0[value]);
            if (child_0->field_A5 != 0 && child_0->field_A6 == 0) {
                callVirtual(child_0->field_0.get(), 13, {1});
                result = self->maxWaitUs.get();
                result->items_0[value]->field_A5 = 0;
            }
        }
        ++value;
        if (value >= self->field_24) return result;
    }
}

// 5290D0
void HudCounters_HideAllA6(HudCounters* self) {
    for (s32 i = 0; i < self->field_24; ++i) {
        if (callVirtual<bool>(self->maxWaitUs->items_0[i]->field_0.get(), 14)) {
            callVirtual(self->maxWaitUs->items_0[i]->field_0.get(), 13, {0});
            self->maxWaitUs->items_0[i]->field_A6 = 1;
        }
    }
}

// 5292E0
void HudCounters_RestoreHiddenA7(HudCounters* self) {
    for (s32 i = 0; i < self->field_24; ++i) {
        if (!callVirtual<bool>(self->maxWaitUs->items_0[i]->field_0.get(), 14)) {
            auto* child_0 = self->maxWaitUs->items_0[i].get();
            if (child_0->field_A6 == 0 && child_0->field_A7 != 0) {
                callVirtual(child_0->field_0.get(), 13, {1});
                self->maxWaitUs->items_0[i]->field_A7 = 0;
            }
        }
    }
}

// 5293B0
// to polish: 12 places without a name
void HudCounters_HideUnderScreen54(HudCounters* self) {
    const float x = g_109CF04->field_D == 0 ? 0.71f : 0.89f;
    u32 local[3]{};
    for (s32 i = 0; i < self->field_24; ++i) {
        const s32 value = i * 4;
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(at<s32>(pointer<u8>(at<s32>(self->maxWaitUs, value)), 8), local);
        if (*resolvedPosition >= x && g_E198C4->field_54->field_4 != 0) {
            callVirtual(pointer<void>(at<s32>(pointer<u8>(at<s32>(self->maxWaitUs, value)), 0)), 13, {0});
            pointer<u8>(at<s32>(self->maxWaitUs, value))[168] = 1;
        }
        else {
            Object_20* object = pointer<Object_20>(at<s32>(self->maxWaitUs, value));
            if (object->field_A8 != 0) {
                callVirtual(object->field_0.get(), 13, {1});
                pointer<u8>(at<s32>(self->maxWaitUs, value))[168] = 0;
            }
        }
    }
}

// 529490
void HudCounters_RestoreHiddenA8(HudCounters* self) {
    for (s32 i = 0; i < self->field_24; ++i) {
        if (!callVirtual<bool>(self->maxWaitUs->items_0[i]->field_0.get(), 14)) {
            auto* child_0 = self->maxWaitUs->items_0[i].get();
            if (child_0->field_A8 != 0) {
                callVirtual(child_0->field_0.get(), 13, {1});
                self->maxWaitUs->items_0[i]->field_A8 = 0;
            }
        }
    }
}

// 529620
void TMPL_PtrArray_EraseAt(Object_21* self, s32 i) {
    for (; i < self->field_4 - 1; ++i) {
        auto* child_0 = self->field_0.get();
        at<s32>(child_0, i * 4) = child_0->items_4[i];
    }
    --self->field_4;
}

// 529650
s32 TMPL_PtrArray_IndexOf(Object_23* self, s32* to) {
    auto* child_0 = self->field_0.get();
    const u32 value = addressOf(advance(child_0, self->field_4 * 4));
    if (addressOf(child_0) < value) {
        const s32 to2 = *to;
        auto* object = child_0;
        do {
            if (object->field_0 == to2) {
                const s32 value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
                return value2;
            }
            object = advance(object, 4);
        } while (addressOf(object) < value);
    }
    return -1;
}

// ---- functions whose arguments come in registers
void enter_528B00(Cpu& c) { enterPrivate(c, 1, [&] { return HudCounter_FormatTime(incoming<HudCounter*>(c.ecx), incoming<ControlLayoutScreen*>(c.ebx), incomingArgument<float>(c, 0)); }); }
void enter_529060(Cpu& c) { enterPrivate(c, 0, [&] { return HudCounters_RestoreHiddenA5(incoming<HudCounters*>(c.ecx), incoming<Object_15*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::ControlLayoutScreen_Destroy_Adjustor8), "auto_menu", "ControlLayoutScreen_Destroy_Adjustor8", GAME_MEMBER(ControlLayoutScreen_Destroy_Adjustor8)},
    {EXE_ROW(fn::menu::ControlLayoutScreen_Register), "auto_menu", "ControlLayoutScreen_Register", GAME_MEMBER(ControlLayoutScreen_Register)},
    {EXE_ROW(fn::menu::ControlLayoutScreen_Enter), "auto_menu", "ControlLayoutScreen_Enter", GAME_MEMBER(ControlLayoutScreen_Enter)},
    {EXE_ROW(fn::menu::ControlLayoutWidgetListener_Current04), "auto_menu", "ControlLayoutWidgetListener_Current04", GAME_STDCALL(ControlLayoutWidgetListener_Current04)},
    {s32(game::exe::fn::hud::BSP_HudCounter_FormatTime), "auto_menu", "HudCounter_FormatTime", enter_528B00},
    {s32(game::exe::fn::hud::BSP_HudCounters_RestoreHiddenA5), "auto_menu", "HudCounters_RestoreHiddenA5", enter_529060},
    {EXE_ROW(fn::hud::BSP_HudCounters_HideAllA6), "auto_menu", "HudCounters_HideAllA6", GAME_MEMBER(HudCounters_HideAllA6)},
    {EXE_ROW(fn::menu::HudCounters_RestoreHiddenA7), "auto_menu", "HudCounters_RestoreHiddenA7", GAME_MEMBER(HudCounters_RestoreHiddenA7)},
    {EXE_ROW(fn::hud::BSP_HudCounters_HideUnderScreen54), "auto_menu", "HudCounters_HideUnderScreen54", GAME_MEMBER(HudCounters_HideUnderScreen54)},
    {EXE_ROW(fn::menu::HudCounters_RestoreHiddenA8), "auto_menu", "HudCounters_RestoreHiddenA8", GAME_MEMBER(HudCounters_RestoreHiddenA8)},
    {EXE_ROW(fn::other::TMPL_PtrArray_EraseAt_00529620), "auto_menu", "TMPL_PtrArray_EraseAt", GAME_MEMBER(TMPL_PtrArray_EraseAt)},
    {EXE_ROW(fn::other::TMPL_PtrArray_IndexOf_00529650), "auto_menu", "TMPL_PtrArray_IndexOf", GAME_MEMBER(TMPL_PtrArray_IndexOf)},
};
extern "C" const x32::Fn k3a_005290D0 = GAME_MEMBER(HudCounters_HideAllA6); extern "C" void k3_005290D0(x32::Cpu& c) { k3a_005290D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005293B0 = GAME_MEMBER(HudCounters_HideUnderScreen54); extern "C" void k3_005293B0(x32::Cpu& c) { k3a_005293B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00529620 = GAME_MEMBER(TMPL_PtrArray_EraseAt); extern "C" void k3_00529620(x32::Cpu& c) { k3a_00529620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00529650 = GAME_MEMBER(TMPL_PtrArray_IndexOf); extern "C" void k3_00529650(x32::Cpu& c) { k3a_00529650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00529060 = &::game::xmenu527d40e::enter_529060; extern "C" void k3_00529060(x32::Cpu& c) { k3a_00529060(c); }   // K3 direct target (batch 6: adapter of this module)
