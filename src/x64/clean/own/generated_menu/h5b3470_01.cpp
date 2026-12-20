// by hand: fix_menu, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h5b3470_calls.h"

namespace game::h5b3470 {
namespace {
// 5B3470
// to polish: 20 places without a name, block left with break, long
void HudMapScreen_BuildPlayerList(HudMapScreen* self, s32 extra) {
    exe::SoundManager_PushPopSpeechDuck(g_F8BBD8, extra, 1);
    auto* object_6 = g_E188D8.get();
    if (object_6) {
        auto* object_7 = g_E198C4.get();
        if (object_7->hudPanel_58 && object_6->field_5E == 0 && object_6->field_5D == 0) {
            auto* object_8 = g_E188A8.get();
            const s32 value = pointer<u8>(at<s32>(object_8, object_8->field_18EC * 4 + 6348))[25];
            if (value == 0) exe::HudPanel_SetVisible3(object_7->hudPanel_58, 0);
        }
    }
    String string2{};
    string2.construct(pointer<char>(kText_All_Group));
    self->arrowLayer = exe::GuiWidget_FindChildByName(self->field_8C, &string2, 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_PlayerNameTemplate_Text));
    self->field_98 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_98), 13, {0});
    string2.construct(pointer<char>(kText_PlayerTalkingTemplate_Icon));
    self->field_9C = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_9C), 13, {0});
    string2.construct(pointer<char>(kText_radio_Icon));
    self->field_A0 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_A0), 13, {0});
    string2.construct(pointer<char>(kText_actunit_Icon));
    self->field_A4 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_A4), 13, {0});
    string2.construct(pointer<char>(kText_PupTemplate_Icon));
    self->field_A8 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_A8), 13, {0});
    string2.construct(pointer<char>(kText_unit_name_Text));
    self->field_C4 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_C4), 13, {0});
    string2.construct(pointer<char>(kText_WarningTemplate_Icon));
    self->field_B0 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_B0), 13, {0});
    string2.construct(pointer<char>(kText_HealthTemplate_Icon));
    self->field_B4 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_B4), 13, {0});
    string2.construct(pointer<char>(kText_JapCaptureTemplate_Icon));
    self->field_B8 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_B8), 13, {0});
    string2.construct(pointer<char>(kText_USCaptureTemplate_Icon));
    self->field_BC = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_BC), 13, {0});
    string2.construct(pointer<char>(kText_HealthTemplate2_Icon));
    self->field_C0 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_C0), 13, {0});
    string2.construct(pointer<char>(kText_distance_A_Icon));
    self->field_C8 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_C8), 13, {0});
    string2.construct(pointer<char>(kText_distance_B_Icon));
    self->field_CC = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_CC), 13, {0});
    string2.construct(pointer<char>(kText_map_corner_Icon));
    self->field_D0 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_D0), 13, {0});
    const s32 value_DC = self->field_DC;
    auto* object = &self->field_D4;
    checked::checkIteratorRange(object->node_4.address, value_DC);
    auto* node_4 = object->node_4.get();
    checked::checkIteratorRange(addressOf(node_4), self->field_DC);
    string2.length = addressOf(node_4);
    struct { String part; u8 rest[8]; } string3_{};
    String& string3 = string3_.part;
    exe::function_5A0AC0(object, &string3, object, string2.length, object, value_DC);
    exe::function_5A5A80(object, 11, 0);
    String string{};
    string.construct(pointer<char>(kText_popup_FrameBox));
    checked::checkIndex<4>(object, 0);
    auto* node_42 = object->node_4.get();
    at<s32>(node_42, 0) = exe::GuiWidget_FindChildByName(self->arrowLayer, &string, 1);
    string.destroy();
    checked::checkIndex<4>(object, 0);
    callVirtual(pointer<void>(at<s32>(object->node_4, 0)), 13, {0});
    string2.construct(pointer<char>(kText_select_Icon));
    self->field_E4 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_E4), 13, {0});
    string2.construct(pointer<char>(kText_target_Icon));
    self->field_E8 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_E8), 13, {0});
    string2.construct(pointer<char>(kText_mission_HL_Icon));
    self->field_EC = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_EC), 13, {0});
    string2.construct(pointer<char>(kText_filter_panel_Icon));
    self->field_100 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_100), 13, {0});
    string2.construct(pointer<char>(kText_filter_item_Icon));
    self->field_104 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_104), 13, {0});
    string2.construct(pointer<char>(kText_filter_panel2_Icon));
    self->field_120 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_120), 13, {0});
    string2.construct(pointer<char>(kText_filter_Text));
    self->field_124 = exe::GuiWidget_FindChildByName(self->arrowLayer, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_124), 13, {0});
    string2.construct(pointer<char>(kText_map_class_Icon));
    self->field_AC = exe::GuiWidget_FindChildByName(self->field_90, &string2, 1);
    string2.destroy();
    callVirtual(pointer<void>(self->field_AC), 13, {0});
    if (exe::InGameHud_GetControlledUnit()) {
        auto* result = callVirtual<float*>(exe::InGameHud_GetControlledUnit(), 49, {&string3});
        self->field_54C = *result;
        auto* result2 = callVirtual<Object_10*>(exe::InGameHud_GetControlledUnit(), 49, {&string3});
        self->field_550 = result2->field_8;
    }
    self->field_554 = self->field_54C;
    self->field_558 = self->field_550;
    Node node{};
    string2.length = addressOf(&node);
    at<float>(&node, 0) = 0.5f;
    at<float>(&node.field_1, 3) = 0.5f;
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_SetCursorPosition(orCreate, at<s32>(&node, 0), at<s32>(&node.field_1, 3));
    g_E188A8->field_19C4 = 1;
    self->field_520 = 0;
    self->field_530 = 0;
    self->field_52C = 0;
    self->field_538 = 0;
    self->iconsChanged = 0;
    self->field_528 = 0;
    self->field_524 = 0;
    exe::HudMapScreen_LoadBackground(self);
    exe::HudCounters_HideUnderScreen54(g_E198C4->hudCounters_C8);
    exe::AwardTracker_FinishActiveHint(exe::AwardTracker_GetSingleton(0));
    exe::HudHintsScreen_Dismiss(g_E198C4->hudHintsScreen_A8);
    string2.construct(pointer<char>(kText_MAP1STUSE));
    u32 value2 = exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string2) * 0x1000000;
    string2.destroy();
    do {
        s32 characters{};
        s32 characters2{};
        if (value2 >> 24 == 0u) {
            exe::NativeString_Assign(&string3, kText_MAP1STUSE);
            exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(&string3), &string3, 0);
            characters2 = string3.characters.address;
            if (characters2 == 0) break;
            at<s32>(&node.field_1, 3) = 1;
            characters = string3.length + 1;
            at<s32>(&node, 0) = characters;
        }
        else {
            exe::NativeString_Assign(&string3, kText_MAPPERMANENT);
            exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string3, 0);
            characters = string3.characters.address;
            if (characters == 0) break;
            at<s32>(&node.field_1, 3) = 1;
            at<s32>(&node, 0) = string3.length + 1;
            characters2 = characters;
        }
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, characters2, at<s32>(&node, 0), at<s32>(&node.field_1, 3));
    } while (false);
    auto* provisional = exe::TerrainRenderObject_GetField3C_Provisional(g_F8C210);
    self->hiddenRoot.address = addressOf(provisional);
    if (provisional) {
        auto* node_C = provisional->node_C.get();
        string2.length = addressOf(node_C);
        Node* length2{};
        s32 characters3{};
        Object_15* nameHeader{};
        Node* node2{};
        Node* length3{};
        s32 stricmp{};
        while (node_C) {
            auto* nameHeader2 = exe::Node_GetNameHeader(node_C);
            const s32 value_4 = nameHeader2->field_4;
            if (value_4 != 0 && exe::stricmp(value_4, kText_Terrain_Visibility_Group) == 0) {
                auto* firstChild = node_C->firstChild.get();
                string.length = addressOf(firstChild);
                if (firstChild) {
                    do {
                        string3.length = 0;
                        string3.characters.address = 0;
                        exe::NativeString_Resize(&string3, 9, 1);
                        characters3 = string3.characters.address;
                        length3 = pointer<Node>(string3.length);
                        if (characters3 != 0) std::memcpy(pointer<void>(characters3), pointer<void>(kText_BushGroup), addressOf(&length3->field_1));
                        length2 = pointer<Node>(string.length);
                        nameHeader = exe::Node_GetNameHeader(length2);
                        if (nameHeader->field_0 == 0) {
                            stricmp = length3 ? -1 : 0;
                        }
                        else if (!length3) {
                            stricmp = 1;
                        }
                        else {
                            stricmp = exe::stricmp(nameHeader->field_4, characters3);
                        }
                        value2 = (value2 & 0xFFFFFFu) | (stricmp != 0) * 0x1000000;
                        if (characters3 != 0) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters3, &length3->field_1, 1);
                        if (value2 >> 24 != 0u) {
                            at<float>(&node, 0) = 0.0f;
                            exe::SceneNode_SetVisibilityFactor(string.length, at<s32>(&node, 0), 0);
                        }
                        node2 = pointer<Node>(at<s32>(pointer<u8>(string.length), 60));
                        string.length = addressOf(node2);
                    } while (node2);
                }
                const s32 value_578 = self->field_578;
                auto* pointerArray = &self->terrain;
                if (self->terrain.count == value_578) {
                    s32 value3 = value_578 * 2;
                    if (value3 <= 1) value3 = 1;
                    exe::PointerArray_Reserve(pointerArray, value3);
                }
                auto* p = pointerArray->block.get() + pointerArray->count;
                if (p) (*p).address = string2.length;
                ++pointerArray->count;
                node_C = pointer<Node>(string2.length);
            }
            node_C = node_C->next.get();
            string2.length = addressOf(node_C);
        }
        for (s32 i = 0; i < self->terrain.count; ++i) exe::Node_PropagateRootRegistration(self->terrain.block.get()[i], self->scene);
        exe::PointerArray_Resize(&self->terrain, 0);
    }
    self->field_12C = 0.0f;
    self->field_58C = 0.0f;
    self->field_590 = 0.0f;
    self->field_594 = 0.0f;
    self->field_598 = 1;
    self->field_59C = 0;
    self->field_60C = 1.0f;
    self->field_610 = 0;
}

// ---- functions whose arguments come in registers
void enter_5B3470(Cpu& c) { enterPrivate(c, 0, [&] { return HudMapScreen_BuildPlayerList(incoming<HudMapScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudMapScreen_BuildPlayerList), "auto_menu", "HudMapScreen_BuildPlayerList", enter_5B3470},
};
const bool installed = install(rows);
}  // namespace
}
