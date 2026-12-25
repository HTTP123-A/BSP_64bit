// by hand: fix_menu, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h5162b0_calls.h"

namespace menu::order_of_battle { void beforeArrows(std::uint32_t screen); void afterArrows(std::uint32_t screen); }   // own/menu/order_of_battle.cpp (unitsel 23.12)

namespace game::h5162b0 {
namespace {
// 5162B0
// to polish: 135 places without a name, block left with break, long
void TacticalLibraryScreen_Update(TacticalLibraryScreen* self, s32 extra, float x1) {
    exe::GuiScroller_Update(&self->scroller, 1);
    struct { String part; u8 rest[48]; } string_{};
    String& string = string_.part;
    if (self->field_8C > 0.0f) self->field_8C = float(double(self->field_8C) - x1);
    if (self->field_5B4 != -1.0f) {                                        // a mission starts after some seconds
        self->field_5B4 = float(double(self->field_5B4) - x1);
        if (0.0f >= self->field_5B4) {
            exe::LoadingQueue_StopAndWait(exe::LoadingQueue_GetInstance(0));
            exe::GuiManager_ResetScreens(exe::GuiManager_GetOrCreate(0));
            auto* object = as<Object_10>(advance(g_E188A8.get(), 1616));
            const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_C4);
            object->field_60 = selectedIndex;
            object->field_5C = selectedIndex;
            exe::MainMenu_PlaySelectedMission(g_E198AC->mainMenu_58, extra);
            self->field_5B4 = -1.0f;
        }
    }
    if (self->view == 3 && exe::MoviePlayer_IsPlaying(g_E18D48) && exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
        exe::MoviePlayer_Stop(g_E18D48);
        exe::NativeString_Assign(advance(&string, 8), game::exe::var::data::emptyText);
        exe::SoundStream_Start(g_E198AC->soundStream_50, advance(&string, 8));
        advance(&string, 8)->destroy();
        exe::SoundStream_RequestFadeIn(g_E198AC->soundStream_50);
        return;
    }
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    if (self->view == 5) {
        exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 6);
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74)) {
            exe::FrontEnd_ShowDifficultySelect(self);
            return;
        }
        ::menu::order_of_battle::beforeArrows(addressOf(self));   // unitsel: rows to their places (scroll), titles above them
        string.length = 0;
        auto* object2 = &self->battleSides;
        s32 length3 = 0;
        Object_13* table{};
        float* size{};
        GuiWidget* guiWidget{};
        GuiWidget* guiWidget2{};
        s32 value{};
        Vec3* resolvedPosition{};
        GuiWidget* guiWidget3{};
        Object_15* result2{};
        s32 value_4{};
        Object_16* object3{};
        float* size2{};
        double value2{};
        GuiWidget* guiWidget4{};
        Object_15* result3{};
        for (;;) {
            auto* child_4 = object2->field_4.get();
            if (!child_4) break;
            const u32 value3 = (object2->field_8 - s32(addressOf(child_4))) / 44;
            if (u32(length3) >= value3) break;
            auto* inst = exe::STL_inst(self->listbox, length3);
            at<s32>(&string, 8) = addressOf(inst);
            auto* result4 = callVirtual<Object_18*>(inst, 10 /* GetCurrentNodeName */);
            s32 value_42 = result4->field_4;
            if (value_42 == 0) value_42 = game::exe::var::data::emptyText;
            const s32 result = exe::function_BF8417(value_42);
            checked::checkIndex<44>(object2, result);
            const s32 value4 = result * 44;
            exe::TacticalLibrary_FindEntryById(self, at<s32>(object2->field_4, value4));
            checked::checkIndex<44>(object2, result);
            if (object2->field_4->items_C[value4] == 0) {
                callVirtual(pointer<void>(at<s32>(&self->orderWidgets, result * 4)), 13, {0});
                callVirtual(pointer<void>(at<s32>(&self->orderWidgets, result * 4 + 160)), 13, {0});
            }
            else {
                do {
                    size = exe::GuiWidget_GetSize(exe::GuiManager_SelectHighlightWidget(exe::GuiManager_GetOrCreate(0), 1));
                    guiWidget2 = pointer<GuiWidget>(at<s32>(&string, 8));
                    at<float>(&string, 28) = *size;
                    resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget2, advance(&string, 44));
                    guiWidget3 = pointer<GuiWidget>(at<s32>(&self->orderWidgets, result * 4));
                    at<float>(&string, 16) = resolvedPosition->x;
                    at<float>(&string, 20) = resolvedPosition->y;
                    at<float>(&string, 24) = resolvedPosition->z;
                    at<double>(&string, 36) = at<float>(&string, 16);
                    size2 = exe::GuiWidget_GetSize(guiWidget3);
                    value2 = *size2 / 1.2000000476837158;
                    guiWidget4 = pointer<GuiWidget>(at<s32>(&self->orderWidgets, result * 4));
                    at<float>(&string, 24) = float(-10.0);
                    at<float>(&string, 16) = float(at<double>(&string, 36) - value2);
                    at<float>(&string, 20) = float(at<float>(&string, 20) - 0.017999999225139618);
                    exe::GuiWidget_SetResolvedPosition(guiWidget4, advance(&string, 16));
                    callVirtual(pointer<void>(at<s32>(&self->orderWidgets, result * 4)), 13, {1});
                    at<s32>(pointer<u8>(at<s32>(&self->orderWidgets, result * 4)), 216) = string.length;
                    result2 = exe::function_4F9360(object2, result);
                    value_4 = result2->field_18.field_4;
                    object3 = &result2->field_18;
                    if (value_4 == 0 || object3->field_8 - value_4 >> 2 == 0) {
                        result3 = exe::function_4F9360(object2, result);
                        if (result3->field_C == 1) {
                            guiWidget = pointer<GuiWidget>(at<s32>(&self->orderWidgets, result * 4));
                            value = 4;
                            table = pointer<Object_13>(guiWidget->table);
                            call(u32(table->field_88), guiWidget, {value, 0, 1.0f});
                            break;
                        }
                    }
                    guiWidget = pointer<GuiWidget>(at<s32>(&self->orderWidgets, result * 4));
                    table = pointer<Object_13>(guiWidget->table);
                    if (self->orderState[result] == 0) {
                        value = 3;
                        call(u32(table->field_88), guiWidget, {value, 0, 1.0f});
                    }
                    else if (s16(callVirtual<s32>(guiWidget, 37)) < 1 || s16(callVirtual<s32>(pointer<void>(at<s32>(&self->orderWidgets, result * 4)), 37)) > 2) {
                        guiWidget = pointer<GuiWidget>(at<s32>(&self->orderWidgets, result * 4));
                        value = 0;
                        table = pointer<Object_13>(guiWidget->table);
                        call(u32(table->field_88), guiWidget, {value, 0, 1.0f});
                    }
                } while (false);
                auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(guiWidget2, &string2);
                at<float>(&string, 16) = resolvedPosition2->x;
                at<float>(&string, 20) = resolvedPosition2->y;
                GuiWidget* guiWidget5 = pointer<GuiWidget>(at<s32>(&self->orderWidgets, result * 4 + 160));
                at<float>(&string, 24) = float(-10.0);
                at<float>(&string, 16) = float(at<float>(&string, 28) + at<float>(&string, 16));
                at<float>(&string, 20) = float(at<float>(&string, 20) - 0.017999999225139618);
                exe::GuiWidget_SetResolvedPosition(guiWidget5, advance(&string, 16));
                callVirtual(pointer<void>(at<s32>(&self->orderWidgets, result * 4 + 160)), 13, {1});
                at<s32>(pointer<u8>(at<s32>(&self->orderWidgets, result * 4 + 160)), 216) = string.length;
                auto* result5 = exe::function_4F9360(object2, result);
                const s32 value_43 = result5->field_18.field_4;
                auto* object4 = &result5->field_18;
                if (value_43 == 0 || object4->field_8 - value_43 >> 2 == 0) {
                    auto* result6 = exe::function_4F9360(object2, result);
                    if (result6->field_C == 1) {
                        callVirtual(pointer<void>(at<s32>(&self->orderWidgets, result * 4 + 160)), 34, {4, 0, 1.0f});
                        ++string.length;
                        length3 = string.length;
                        continue;
                    }
                }
                auto* result7 = exe::function_4F9360(object2, result);
                const s32 value_44 = result7->field_18.field_4;
                auto* object5 = &result7->field_18;
                const s32 value5 = value_44 != 0 ? object5->field_8 - value_44 >> 2 : 0;
                if (self->orderState[result] == value5) {
                    callVirtual(pointer<void>(at<s32>(&self->orderWidgets, result * 4 + 160)), 34, {3, 0, 1.0f});
                    ++string.length;
                    length3 = string.length;
                    continue;
                }
                if (s16(callVirtual<s32>(pointer<void>(at<s32>(&self->orderWidgets, result * 4 + 160)), 37)) < 1 || s16(callVirtual<s32>(pointer<void>(at<s32>(&self->orderWidgets, result * 4 + 160)), 37)) > 2) {
                    callVirtual(pointer<void>(at<s32>(&self->orderWidgets, result * 4 + 160)), 34, {0, 0, 1.0f});
                    ++string.length;
                    length3 = string.length;
                    continue;
                }
            }
            ++string.length;
            length3 = string.length;
        }
        ::menu::order_of_battle::afterArrows(addressOf(self));   // unitsel: the arrows of rows outside the band hidden
    }
    if (self->view == 6) {
        string.length = 0;
        auto* object6 = &self->orderWidgets;
        u32 value6 = 0u;
        Object_13* table2{};
        GuiWidget* guiWidget_0{};
        GuiWidget* inst2{};
        s32 value7{};
        float* size3{};
        GuiWidget* guiWidget_02{};
        float* size4{};
        GuiWidget* guiWidget_03{};
        for (;;) {
            const s32 value_470 = self->field_470;
            if (value_470 == 0) break;
            const u32 value8 = (self->field_474 - value_470) / 44;
            if (value6 >= value8) break;
            checked::checkIndex<44>(advance(self, 1132), value6);
            Object_19* object7 = pointer<Object_19>(self->field_470 + string.length + 24);
            const s32 value_45 = object7->field_4;
            if (value_45 != 0 && object7->field_8 - value_45 >> 2 != 0) {
                do {
                    inst2 = exe::STL_inst(self->listbox, value6);
                    size3 = exe::GuiWidget_GetSize(exe::GuiManager_SelectHighlightWidget(exe::GuiManager_GetOrCreate(0), 1));
                    at<float>(&string, 28) = *size3;
                    exe::GuiWidget_GetResolvedPosition(inst2, advance(&string, 16));
                    guiWidget_02 = object6->guiWidget_0.get();
                    at<double>(&string, 36) = at<float>(&string, 16);
                    size4 = exe::GuiWidget_GetSize(guiWidget_02);
                    guiWidget_03 = object6->guiWidget_0.get();
                    at<float>(&string, 16) = float(at<double>(&string, 36) - *size4 / 1.2000000476837158);
                    at<float>(&string, 20) = float(at<float>(&string, 20) - 0.023000000044703484);
                    exe::GuiWidget_SetResolvedPosition(guiWidget_03, advance(&string, 16));
                    callVirtual(object6->guiWidget_0.get(), 13 /* SetVisible */, {1});
                    guiWidget_0 = object6->guiWidget_0.get();
                    table2 = pointer<Object_13>(guiWidget_0->table);
                    if (at<s32>(object6, -160) == 0) {
                        value7 = 3;
                    }
                    else {
                        if (s16(callVirtual<s32>(guiWidget_0, 37)) >= 1 && s16(callVirtual<s32>(object6->guiWidget_0.get(), 37)) <= 2) break;
                        guiWidget_0 = object6->guiWidget_0.get();
                        table2 = pointer<Object_13>(guiWidget_0->table);
                        value7 = 0;
                    }
                    call(u32(table2->field_88), guiWidget_0, {value7, 0, 1.0f});
                } while (false);
                auto* resolvedPosition3 = exe::GuiWidget_GetResolvedPosition(inst2, &string2);
                at<float>(&string, 16) = resolvedPosition3->x;
                auto* guiWidget_A0 = object6->guiWidget_A0.get();
                at<float>(&string, 20) = resolvedPosition3->y;
                at<float>(&string, 24) = resolvedPosition3->z;
                at<float>(&string, 16) = float(at<float>(&string, 28) + at<float>(&string, 16));
                at<float>(&string, 20) = float(at<float>(&string, 20) - 0.023000000044703484);
                exe::GuiWidget_SetResolvedPosition(guiWidget_A0, advance(&string, 16));
                callVirtual(object6->guiWidget_A0.get(), 13 /* SetVisible */, {1});
                checked::checkIndex<44>(advance(self, 1132), value6);
                Object_20* object8 = pointer<Object_20>(self->field_470 + string.length + 24);
                const s32 value_46 = object8->field_4;
                const s32 value9 = value_46 != 0 ? object8->field_8 - value_46 >> 2 : 0;
                auto* guiWidget_A02 = object6->guiWidget_A0.get();
                if (at<s32>(object6, -160) == value9 - 1) {
                    callVirtual(guiWidget_A02, 34, {3, 0, 1.0f});
                    ++value6;
                    object6 = advance(object6, 4);
                    string.length += 44;
                    continue;
                }
                if (s16(callVirtual<s32>(guiWidget_A02, 37)) < 1 || s16(callVirtual<s32>(object6->guiWidget_A0.get(), 37)) > 2) {
                    callVirtual(object6->guiWidget_A0.get(), 34, {0, 0, 1.0f});
                    ++value6;
                    object6 = advance(object6, 4);
                    string.length += 44;
                    continue;
                }
            }
            else {
                callVirtual(object6->guiWidget_0.get(), 13 /* SetVisible */, {0});
                callVirtual(object6->guiWidget_A0.get(), 13 /* SetVisible */, {0});
            }
            ++value6;
            object6 = advance(object6, 4);
            string.length += 44;
        }
    }
    if (self->view == 7) {
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
            exe::TacticalLibraryScreen_OpenOrderOfBattleView(self);
            return;
        }
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74) && self->field_5B4 == -1.0) self->field_5B4 = float(0.5);
        exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 7);
    }
    if (self->viewMode == 1 && exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
        exe::TacticalLibraryScreen_ToggleView(self);
        const s32 view = self->view;
        if (view == 5) {
            exe::TacticalLibraryScreen_ShowOrderOfBattlePage(self, 1);
        }
        else if (view == 6) {
            exe::TacticalLibraryScreen_ShowUnlocksPage(self, 1);
        }
        else if (view == 2) {
            exe::NativeString_Assign(advance(&string, 36), kText_globals_back);
            exe::NativeString_Assign(advance(&string, 28), kText_globals_scroll_menu);
            exe::NativeString_Assign(advance(&string, 16), kText_globals_navigate);
            exe::NativeString_Assign(&string, kText_globals_3dview);
            exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
            auto* mainMenuCommandBar = g_E1930C.get();
            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, 0, advance(&string, 8), 0, -89, &string, 1, -77, advance(&string, 16), 1, -78, advance(&string, 28), 1, -93, advance(&string, 36), 2);
            advance(&string, 8)->destroy();
            string.destroy();
            advance(&string, 16)->destroy();
            advance(&string, 28)->destroy();
            advance(&string, 36)->destroy();
        }
    }
    else {
        do {
            if (g_F88A30 != 0 && exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 80)) {
                const s32 view2 = self->view;
                if (view2 == 2 || view2 == 5 || view2 == 6) {
                    exe::TacticalLibraryScreen_SwitchView(self, 1);
                    break;
                }
            }
            if (self->viewMode == 0 && exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
                auto* listbox = self->listbox.get();
                if (listbox->field_85 != 0) {
                    exe::TacticalLibraryScreen_Back(self, 1);
                    break;
                }
                callVirtual(listbox, 24, {1});
                if (self->view == 5) {
                    exe::TacticalLibraryScreen_ShowOrderOfBattlePage(self, 1);
                    break;
                }
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 8), kText_globals_back);
                exe::NativeString_Assign(advance(&string, 16), kText_globals_navigate);
                exe::NativeString_Assign(advance(&string, 28), s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(advance(&string, 36), kText_globals_continue);
                auto* mainMenuCommandBar2 = g_E1930C.get();
                exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, -94, advance(&string, 36), 0, 0, advance(&string, 28), 1, -77, advance(&string, 16), 1, -93, advance(&string, 8), 2, 0, &string, 1);
                advance(&string, 36)->destroy();
                advance(&string, 28)->destroy();
                advance(&string, 16)->destroy();
            }
            else {
                if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 80) || self->view != 5) {
                    if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74)) {
                        s32 value10{};
                        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 76) && self->view != 7) {
                            value10 = 1;
                        }
                        else {
                            if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77) || self->view == 7) break;
                            value10 = 0;
                        }
                        exe::TacticalLibraryScreen_StepCarousel(self, 1, value10);
                        break;
                    }
                    const s32 view3 = self->view;
                    if (view3 == 3) {
                        exe::TacticalLibraryScreen_PlayEntryMovie(self, 1);
                        break;
                    }
                    if (view3 == 8) {
                        exe::TacticalLibraryScreen_ApplyNoseArt(self);
                        break;
                    }
                    if (view3 != 6 || !exe::TacticalLibraryScreen_IsEntryUnlocked(self)) break;
                    exe::TacticalLibraryScreen_Back(self, 1);
                    break;
                }
                auto* result8 = callVirtual<Object_23*>(exe::function_A9CA00(self->listbox), 10);
                s32 value_47 = result8->field_4;
                if (value_47 == 0) value_47 = game::exe::var::data::emptyText;
                exe::TacticalLibraryScreen_SelectOrderOfBattleSide(self, exe::function_BF8417(value_47));
                exe::NativeString_Assign(&string, kText_globals_back);
                exe::NativeString_Assign(advance(&string, 8), kText_globals_3dview);
                exe::NativeString_Assign(advance(&string, 16), kText_globals_navigate);
                exe::NativeString_Assign(advance(&string, 28), kText_globals_change);
                exe::NativeString_Assign(advance(&string, 36), kText_globals_continue);
                auto* mainMenuCommandBar3 = g_E1930C.get();
                exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar3, -94, advance(&string, 36), 0, -81, advance(&string, 28), 1, -77, advance(&string, 16), 1, -89, advance(&string, 8), 1, -93, &string, 2);
                advance(&string, 36)->destroy();
                advance(&string, 28)->destroy();
                advance(&string, 16)->destroy();
            }
            advance(&string, 8)->destroy();
            string.destroy();
        } while (false);
        if (self->view != 7) exe::TacticalLibraryScreen_UpdateTutorialMovie(self, x1);
        if (self->view == 8) {
            auto* frontEnd = g_E188A8.get();
            const s32 value11 = at<s32>(pointer<u8>(at<s32>(frontEnd, frontEnd->field_18EC * 4 + 6348)), 40);
            const s32 value12 = value11 != 0 ? frontEnd->field_730 : frontEnd->field_734;
            callVirtual(self->field_5A0.get(), 33, {0});
            callVirtual(self->field_5A4.get(), 33, {0});
            callVirtual(self->field_5A8.get(), 33, {0});
            Object_25* child_5A0{};
            if (callVirtual<bool>(self->field_508.get(), 14) && self->field_438 > 1.0) {
                auto* previousEntry = exe::TacticalLibraryView_PreviousEntry(&self->field_434);
                if (value12 == previousEntry->field_48) {
                    child_5A0 = self->field_5A0.get();
                    callVirtual(child_5A0, 33, {1});
                    return;
                }
            }
            if (callVirtual<bool>(self->field_50C.get(), 14)) {
                auto* result9 = exe::function_4FA960(&self->field_434);
                if (value12 == result9->field_48) {
                    child_5A0 = self->field_5A4.get();
                    callVirtual(child_5A0, 33, {1});
                    return;
                }
            }
            if (callVirtual<bool>(self->field_510.get(), 14)) {
                auto* nextEntry = exe::TacticalLibraryView_NextEntry(&self->field_434);
                if (value12 == nextEntry->field_48) {
                    child_5A0 = self->field_5A8.get();
                    callVirtual(child_5A0, 33, {1});
                }
            }
        }
    }
}

// ---- functions whose arguments come in registers
void enter_5162B0(Cpu& c) { enterPrivate(c, 1, [&] { return TacticalLibraryScreen_Update(incoming<TacticalLibraryScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_Update), "auto_menu", "TacticalLibraryScreen_Update", enter_5162B0},
};
const bool installed = install(rows);
}  // namespace
}
