// xnetwork564f60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork564f60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout564f60e {
namespace {
// 564F60
// to polish: 5 places without a name
void LeaderboardsScreen_OnReadComplete(LeaderboardsScreen* self, Object_4* object) {
    if (self->field_4.field_1 != 0) {
        auto* upperArrows = self->upperArrows.get();
        u8* child_B8{};
        if (upperArrows->field_85 == 0) {
            child_B8 = self->field_B8.get();
        }
        else {
            child_B8 = exe::GuiListbox_GetSelectedIndex(upperArrows);
        }
        auto* object_6 = g_E19468.get();
        if (!object_6 || addressOf(child_B8) >= u32(g_E1946C - s32(addressOf(object_6)) >> 6)) object_6 = g_E19468.get();
        const s32 value = at<s32>(object_6, s32(addressOf(child_B8)) * 64);
        if (self->field_20 == value && self->upperScroller.field_0 == self->field_2C) {
            exe::function_563760(&self->field_10, object);
            exe::LeaderboardsScreen_FillRows(self);
            self->field_154 = 0;
            if (g_E19430 == 2) {
                const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
                const s32 value2 = 0;
                for (u32 i = 0u; i < exe::function_4B5800(object); ++i) {
                    auto* child_4 = object->field_4.get();
                    auto* child_42 = object->field_4.get();
                    const s32 value3 = at<s32>(child_42, s32(i) * 96 + 88);
                    if (value3 == s32(u32(activeXuid)) && at<s32>(child_42, s32(i) * 96 + 92) == s32(u32(activeXuid >> 32))) break;
                }
            }
            g_E19698->field_4 = 0;
            if (part<u8>(self->field_158, 0) != 0) {
                exe::GuiManager_SetEnabled(exe::GuiManager_GetOrCreate(0), 1);
                exe::GuiManager_SetPointerVisible(exe::GuiManager_GetOrCreate(0), 1);
            }
        }
        else if (g_E19698->field_4 != 0) exe::MultiMenu_SetLimboState(self, value);
    }
}

// 5650C0
void LeaderboardsScreen_CycleFilter(LeaderboardsScreen* self, GuiScroller* guiScroller) {
    const s32 value = (g_E19430 + 1) % 3;
    g_E19430 = value;
    String string{};
    exe::NativeString_Assign(&string, table_E086B4[value]);
    exe::GuiText_SetEllipsizedSource(self->guiText_134, guiScroller, &string, -1.0f, 1);
    string.destroy();
    self->field_2C = 1;
    if (self->lowerList->field_85 != 0) self->field_164 = 1;
    exe::LeaderboardsScreen_ResetRows(self);
}

// 565190
// to polish: block left with break
u8* LeaderboardsWidgetListener_Current04(LeaderboardsScreen* self, GuiListbox* guiListbox) {
    self->field_14C = 1;
    if (callVirtual<s32>(guiListbox, 23 /* GetTypeId */) == 2) {
        if (guiListbox->field_D8 != 0) {
            if (self->guiListbox_88->field_85 != 0) exe::LeaderboardsScreen_SyncSelection(advance(self, -12), 0);
            return exe::GuiListbox_SelectRow(self->guiListbox_110, guiListbox);
        }
        auto* guiListbox_110 = self->guiListbox_110.get();
        if (guiListbox_110->field_85 == 0 || self->field_148 != 0 || self->guiListbox_88->field_85 != 0) {
            return exe::GuiListbox_SelectRow(self->guiListbox_88, guiListbox);
        }
        self->field_13C.address = addressOf(exe::GuiListbox_GetSelectedIndex(guiListbox_110));
        exe::GuiListbox_Clear(self->guiListbox_110);
        callVirtual(self->guiListbox_88.get(), 24 /* SetActive */, {1});
        exe::GuiListbox_SelectIndex(self->guiListbox_88, self->field_AC);
        self->field_81 = 1;
        self->field_109 = 0;
        return exe::GuiListbox_SelectRow(self->guiListbox_88, guiListbox);
    }
    if (callVirtual<s32>(guiListbox, 23 /* GetTypeId */) == 3) {
        auto* result = callVirtual<u8*>(guiListbox, 19 /* SetAlpha */, {1.0f});
        if (guiListbox != self->guiListbox_128.get()) {
            result = guiListbox->field_F0.get();
            if (!result) result = pointer<u8>(game::exe::var::data::data_E19474);
            if (*result != 167) {
                auto* child_F0 = guiListbox->field_F0.get();
                if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E19474);
                if (*child_F0 == 165) {
                    auto* guiListbox_1102 = self->guiListbox_110.get();
                    if (guiListbox_1102->field_85 != 0) {
                        auto* selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox_1102);
                        if (selectedIndex == pointer<u8>(0xFFFFFFFF)) return selectedIndex;
                        auto* xenonSystemManager = g_F8ABE8.get();
                        auto* result2 = exe::function_4BCD20(&self->field_4, exe::GuiListbox_GetSelectedIndex(self->guiListbox_110));
                        const s32 value_5C = result2->field_5C;
                        const s32 value_58 = result2->field_58;
                        return exe::function_A4D440(exe::XenonSystemManager_GetActiveUserSlot(xenonSystemManager), value_58, value_5C);
                    }
                }
                else {
                    auto* child_F02 = guiListbox->field_F0.get();
                    if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E19474);
                    if (*child_F02 == 163) return exe::LeaderboardsScreen_ReturnToMenu(advance(self, -12));
                }
                return child_F0;
            }
        }
        if (self->field_148 != 0) return result;
        return exe::LeaderboardsScreen_CycleFilter(advance(self, -12), 1);
    }
    do {
        if (guiListbox == self->guiListbox_98.get()) {
            exe::GuiScroller_SetAutoScroll(&self->upperScroller, 2, s32(floatBits(0.004f)), 1);
            if (self->field_148 == 0 && self->guiListbox_88->field_85 == 0) {
                self->field_13C.address = addressOf(exe::GuiListbox_GetSelectedIndex(self->guiListbox_110));
                exe::GuiListbox_Clear(self->guiListbox_110);
                callVirtual(self->guiListbox_88.get(), 24 /* SetActive */, {1});
                exe::GuiListbox_SelectIndex(self->guiListbox_88, self->field_AC);
                self->field_81 = 1;
                self->field_109 = 0;
            }
        }
        else {
            if (guiListbox == self->upperArrows.get()) {
                exe::GuiScroller_SetAutoScroll(&self->upperScroller, 1, s32(floatBits(0.004f)), 1);
            }
            else {
                if (guiListbox != self->upperThumb.get()) break;
                exe::GuiScroller_BeginThumbDrag(&self->upperScroller);
            }
            exe::LeaderboardsScreen_SyncSelection(advance(self, -12), 1);
        }
    } while (false);
    do {
        if (guiListbox == self->lowerList.get()) {
            if (g_E19430 != 0) {
                exe::GuiScroller_SetAutoScroll(&self->lowerScroller, 2, s32(floatBits(0.004f)), 1);
                break;
            }
            if (self->guiListbox_110->field_85 != 0) {
                const s32 value = self->field_20 + 17;
                if (value < self->field_140) {
                    self->field_20 = value;
                    self->field_148 = 1;
                    self->field_158 = 2;
                    self->field_15C = 1;
                    break;
                }
            }
        }
        else {
            if (guiListbox != self->lowerArrows.get()) {
                if (guiListbox != self->lowerThumb.get()) break;
                exe::GuiScroller_BeginThumbDrag(&self->lowerScroller);
                break;
            }
            if (g_E19430 != 0) {
                exe::GuiScroller_SetAutoScroll(&self->lowerScroller, 1, s32(floatBits(0.004f)), 1);
                break;
            }
            if (self->guiListbox_110->field_85 != 0) {
                const s32 value2 = self->field_20 - 17;
                if (value2 > 0) {
                    self->field_20 = value2;
                    self->field_148 = 1;
                    self->field_158 = 1;
                    self->field_15C = 1;
                    break;
                }
            }
        }
        self->field_15C = 0;
    } while (false);
    if (callVirtual<s32>(guiListbox, 23 /* GetTypeId */) == 6) {
        return callVirtual<u8*>(guiListbox, 34 /* NavigateOneStep */, {2, 0, 1.0f});
    }
    auto* result3 = callVirtual<u8*>(guiListbox, 23 /* GetTypeId */);
    if (result3 != pointer<u8>(0x12)) return result3;
    auto* result4 = callVirtual<u8*>(guiListbox, 33 /* Navigate */, {2});
    return result4;
}

// 5661C0
u8* MultiSessionBrowserScreen_GetSelectedSessionIndex(MultiSessionBrowserScreen* self) {
    if (self->field_148 == 0) return exe::GuiListbox_GetSelectedIndex(self);
    const s32 value_164 = self->field_164;
    return exe::GuiListbox_GetSelectedIndex(self) + value_164;
}

// 5662F0
void function_5662F0(s32 value) {
    g_E086C0 = value;
}

// 566370
s32 function_566370(Object_16* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    return arg1 * 160 + self->field_4;
}

// 568490
bool SessionRecord_HasRequiredContent(SessionRecord* self) {
    const u32 value_88 = self->field_88;
    const u32 value_8C = self->field_8C;
    auto* frontEnd = g_E188A8.get();
    const u32 value = frontEnd->field_72C & value_8C;
    if ((frontEnd->field_728 & value_88) == value_88 && value == value_8C) return true;
    return false;
}

// 568B60
GuiListbox* MultiSessionBrowserScreen_OnWidgetHover(MultiSessionBrowserScreen* self, GuiWidget* guiWidget, s32 arg2) {
    auto* result = callVirtual<GuiListbox*>(guiWidget, 23 /* GetTypeId */);
    if (result == pointer<GuiListbox>(0x3)) {
        const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
        return callVirtual<GuiListbox*>(guiWidget, 19 /* SetAlpha */, {x});
    }
    if (guiWidget == self->guiWidget_108.get()) {
        auto* sessionPanel = self->sessionPanel.get();
        if (sessionPanel->field_85 == 0) return sessionPanel;
        callVirtual(self->sessionTab.get(), 33, {1});
        self->sessionTabOn = 1;
        return exe::GuiListbox_Clear(self->sessionPanel);
    }
    if (guiWidget == self->otherTab.get() || guiWidget == self->sessionTab.get()) return result;
    if (guiWidget != self->guiWidget_A0.get() && guiWidget != self->firstArrows.get() && guiWidget != self->secondArrows.get() && guiWidget != self->guiWidget_A8.get() && guiWidget != self->thirdArrows.get() && guiWidget != self->guiWidget_74.get() && guiWidget == self->firstThumb.get() && self->field_168 != 0) {
        if (guiWidget == self->secondThumb.get() && self->field_1C4 != 0 && guiWidget == self->thirdThumb.get() && self->field_220 != 0) {
            return result;
        }
    }
    if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) == 6) {
        return callVirtual<GuiListbox*>(guiWidget, 34, {u8(arg2) != 0, 0, 1.0f});
    }
    auto* result2 = callVirtual<GuiListbox*>(guiWidget, 23 /* GetTypeId */);
    if (result2 != pointer<GuiListbox>(0x12)) return result2;
    auto* result3 = callVirtual<GuiListbox*>(guiWidget, 33, {u8(arg2) != 0});
    return result3;
}

void enter_5650C0(Cpu& c) { enterPrivate(c, 0, [&] { return LeaderboardsScreen_CycleFilter(incoming<LeaderboardsScreen*>(c.ecx), incoming<GuiScroller*>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::LeaderboardsScreen_OnReadComplete), "auto_network", "LeaderboardsScreen_OnReadComplete", GAME_MEMBER(LeaderboardsScreen_OnReadComplete)},
    {s32(game::exe::fn::other::BSP_LeaderboardsScreen_CycleFilter), "auto_network", "LeaderboardsScreen_CycleFilter", enter_5650C0},
    {EXE_ROW(fn::network::LeaderboardsWidgetListener_Current04), "auto_network", "LeaderboardsWidgetListener_Current04", GAME_MEMBER(LeaderboardsWidgetListener_Current04)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_GetSelectedSession), "auto_network", "MultiSessionBrowserScreen_GetSelectedSessionIndex", GAME_MEMBER(MultiSessionBrowserScreen_GetSelectedSessionIndex)},
    {EXE_ROW(fn::network::fn_5662F0), "auto_network", "function_5662F0", GAME_MEMBER(function_5662F0)},
    {EXE_ROW(fn::network::fn_566370), "auto_network", "function_566370", GAME_MEMBER(function_566370)},
    {EXE_ROW(fn::network::BSP_SessionRecord_HasRequiredContent), "auto_network", "SessionRecord_HasRequiredContent", GAME_MEMBER(SessionRecord_HasRequiredContent)},
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_OnWidgetHover), "auto_network", "MultiSessionBrowserScreen_OnWidgetHover", GAME_MEMBER(MultiSessionBrowserScreen_OnWidgetHover)},
};
extern "C" const x32::Fn k3a_005661C0 = GAME_MEMBER(MultiSessionBrowserScreen_GetSelectedSessionIndex); extern "C" void k3_005661C0(x32::Cpu& c) { k3a_005661C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00566370 = GAME_MEMBER(function_566370); extern "C" void k3_00566370(x32::Cpu& c) { k3a_00566370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005662F0 = GAME_MEMBER(function_5662F0); extern "C" void k3_005662F0(x32::Cpu& c) { k3a_005662F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00568490 = GAME_MEMBER(SessionRecord_HasRequiredContent); extern "C" void k3_00568490(x32::Cpu& c) { k3a_00568490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
