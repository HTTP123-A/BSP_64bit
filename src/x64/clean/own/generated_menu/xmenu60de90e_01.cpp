// xmenu60de90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu60de90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu60de90e {
namespace {
// 60DE90
void HudScoringScreen_OnWidgetActivated(HudScoringScreen* self, Object_2* object) {
    if (callVirtual<s32>(object, 23) == 3) {
        callVirtual(object, 19, {1.0f});
        auto* child_F0 = object->field_F0.get();
        if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E196A8);
        if (*child_F0 == 163) {
            exe::HudScoringScreen_Close(advance(self, -12));
        }
        else {
            auto* child_F02 = object->field_F0.get();
            if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E196A8);
            if (*child_F02 == 165) {
                auto* result = callVirtual<Object_3*>(exe::STL_inst(self->listbox18), 10);
                s32 value_4 = result->field_4;
                if (value_4 == 0) value_4 = game::exe::var::data::data_E196A4;
                const s32 result2 = exe::function_BF8417(value_4);
                if (g_E188A8->items_18CC[result2]->field_9 == 0 && exe::XenonSystemManager_IsSignedIntoLive(g_F8ABE8) && !callVirtual<bool>(g_F8A2FC.get(), 103)) {
                    auto* child_18CC = g_E188A8->items_18CC[result2].get();
                    const s32 value_80 = child_18CC->field_80;
                    const s32 value_84 = child_18CC->field_84;
                    exe::function_A4D440(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), value_80, value_84);
                }
            }
        }
    }
    else if (callVirtual<s32>(object, 23) == 2) exe::GuiListbox_SelectIndex(self->listbox18, object->field_D8);
}

// 60E0E0
// to polish: 33 places without a name
void HudScoringScreen_OnListboxSelectionChanged(HudScoringScreen* self, u32, GuiText* host) {
    auto* guiText_10 = self->guiText_10.get();
    if (host != guiText_10) return;
    auto* result = callVirtual<Object_10*>(exe::STL_inst(guiText_10), 10);
    s32 value_4 = result->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_E196A4;
    const s32 result2 = exe::function_BF8417(value_4);
    struct { String part; u8 rest[76]; } string_{};
    String& string = string_.part;
    s32 value{};
    char* p{};
    char* singleton{};
    if (g_E188A8->items_18CC[result2]->field_9 == 0) {
        auto* xenonSystemManager = g_F8ABE8.get();
        if (exe::XenonSystemManager_HasSelectedUser(xenonSystemManager) && exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) == 2 && !callVirtual<bool>(g_F8A2FC.get(), 103)) {
            exe::NativeString_Assign(advance(&string, 32), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 24), kText_globals_back);
            exe::NativeString_Assign(advance(&string, 16), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(&string, kText_globals_showgamercard);
            auto* mainMenuCommandBar = g_E1930C.get();
            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -91, &string, 1, 0, advance(&string, 8), 1, 0, advance(&string, 16), 1, -93, advance(&string, 24), 2, 0, advance(&string, 32), 1);
            string.destroy();
            advance(&string, 8)->destroy();
            advance(&string, 16)->destroy();
            advance(&string, 24)->destroy();
            p = pointer<char>(at<s32>(&string, 36));
            if (p) {
                value = at<s32>(&string, 32);
                singleton = exe::SizedStoragePool_GetSingleton(p);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, value + 1, 1);
            }
            return;
        }
    }
    exe::NativeString_Assign(advance(&string, 72), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(advance(&string, 64), kText_globals_back);
    exe::NativeString_Assign(advance(&string, 56), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(advance(&string, 48), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(advance(&string, 40), s32(game::exe::var::strings::empty));
    auto* mainMenuCommandBar2 = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, 0, advance(&string, 40), 1, 0, advance(&string, 48), 1, 0, advance(&string, 56), 1, -93, advance(&string, 64), 2, 0, advance(&string, 72), 1);
    advance(&string, 40)->destroy();
    advance(&string, 48)->destroy();
    advance(&string, 56)->destroy();
    advance(&string, 64)->destroy();
    p = pointer<char>(at<s32>(&string, 76));
    if (p) {
        value = at<s32>(&string, 72);
        singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, value + 1, 1);
    }
}

// 60E440
// to polish: 40 places without a name, long
void HudScoringScreen_Update(HudScoringScreen* self, u32) {
    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74) || exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
        exe::HudScoringScreen_Close(self);
    }
    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 79)) {
        auto* result = callVirtual<Object_14*>(exe::STL_inst(self->guiText_18), 10);
        s32 value_4 = result->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_E196A4;
        const s32 result2 = exe::function_BF8417(value_4);
        if (g_E188A8->items_18CC[result2]->field_9 != 0) return;
        auto* xenonSystemManager = g_F8ABE8.get();
        if (!exe::XenonSystemManager_HasSelectedUser(xenonSystemManager) || exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) != 2 || callVirtual<bool>(g_F8A2FC.get(), 103)) {
            return;
        }
        auto* child_18CC = g_E188A8->items_18CC[result2].get();
        const s32 value_80 = child_18CC->field_80;
        const s32 value_84 = child_18CC->field_84;
        exe::function_A4D440(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), value_80, value_84);
    }
    String string2{};
    string2.length = 0;
    String string{};
    string.length = 0;
    u32 value = 0u;
    s32 value2 = 0;
    String string3{};
    String string4{};
    String string5{};
    struct { String part; u8 rest[4]; } string6_{};
    String& string6 = string6_.part;
    for (;;) {
        auto* child_30 = self->field_30.get();
        if (!child_30) break;
        const u32 value3 = (self->field_34 - s32(addressOf(child_30))) / 36;
        if (value >= value3) break;
        checked::checkIndex<36>(advance(self, 44), value);
        if (at<s32>(pointer<u8>(at<s32>(self->field_30, value2 + 28)), 32) != -1) {
            const s32 value4 = g_E188A8->field_21A0 + 4;
            checked::checkIndex<36>(advance(self, 44), value);
            Object_17* object = pointer<Object_17>(at<s32>(pointer<u8>(at<s32>(self->field_30, value2 + 28)), 32) * 644 + value4);
            string3.construct(pointer<char>(kText_Player_point_Text));
            auto* fromInt = exe::NativeString_FromInt(&string6, object->field_1E0);
            checked::checkIndex<36>(advance(self, 44), value);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(at<s32>(self->field_30, value2 + 32), &string3, 1), value, fromInt, 1);
            string6.destroy();
            string3.destroy();
            string.length += object->field_1E0;
            checked::checkIndex<36>(advance(self, 44), value);
            if (!exe::PlayerRecord_IsTalking(at<s32>(self->field_30, value2 + 28))) {
                exe::NativeString_Assign(&string4, kText_mic_Icon);
                checked::checkIndex<36>(advance(self, 44), value);
                callVirtual(exe::GuiWidget_FindChildByName(at<s32>(self->field_30, value2 + 32), &string4, 1), 13 /* SetVisible */, {0});
                auto* characters = string4.characters.get();
                if (characters) {
                    char* p = pointer<char>(string4.length + 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(p);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
                    value2 += 36;
                    ++value;
                    continue;
                }
            }
            else {
                exe::NativeString_Assign(&string5, kText_mic_Icon);
                checked::checkIndex<36>(advance(self, 44), value);
                auto* childByName = exe::GuiWidget_FindChildByName(at<s32>(self->field_30, value2 + 32), &string5, 1);
                checked::checkIndex<36>(advance(self, 44), value);
                auto* frontEnd = g_E188A8.get();
                PlayerRecord* playerRecord = pointer<PlayerRecord>(at<s32>(self->field_30, value2 + 28));
                const s32 value_802 = playerRecord->field_80;
                auto* object2 = frontEnd->items_18CC[s32(frontEnd->items_18CC[8].address)].get();
                const s32 value_842 = playerRecord->field_84;
                const s32 value_843 = object2->field_84;
                at<s32>(&string6, 8) = object2->field_80;
                auto* voiceMuteTable = &frontEnd->field_2080;
                s32* p2 = pointer<s32>(childByName->table + 52);
                const bool isMutedOneWay = exe::VoiceMuteTable_IsMutedOneWay(voiceMuteTable, at<s32>(&string6, 8), value_843, value_802, value_842);
                call(u32(*p2), childByName, {(addressOf(voiceMuteTable) & 0xFFFFFF00u) | !isMutedOneWay});
                string5.destroy();
            }
        }
        value2 += 36;
        ++value;
    }
    u32 value5 = 0u;
    s32 value6 = 0;
    for (;;) {
        auto* child_20 = self->field_20.get();
        if (!child_20) break;
        const u32 value7 = (self->field_24 - s32(addressOf(child_20))) / 36;
        if (value5 >= value7) break;
        checked::checkIndex<36>(advance(self, 28), value5);
        if (at<s32>(pointer<u8>(at<s32>(self->field_20, value6 + 28)), 32) != -1) {
            const s32 value8 = g_E188A8->field_21A0 + 4;
            checked::checkIndex<36>(advance(self, 28), value5);
            Object_20* object3 = pointer<Object_20>(at<s32>(pointer<u8>(at<s32>(self->field_20, value6 + 28)), 32) * 644 + value8);
            string3.construct(pointer<char>(kText_Player_point_Text));
            auto* fromInt2 = exe::NativeString_FromInt(&string6, object3->field_1E0);
            checked::checkIndex<36>(advance(self, 28), value5);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(at<s32>(self->field_20, value6 + 32), &string3, 1), value5, fromInt2, 1);
            string6.destroy();
            string3.destroy();
            string2.length += object3->field_1E0;
            checked::checkIndex<36>(advance(self, 28), value5);
            if (!exe::PlayerRecord_IsTalking(at<s32>(self->field_20, value6 + 28))) {
                string5.construct(pointer<char>(kText_mic_Icon));
                checked::checkIndex<36>(advance(self, 28), value5);
                callVirtual(exe::GuiWidget_FindChildByName(at<s32>(self->field_20, value6 + 32), &string5, 1), 13 /* SetVisible */, {0});
                auto* characters2 = string5.characters.get();
                if (characters2) {
                    char* p3 = pointer<char>(string5.length + 1);
                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(p3);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p3, 1);
                    value6 += 36;
                    ++value5;
                    continue;
                }
            }
            else {
                string4.construct(pointer<char>(kText_mic_Icon));
                checked::checkIndex<36>(advance(self, 28), value5);
                auto* childByName2 = exe::GuiWidget_FindChildByName(at<s32>(self->field_20, value6 + 32), &string4, 1);
                checked::checkIndex<36>(advance(self, 28), value5);
                auto* frontEnd2 = g_E188A8.get();
                PlayerRecord* playerRecord2 = pointer<PlayerRecord>(at<s32>(self->field_20, value6 + 28));
                const s32 value_803 = playerRecord2->field_80;
                auto* object4 = frontEnd2->items_18CC[s32(frontEnd2->items_18CC[8].address)].get();
                const s32 value_844 = playerRecord2->field_84;
                const s32 value_845 = object4->field_84;
                at<s32>(&string6, 8) = object4->field_80;
                auto* voiceMuteTable2 = &frontEnd2->field_2080;
                s32* p4 = pointer<s32>(childByName2->table + 52);
                const bool isMutedOneWay2 = exe::VoiceMuteTable_IsMutedOneWay(voiceMuteTable2, at<s32>(&string6, 8), value_845, value_803, value_844);
                call(u32(*p4), childByName2, {(addressOf(voiceMuteTable2) & 0xFFFFFF00u) | !isMutedOneWay2});
                string4.destroy();
            }
        }
        value6 += 36;
        ++value5;
    }
    if (self->guiWidget_40) {
        string5.construct(pointer<char>(kText_USN_Icon));
        callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string5, 1), 34, {1, 0, 1.0f});
        string5.destroy();
        exe::NativeString_FromInt(&string4, string.length);
        string5.construct(pointer<char>(kText_USN_point_Text));
        exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->guiWidget_40, &string5, 1), 9, &string4, 1);
        string5.destroy();
        string4.destroy();
    }
    if (!self->guiWidget_3C) return;
    string5.construct(pointer<char>(kText_USN_Icon));
    callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_3C, &string5, 1), 34, {0, 0, 1.0f});
    string5.destroy();
    exe::NativeString_FromInt(&string, string2.length);
    string2.construct(pointer<char>(kText_USN_point_Text));
    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->guiWidget_3C, &string2, 1), 12, &string, 1);
    string2.destroy();
    string.destroy();
}

// 60F020
// to polish: 6 places without a name
HudScoreRow* HudScoreRow_CopyConstruct(HudScoreRow* self, String* string) {
    self->name = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = &self->shownName;
    auto* string3 = advance(string, 8);
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string3);
    self->score = at<s32>(string, 16);
    self->valid = at<u8>(string, 20);
    self->slot = at<s32>(string, 24);
    self->player = at<s32>(string, 28);
    self->rowWidget = at<s32>(string, 32);
    return self;
}

// 60F210
void HudScoringScreen_LoadLayout(HudScoringScreen* self, s32 extra) {
    String string{};
    string.construct(pointer<char>(kText_GUI_scoring));
    self->page.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_Header_Group));
    self->guiText_10.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    callVirtual(self->guiText_10.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_Main_Listbox));
    self->guiText_18.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    exe::GuiListbox_SetListener(self->guiText_18, &self->rowTemplate14);
    exe::GuiListbox_SetInputFilter(self->guiText_18, kFunction_HudScoringScreen_ListboxInputFilter);
    string.construct(pointer<char>(kText_Player_Group));
    self->guiWidget_14.address = addressOf(exe::GuiWidget_CloneSubtree(exe::GuiWidget_FindChildByName(self->guiText_18, &string, 1), 0));
    string.destroy();
    exe::GuiWidget_SetListenerFields(self->guiWidget_14, &self->listbox18, 0);
    self->guiWidget_14->handlesInput = 1;
    callVirtual(self->guiWidget_14.get(), 13 /* SetVisible */, {0});
    String string2{};
    string2.construct(pointer<char>(kText_Connection_Group));
    exe::HudScoringScreen_HidePingIcons(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string2, 1));
    string2.destroy();
}

// 60F640
void function_60F640() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 6113A0
// to polish: 12 places without a name
void HudPowerupCarousel_AnimateScroll(HudPowerupCarousel* self, float x1) {
    if (self->field_3F != 0) {
        const float x = self->field_40 - x1 * 4.0f;
        self->field_40 = x;
        if (0.0f > x) self->field_40 = 0.0f;
        auto* object_27 = g_E198C4.get();
        auto* child_21C = object_27->field_C0->field_21C.get();
        auto* child_BC = object_27->field_BC.get();
        float x2{};
        Object_29* child_34{};
        if (self->field_3C == 0) {
            const float x3 = child_BC->field_2A4 - child_BC->field_2A8 * self->field_40;
            callVirtual(child_21C, 17, {x3});
            auto* object_273 = g_E198C4.get();
            auto* child_BC2 = object_273->field_BC.get();
            const float x4 = child_BC2->field_2A8 * self->field_40 - child_BC2->field_2A4;
            callVirtual(object_273->field_C0->field_220.get(), 17, {x4});
            exe::HudRadialIcon_SetLargeIconAlpha(g_E198C4->field_C0->field_21C, self->field_40);
            auto* object_272 = g_E198C4.get();
            auto* child_BC3 = object_272->field_BC.get();
            float x5 = (self->field_40 + 1.0f) * child_BC3->field_2A8;
            s32 value = 72;
            do {
                callVirtual(pointer<void>(at<s32>(object_272->field_C0, value + -32)), 17, {child_BC3->field_2A4 - x5});
                auto* object_274 = g_E198C4.get();
                callVirtual(pointer<void>(at<s32>(object_274->field_C0, value)), 17, {x5 - object_274->field_BC->field_2A4});
                object_272 = g_E198C4.get();
                child_BC3 = object_272->field_BC.get();
                value += 4;
                x5 = child_BC3->field_2A8 + x5;
            } while (value < 88);
            child_34 = object_272->field_C0->field_34.get();
            x2 = 1.0f - self->field_40;
        }
        else {
            const float x_2A8 = child_BC->field_2A8;
            const float x6 = child_BC->field_2A4 - (4.0f * x_2A8 + (1.0f - self->field_40) * x_2A8);
            callVirtual(child_21C, 17, {x6});
            auto* object_275 = g_E198C4.get();
            auto* child_BC4 = object_275->field_BC.get();
            const float x_2A82 = child_BC4->field_2A8;
            const float x7 = (1.0f - self->field_40) * x_2A82 + x_2A82 * 4.0f - child_BC4->field_2A4;
            callVirtual(object_275->field_C0->field_220.get(), 17, {x7});
            exe::HudRadialIcon_SetLargeIconAlpha(g_E198C4->field_C0->field_21C, self->field_40);
            auto* object_276 = g_E198C4.get();
            auto* child_BC5 = object_276->field_BC.get();
            float x8 = (1.0f - self->field_40) * child_BC5->field_2A8;
            s32 value2 = 72;
            do {
                callVirtual(pointer<void>(at<s32>(object_276->field_C0, value2 + -32)), 17, {child_BC5->field_2A4 - x8});
                auto* object_277 = g_E198C4.get();
                callVirtual(pointer<void>(at<s32>(object_277->field_C0, value2)), 17, {x8 - object_277->field_BC->field_2A4});
                object_276 = g_E198C4.get();
                child_BC5 = object_276->field_BC.get();
                value2 += 4;
                x8 = child_BC5->field_2A8 + x8;
            } while (value2 < 88);
            child_34 = object_276->field_C0->field_28.get();
            x2 = 1.0f - self->field_40;
        }
        exe::HudRadialIcon_SetLargeIconAlpha(child_34, x2);
        if (self->field_40 == 0.0f) {
            auto* child_21C2 = g_E198C4->field_C0->field_21C.get();
            if (child_21C2) callVirtual(child_21C2, 1, {1});
            self->field_3F = 0;
            callVirtual(g_E198C4->field_BC->field_100.get(), 13, {1});
            callVirtual(g_E198C4->field_BC->field_104.get(), 13, {1});
        }
    }
}

// 611770
void HudPowerupManagerScreen_TickSlide(HudPowerupManagerScreen* self, float x1) {
    const float x_1FC = self->field_1FC;
    if (x_1FC != 0.0f) {
        const float x = x_1FC - x1 * 4.0f;
        self->field_1FC = x;
        if (0.0f > x) self->field_1FC = 0.0f;
        auto* child_210 = self->field_210.get();
        float x2{};
        Object_29* section{};
        if (self->field_1F8 == 0) {
            auto* child_BC = g_E198C4->field_BC.get();
            const float x3 = (5.0f - self->field_1FC) * child_BC->field_2A8 + child_BC->field_2A4;
            callVirtual(child_210, 17, {x3});
            auto* child_BC2 = g_E198C4->field_BC.get();
            const float x4 = -child_BC2->field_2A4 - (5.0f - self->field_1FC) * child_BC2->field_2A8;
            callVirtual(self->field_214.get(), 17, {x4});
            exe::HudRadialIcon_SetLargeIconAlpha(self->field_210, self->field_1FC);
            auto* child_BC3 = g_E198C4->field_BC.get();
            auto* object = &self->icon;
            float x5 = (1.0f - self->field_1FC) * child_BC3->field_2A8;
            s32 value = 4;
            for (;;) {
                callVirtual(pointer<void>(at<s32>(object, -16)), 17, {child_BC3->field_2A4 + x5});
                callVirtual(object->field_0.get(), 17, {-g_E198C4->field_BC->field_2A4 - x5});
                child_BC3 = g_E198C4->field_BC.get();
                object = advance(object, 4);
                const s32 value2 = value - 1;
                x5 = child_BC3->field_2A8 + x5;
                if (value == 1) break;
                value = value2;
            }
            section = self->section.get();
            x2 = 1.0f - self->field_1FC;
        }
        else {
            auto* child_BC4 = g_E198C4->field_BC.get();
            const float x6 = child_BC4->field_2A8 * self->field_1FC + child_BC4->field_2A4;
            callVirtual(child_210, 17, {x6});
            auto* child_BC5 = g_E198C4->field_BC.get();
            const float x7 = -child_BC5->field_2A4 - child_BC5->field_2A8 * self->field_1FC;
            callVirtual(self->field_214.get(), 17, {x7});
            exe::HudRadialIcon_SetLargeIconAlpha(self->field_210, self->field_1FC);
            auto* child_BC6 = g_E198C4->field_BC.get();
            auto* object2 = &self->icon;
            float x8 = (self->field_1FC + 1.0f) * child_BC6->field_2A8;
            s32 value3 = 4;
            for (;;) {
                callVirtual(pointer<void>(at<s32>(object2, -16)), 17, {child_BC6->field_2A4 + x8});
                callVirtual(object2->field_0.get(), 17, {-g_E198C4->field_BC->field_2A4 - x8});
                child_BC6 = g_E198C4->field_BC.get();
                object2 = advance(object2, 4);
                const s32 value4 = value3 - 1;
                x8 = child_BC6->field_2A8 + x8;
                if (value3 == 1) break;
                value3 = value4;
            }
            section = self->field_64.get();
            x2 = 1.0f - self->field_1FC;
        }
        exe::HudRadialIcon_SetLargeIconAlpha(section, x2);
        if (self->field_1FC == 0.0f) {
            auto* child_2102 = self->field_210.get();
            if (child_2102) callVirtual(child_2102, 1, {1});
            self->secondFilled = 0;
            callVirtual(self->field_A0.get(), 13, {1});
            callVirtual(self->field_A4.get(), 13, {1});
        }
    }
}

// 611AE0
// to polish: 2 places without a name
void HudPowerupManagerScreen_TickResetFade(HudPowerupManagerScreen* self, float x1) {
    const float x = self->field_208 - (x1 + x1);
    self->field_208 = x;
    if (0.0f > x) {
        self->field_208 = 0.0f;
        self->field_20C = 0;
    }
    auto* object = &self->ownSection;
    if (self->field_208 > 0.5f) {
        s32 value = 4;
        for (;;) {
            const float x_208 = self->field_208;
            exe::GuiWidget_SetAlphaRecursive(at<s32>(object, -16), x_208 + x_208 - 1.0f);
            const float x_2082 = self->field_208;
            callVirtual(object->field_0.get(), 19, {(x_2082 + x_2082 - 1.0f) * 0.5f});
            object = advance(object, 4);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
    else {
        s32 value3 = 4;
        for (;;) {
            const float x_2083 = self->field_208;
            exe::GuiWidget_SetAlphaRecursive(at<s32>(object, -16), 1.0f - (x_2083 + x_2083));
            const float x_2084 = self->field_208;
            callVirtual(object->field_0.get(), 19, {(1.0f - (x_2084 + x_2084)) * 0.5f});
            object = advance(object, 4);
            const s32 value4 = value3 - 1;
            if (value3 == 1) break;
            value3 = value4;
        }
    }
}

// 612970
BSP* identity(BSP* self, u32) {
    return self;
}

// 612B70
void HudPowerupManagerScreen_TickLabelFade(HudPowerupManagerScreen* self, float x1) {
    if (self->field_22C == 0) return;
    const float x = x1 * 8.0f + self->field_230;
    self->field_230 = x;
    struct { Object_35 part; u8 rest[36]; } local_{};
    Object_35& local = local_.part;
    if (x >= 1.0f) {
        self->field_22C = 0;
        self->field_230 = 1.0f;
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_D4, &local.field_C);
        const float z = resolvedPosition->z;
        auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(self->guiWidget_D4, advance(&local, 24));
        const float y = resolvedPosition2->y;
        auto* resolvedPosition3 = exe::GuiWidget_GetResolvedPosition(self->guiWidget_E4, advance(&local, 36));
        const float x2 = resolvedPosition3->x;
        const float x3 = self->field_254 * 0.5f;
        auto* guiWidget_D4 = self->guiWidget_D4.get();
        local.field_4 = y;
        local.field_8 = z;
        local.field_0 = x2 - x3;
        exe::GuiWidget_SetResolvedPosition(guiWidget_D4, &local);
        callVirtual(self->guiWidget_D4.get(), 13 /* SetVisible */, {1});
    }
    const float x4 = self->guiWidget_D4->field_114 / 9.6e+02f;
    if (x4 >= self->field_254) {
        self->field_254 = x4;
        callVirtual(g_E198C4->field_C0->field_D4.get(), 13, {0});
        auto* size = exe::GuiWidget_GetSize(self->guiWidget_EC);
        self->field_238 = size->field_4;
        local.field_0 = self->field_254 + 0.013f;
        self->field_234 = local.field_0;
    }
    exe::GuiWidget_GetResolvedPosition(self->guiWidget_EC, advance(&local, 48));
    const float x5 = self->field_234 * self->field_230;
    auto* guiWidget_EC = self->guiWidget_EC.get();
    local.field_4 = self->field_238;
    local.field_0 = x5;
    callVirtual(guiWidget_EC, 22 /* SetSize */, {&local});
    const float x_248 = self->field_248;
    auto* guiWidget_EC2 = self->guiWidget_EC.get();
    local.field_0 = self->field_250;
    const float x_24C = self->field_24C;
    auto* size2 = exe::GuiWidget_GetSize(guiWidget_EC2);
    const float x6 = size2->field_0 + x_248;
    auto* guiWidget_E4 = self->guiWidget_E4.get();
    local.field_10 = x_24C;
    local.field_C = x6;
    local.field_14 = local.field_0;
    exe::GuiWidget_SetResolvedPosition(guiWidget_E4, &local.field_C);
    exe::GuiWidget_SetAlphaRecursive(self->page, self->field_230);
}

// ---- functions whose arguments come in registers
void enter_60F210(Cpu& c) { enterPrivate(c, 0, [&] { return HudScoringScreen_LoadLayout(incoming<HudScoringScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudScoringScreen_OnWidgetActivated), "auto_menu", "HudScoringScreen_OnWidgetActivated", GAME_MEMBER(HudScoringScreen_OnWidgetActivated)},
    {EXE_ROW(fn::menu::HudScoringScreen_OnListboxSelectionChanged), "auto_menu", "HudScoringScreen_OnListboxSelectionChanged", GAME_MEMBER(HudScoringScreen_OnListboxSelectionChanged)},
    {EXE_ROW(fn::menu::HudScoringScreen_Update), "auto_menu", "HudScoringScreen_Update", GAME_MEMBER(HudScoringScreen_Update)},
    {EXE_ROW(fn::menu::HudScoreRow_CopyConstruct), "auto_menu", "HudScoreRow_CopyConstruct", GAME_MEMBER(HudScoreRow_CopyConstruct)},
    {s32(game::exe::fn::hud::BSP_HudScoringScreen_LoadLayout), "auto_menu", "HudScoringScreen_LoadLayout", enter_60F210},
    {EXE_ROW(fn::menu::function_60F640), "auto_menu", "function_60F640", GAME_STDCALL(function_60F640)},
    {EXE_ROW(fn::models::BSP_HudPowerupCarousel_AnimateScroll), "auto_menu", "HudPowerupCarousel_AnimateScroll", GAME_MEMBER(HudPowerupCarousel_AnimateScroll)},
    {EXE_ROW(fn::hud::BSP_HudPowerupManagerScreen_TickSlide), "auto_menu", "HudPowerupManagerScreen_TickSlide", GAME_MEMBER(HudPowerupManagerScreen_TickSlide)},
    {EXE_ROW(fn::hud::BSP_HudPowerupManagerScreen_TickResetFade), "auto_menu", "HudPowerupManagerScreen_TickResetFade", GAME_MEMBER(HudPowerupManagerScreen_TickResetFade)},
    {EXE_ROW(fn::menu::identity), "auto_menu", "identity", GAME_MEMBER(identity)},
    {EXE_ROW(fn::hud::BSP_HudPowerupManagerScreen_TickLabelFade), "auto_menu", "HudPowerupManagerScreen_TickLabelFade", GAME_MEMBER(HudPowerupManagerScreen_TickLabelFade)},
};
extern "C" const x32::Fn k3a_006113A0 = GAME_MEMBER(HudPowerupCarousel_AnimateScroll); extern "C" void k3_006113A0(x32::Cpu& c) { k3a_006113A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00611770 = GAME_MEMBER(HudPowerupManagerScreen_TickSlide); extern "C" void k3_00611770(x32::Cpu& c) { k3a_00611770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00611AE0 = GAME_MEMBER(HudPowerupManagerScreen_TickResetFade); extern "C" void k3_00611AE0(x32::Cpu& c) { k3a_00611AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00612B70 = GAME_MEMBER(HudPowerupManagerScreen_TickLabelFade); extern "C" void k3_00612B70(x32::Cpu& c) { k3a_00612B70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
