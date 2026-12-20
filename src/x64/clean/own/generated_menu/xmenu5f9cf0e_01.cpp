// xmenu5f9cf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5f9cf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5f9cf0e {
namespace {
// 5F9CF0
Object_1* HudOrder_ResolveReturnToBase(Object_1* object) {
    auto* plane = g_E188D8.get();
    if (plane && callVirtual<bool>(plane, 23, {24})) {
        exe::Plane_ResolveReturnToBase(plane, object);
        return object;
    }
    object->field_0 = 0;
    object->field_C = g_F87574;
    object->field_10 = g_F87578;
    object->field_14 = g_F8757C;
    object->field_4 = 0;
    object->field_8 = 0;
    part<u8>(object->field_4, 0) = 0;
    object->field_6 = 0;
    object->field_18 = 0.0f;
    return object;
}

// 5F9DD0
void HudOrderScreen_Update(HudOrderScreen* self, float x1) {
    if (self->field_82 == 0 || g_E198C4->field_5C->field_4 != 0) return;
    struct { Object_4 part; u8 rest[12]; } local_{};
    Object_4& local = local_.part;
    callVirtual(self->page.get(), 21 /* GetCurrentColor */, {&local});
    if (self->field_88 == 0) {
        if (1.0f > self->field_70) self->field_70 = 1.0f;
        x1 *= 2.0f;
    }
    const float x = self->field_70 + x1;
    self->field_70 = x;
    if (x > 0.5f) local.field_C -= 2.0f * x1;
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    exe::InputManager_GetSingleton(0);
    if (0.0f >= local.field_C) {
        exe::HudOrderScreen_Close(self);
        local.field_C = 1.0f;
    }
    exe::function_AA85B0(self->page, &local);
    float x2{};
    if (self->field_80 == 0) {
        x2 = self->field_7C - x1 * 7.0f;
    }
    else {
        x2 = x1 * 7.0f + self->field_7C;
    }
    self->field_7C = x2;
    const float x_7C = self->field_7C;
    if (x_7C > 0.99f) self->field_80 = 0;
    if (0.01f > x_7C) self->field_80 = 1;
    if (self->field_88 == 0) {
        self->field_7C = 0.5f;
        self->field_80 = 1;
    }
    auto* result = callVirtual<Object_7*>(self->pages.get(), 21, {&local.field_10});
    const float x_7C2 = self->field_7C;
    local.field_0 = result->field_0;
    local.field_4 = result->field_4;
    local.field_8 = result->field_8;
    auto* pages = self->pages.get();
    local.field_C = floatOf(result->field_C);
    local.field_C = x_7C2;
    callVirtual(pages, 20, {&local});
    callVirtual(self->field_48.get(), 20, {&local});
    callVirtual(self->field_4C.get(), 20, {&local});
    callVirtual(self->field_50.get(), 20, {&local});
    callVirtual(self->field_54.get(), 20, {&local});
}

// 5FA0F0
void HudOrderScreen_BindLayout(HudOrderScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_ship_plane_agressive_Icon));
    self->field_C.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_plane_defensive_Icon));
    self->field_10.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_plane_formation_Icon));
    self->field_14.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_formation_Icon));
    self->field_18.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_plane_move_Icon));
    self->field_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_plane_attack_Icon));
    self->field_20.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_attack_Icon));
    self->field_24.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_sell_Icon));
    self->field_28.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_ship_leave_form_Icon));
    self->field_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_plane_retreat_Icon));
    self->field_30.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_plane_landing_Icon));
    self->field_34.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_glass_Icon));
    self->field_3C.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_frame_Icon));
    self->field_40.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_cancel_Icon));
    self->field_38.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_west_Icon));
    self->pages.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_east_Icon));
    self->field_48.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_north_Icon));
    self->field_4C.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_south_Icon));
    self->field_50.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_repair_hl_middle_Icon));
    self->field_54.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_info_Text));
    self->field_58.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string2, 1));
    string2.destroy();
}

// 5FA9F0
// to polish: 7 places without a name
void HudOrder_Regroup() {
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    exe::SessionMessage_ConstructBase(advance(&string, 8), 188);
    at<u16>(&string, 32) = 0;
    at<u8>(&string, 34) = 0;
    at<s32>(&string, 12) = 1;
    at<u8>(&string, 36) = 0;
    at<s32>(&string, 8) = kTable_HudOrder;
    at<u8>(&string, 40) = 0;
    exe::Session_RouteMessage(g_E188D8, advance(&string, 8), 0, 0);
    string.construct(pointer<char>(kText_regroup));
    exe::WarningManager_ReportConfirm(g_F8A0C4, g_E188D8, &string);
    string.destroy();
}

// 5FAAE0
// to polish: 16 places without a name
void HudOrder_Attack() {
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    if (!callVirtual<bool>(g_E188D8.get(), 23, {6})) {
        if (callVirtual<bool>(g_E188D8.get(), 23, {24})) {
            exe::SessionMessage_ConstructBase(advance(&string, 8), 188);
            at<u16>(&string, 32) = 0;
            at<u8>(&string, 34) = 0;
            at<s32>(&string, 12) = 1;
            at<u8>(&string, 36) = 0;
            at<s32>(&string, 8) = kTable_HudOrder;
            at<u8>(&string, 40) = 1;
            exe::Session_RouteMessage(g_E188D8, advance(&string, 8), 0, 0);
            exe::NativeString_Assign(&string, kText_attack);
            exe::WarningManager_ReportConfirm(g_F8A0C4, g_E188D8, &string);
            string.destroy();
        }
    }
    else {
        const s32 result = callVirtual<s32>(g_E188D8->shipOrders.get(), 11);
        if (result != 0) {
            exe::UnitInstance_SendRoleTransfer(g_E188D8, 2, 0);
            exe::SessionMessage_ConstructBase(advance(&string, 8), 87);
            at<u16>(&string, 32) = 0;
            at<u8>(&string, 34) = 0;
            at<s32>(&string, 12) = 1;
            at<u8>(&string, 36) = 0;
            at<s32>(&string, 8) = kTable_SessionMessage87;
            exe::Session_RouteMessage(g_E188D8, advance(&string, 8), 0, 0);
            const s32 fromEntity = exe::CommandTarget_FromEntity(advance(&string, 8), result, 0);
            exe::Entity_IssueCommand(g_E188D8, game::exe::var::attackMoveOrder, fromEntity, 1);
        }
    }
}

// 5FACB0
void HudOrder_LeaveUnit() {
    if (!g_E188D8) return;
    exe::HudLimboScreen_SetState(g_E198C4->hudLimboScreen_E8, 3);
    auto* frontEndManager = g_E198C4.get();
    if (frontEndManager->currentInterface == frontEndManager->requestedInterface && frontEndManager->currentArgument == frontEndManager->requestedArgument) {
        exe::FrontEndManager_PushInterfaceRequest(frontEndManager, 52, 0);
    }
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 81);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage81;
    exe::Session_RouteMessage(g_E188D8, &sessionMessage, 7, 0);
}

// 5FCF50
void function_5FCF50(Object_11* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4.get();
    if (child_4->field_13D != 0) {
        auto* child_8 = child_4->field_8.get();
        self->field_4.address = addressOf(child_8);
        checked::checkIterator(child_8->field_13D == 0);
        return;
    }
    auto* child_0 = child_4->field_0.get();
    if (child_0->field_13D == 0) {
        auto* child_82 = child_0->field_8.get();
        if (child_82->field_13D == 0) {
            for (;;) {
                auto* child_83 = child_82->field_8.get();
                if (child_83->field_13D != 0) break;
                child_82 = child_83;
            }
        }
        else {
            child_82 = child_0;
        }
        self->field_4.address = addressOf(child_82);
        return;
    }
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_13D == 0) {
        while (self->field_4.get() == child_42->field_0.get()) {
            self->field_4.address = addressOf(child_42);
            child_42 = child_42->field_4.get();
            if (child_42->field_13D != 0) break;
        }
    }
    checked::checkIterator(self->field_4->field_13D == 0);
    self->field_4.address = addressOf(child_42);
}

// 5FD220
Object_14* function_5FD220(Object_13* self, Object_14* outIterator, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_19 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_19 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_15 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_15 local2{};
    Object_15* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    outIterator->field_0.address = object->field_0.address;
    outIterator->field_4.address = addressOf(child_44);
    return outIterator;
}

// 5FD4B0
Object_18* function_5FD4B0(Object_17* self, Object_18* object, s32 arg2) {
    const s32 result = exe::function_5FD120(self, arg2);
    Object_19 local{};
    local.field_4 = result;
    checked::checkIterator(addressOf(self) != 0);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_19 local2{};
    Object_19* object2{};
    if (result != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, result + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->field_0.address = object2->field_0.address;
    object->field_4 = value_42;
    return object;
}

// 5FD650
Object_20* function_5FD650(Object_20* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    exe::function_BF7CD1(&self->field_54, 24, 8, kFunction_5FD420, kFunction_HintDefinitionRecord_Destruct);
    self->field_118 = 0;
    self->field_11C = 0;
    return self;
}

// 5FD790
// to polish: 2 places without a name
HintDefinition* HintDefinition_CopyConstruct(HintDefinition* self, String* string) {
    self->title = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = &self->type;
    auto* sessionMessage = as<SessionMessage>(advance(string, 8));
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*as<String>(sessionMessage));
    auto* string3 = &self->description;
    auto* string4 = advance(string, 16);
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    return self;
}

// 5FD890
// to polish: block left with break
void HudPauseScreen_ShowPage(HudPauseScreen* self, s32 secondPage, s32 multiplayer) {
    String string{};
    String string2{};
    s32 length2{};
    char* characters{};
    do {
        s32 value{};
        Object_24* widgets{};
        if (u8(multiplayer) == 0) {
            widgets = self->widgets.get();
            value = at<s32>(pointer<u8>(widgets->table), 52);
            if (u8(secondPage) == 0) {
                callVirtual(widgets, 13, {1});
                callVirtual(self->field_18.get(), 13, {0});
                exe::GuiListbox_ClearRows(self->cheatList);
                auto* child_0 = self->objectiveList.field_4->field_0.get();
                auto* object = &self->objectiveList;
                for (;;) {
                    auto* child_4 = object->field_4.get();
                    checked::checkIterator(addressOf(object) == addressOf(object));
                    if (child_0 == child_4) break;
                    checked::checkIterator(u32(addressOf(child_0)) != at<u32>(object, 4));
                    auto* child_8 = child_0->field_8.get();
                    if (child_8) callVirtual(child_8, 1, {1});
                    checked::checkIterator(u32(addressOf(child_0)) != at<u32>(object, 4));
                    child_0 = child_0->field_0.get();
                }
                auto* child_42 = object->field_4.get();
                auto* child_02 = child_42->field_0.get();
                child_42->field_0.address = addressOf(child_42);
                auto* child_43 = object->field_4.get();
                child_43->field_4.address = addressOf(child_43);
                object->field_8 = 0;
                if (child_02 != object->field_4.get()) {
                    for (;;) {
                        auto* child_03 = child_02->field_0.get();
                        exe::free(child_02);
                        if (child_03 == object->field_4.get()) break;
                        child_02 = child_03;
                    }
                }
                string.construct(pointer<char>(kText_ingame_paused));
                exe::FrontEndFrame_Select(0, 0, 0, &string);
                characters = string.characters.get();
                if (!characters) {
                    self->field_10 = 0;
                    return;
                }
                length2 = string.length;
                break;
            }
        }
        else {
            if (u8(secondPage) == 0) {
                callVirtual(g_E198C4->field_E4->field_10.get(), 13, {1});
                callVirtual(self->field_18.get(), 13, {0});
                exe::GuiListbox_ClearRows(self->cheatList);
                auto* child_04 = self->objectiveList.field_4->field_0.get();
                auto* object2 = &self->objectiveList;
                for (;;) {
                    auto* child_44 = object2->field_4.get();
                    checked::checkIterator(addressOf(object2) == addressOf(object2));
                    if (child_04 == child_44) break;
                    checked::checkIterator(u32(addressOf(child_04)) != at<u32>(object2, 4));
                    auto* child_82 = child_04->field_8.get();
                    if (child_82) callVirtual(child_82, 1, {1});
                    checked::checkIterator(u32(addressOf(child_04)) != at<u32>(object2, 4));
                    child_04 = child_04->field_0.get();
                }
                auto* child_45 = object2->field_4.get();
                auto* child_05 = child_45->field_0.get();
                child_45->field_0.address = addressOf(child_45);
                auto* child_46 = object2->field_4.get();
                child_46->field_4.address = addressOf(child_46);
                object2->field_8 = 0;
                if (child_05 != object2->field_4.get()) {
                    for (;;) {
                        auto* child_06 = child_05->field_0.get();
                        exe::free(child_05);
                        if (child_06 == object2->field_4.get()) break;
                        child_05 = child_06;
                    }
                }
                if (g_E198C4->field_E4->field_1C != 0) {
                    self->field_10 = 0;
                    return;
                }
                const s32 value2 = g_E188A8->field_218C != 0 ? kText_ingame_paused : kText_ingame_pause_multi_title;
                exe::NativeString_Assign(&string2, value2);
                exe::FrontEndFrame_Select(0, 0, 0, &string2);
                characters = string2.characters.get();
                if (!characters) {
                    self->field_10 = 0;
                    return;
                }
                length2 = string2.length;
                break;
            }
            widgets = g_E198C4->field_E4->field_10.get();
            value = at<s32>(pointer<u8>(widgets->table), 52);
        }
        call(u32(value), widgets, {0});
        callVirtual(self->field_18.get(), 13, {1});
        exe::FrontEndFrame_SelectDefault();
        callVirtual(self->cheatList.get(), 24 /* SetActive */, {1});
        exe::GuiListbox_SelectIndex(self->cheatList, 0);
        exe::GuiListbox_SetListener(self->cheatList, &self->widgetListenerVtable);
        callVirtual(self->cheatList.get(), 32 /* RefreshSelection */, {1});
        return;
    } while (false);
    auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    self->field_10 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudOrder_ResolveReturnToBase), "auto_menu", "HudOrder_ResolveReturnToBase", GAME_STDCALL(HudOrder_ResolveReturnToBase)},
    {EXE_ROW(fn::menu::HudOrderScreen_Update), "auto_menu", "HudOrderScreen_Update", GAME_MEMBER(HudOrderScreen_Update)},
    {EXE_ROW(fn::menu::HudOrderScreen_BindLayout), "auto_menu", "HudOrderScreen_BindLayout", GAME_MEMBER(HudOrderScreen_BindLayout)},
    {EXE_ROW(fn::hud::BSP_HudOrder_Regroup), "auto_menu", "HudOrder_Regroup", GAME_STDCALL(HudOrder_Regroup)},
    {EXE_ROW(fn::ai::BSP_HudOrder_Attack), "auto_menu", "HudOrder_Attack", GAME_STDCALL(HudOrder_Attack)},
    {EXE_ROW(fn::hud::BSP_HudOrder_LeaveUnit), "auto_menu", "HudOrder_LeaveUnit", GAME_STDCALL(HudOrder_LeaveUnit)},
    {EXE_ROW(fn::menu::fn_5FCF50), "auto_menu", "function_5FCF50", GAME_MEMBER(function_5FCF50)},
    {EXE_ROW(fn::menu::fn_5FD220), "auto_menu", "function_5FD220", GAME_MEMBER(function_5FD220)},
    {EXE_ROW(fn::menu::fn_5FD4B0), "auto_menu", "function_5FD4B0", GAME_MEMBER(function_5FD4B0)},
    {EXE_ROW(fn::menu::fn_5FD650), "auto_menu", "function_5FD650", GAME_MEMBER(function_5FD650)},
    {EXE_ROW(fn::app::BSP_HintDefinition_CopyConstruct), "auto_menu", "HintDefinition_CopyConstruct", GAME_MEMBER(HintDefinition_CopyConstruct)},
    {EXE_ROW(fn::hud::closeScreenD8), "auto_menu", "HudPauseScreen_ShowPage", GAME_MEMBER(HudPauseScreen_ShowPage)},
};
extern "C" const x32::Fn k3a_005F9CF0 = GAME_STDCALL(HudOrder_ResolveReturnToBase); extern "C" void k3_005F9CF0(x32::Cpu& c) { k3a_005F9CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FA9F0 = GAME_STDCALL(HudOrder_Regroup); extern "C" void k3_005FA9F0(x32::Cpu& c) { k3a_005FA9F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FAAE0 = GAME_STDCALL(HudOrder_Attack); extern "C" void k3_005FAAE0(x32::Cpu& c) { k3a_005FAAE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FACB0 = GAME_STDCALL(HudOrder_LeaveUnit); extern "C" void k3_005FACB0(x32::Cpu& c) { k3a_005FACB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FCF50 = GAME_MEMBER(function_5FCF50); extern "C" void k3_005FCF50(x32::Cpu& c) { k3a_005FCF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FD4B0 = GAME_MEMBER(function_5FD4B0); extern "C" void k3_005FD4B0(x32::Cpu& c) { k3a_005FD4B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FD650 = GAME_MEMBER(function_5FD650); extern "C" void k3_005FD650(x32::Cpu& c) { k3a_005FD650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FD890 = GAME_MEMBER(HudPauseScreen_ShowPage); extern "C" void k3_005FD890(x32::Cpu& c) { k3a_005FD890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FD220 = GAME_MEMBER(function_5FD220); extern "C" void k3_005FD220(x32::Cpu& c) { k3a_005FD220(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
