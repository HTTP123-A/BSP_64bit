// xmenu674b80f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu674b80f_calls.h"

namespace game::xmenu674b80f {
namespace {
// 674B80
// to polish: 84 places without a name, block left with break, long
void HudSupportManagerScreen_Enter(HudSupportManagerScreen* self) {
    String string{};
    string.length = 0;
    exe::HudCounters_Relayout(g_E198C4->hudCounters_C8);
    self->field_A = 0;
    callVirtual(self->field_178.get(), 13, {0});
    callVirtual(self->field_1C4.get(), 13, {0});
    callVirtual(self->field_1C8.get(), 13, {1});
    self->field_3F8 = 0;
    self->field_71 = 0;
    exe::HudPowerupManagerScreen_RefreshPromptWidgets(g_E198C4->hudPowerupManagerScreen_C0);
    const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    float x{};
    if (effectiveGameMode != 4 && effectiveGameMode != 5 && effectiveGameMode != 6 && effectiveGameMode != 7) {
        x = 0.0f;
    }
    else {
        x = 2.0f;
    }
    self->field_C = x;
    self->field_30 = g_E188D8 == 0;
    self->field_2CC = 1;
    self->field_2B1 = 1;
    exe::HudSupportManagerScreen_LayoutWidget1C0(self);
    exe::HudSupportManager_DeleteSlotClones(self);
    exe::HudSupportManager_RebindSlots(self);
    String string2{};
    string2.construct(pointer<char>(kText_SM1STUSE));
    const bool hasHintBeenShown = exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string2);
    auto* characters = string2.characters.get();
    const u32 value = !hasHintBeenShown * 0x1000000;
    if (characters) {
        char* p = pointer<char>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
    if (value >> 24 != 0u) {
        exe::NativeString_Assign(&string2, kText_SM1STUSE);
        exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string2, 0);
        string2.destroy();
    }
    const s32 global_E188D8 = g_E188D8;
    if (global_E188D8 != 0 && self->field_21C == 0) exe::HudSupportManagerScreen_SetTrackedUnitTarget(self, global_E188D8);
    self->field_1E4 = 1;
    self->field_1E8 = 0.0f;
    callVirtual(self->field_78.get(), 13, {1});
    callVirtual(self->panel.get(), 13, {1});
    callVirtual(self->field_190.get(), 13, {0});
    callVirtual(self->field_1B0.get(), 13, {1});
    self->field_5C = 1;
    exe::HudSupportManagerScreen_RefreshSiteIcons(self);
    self->field_1E0 = 0.35f;
    self->field_3A4.address = 0;
    self->field_2A0.address = 0;
    self->field_1DC = 1;
    self->field_1DD = 1;
    self->cursorIndex = 0;
    self->field_30C = 0;
    self->field_310 = 0;
    self->field_314 = 0;
    self->field_2B8 = 0.0f;
    self->field_2BC = 0.0f;
    self->field_2C0 = 0;
    self->field_2C1 = 0;
    self->field_2C4 = 0;
    auto* child_3BC = self->field_3BC.get();
    auto* child_0 = child_3BC->field_0.get();
    child_3BC->field_0.address = addressOf(child_3BC);
    auto* child_3BC2 = self->field_3BC.get();
    child_3BC2->field_4.address = addressOf(child_3BC2);
    self->field_3C0 = 0;
    if (child_0 != self->field_3BC.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_3BC.get()) break;
            child_0 = child_02;
        }
    }
    self->field_324 = 0;
    self->field_32C = 0;
    self->field_334 = 0;
    callVirtual(self->gui_158.get(), 34, {0, 0, 1.0f});
    self->field_3A8 = 0;
    self->field_3DC = 0;
    if (self->field_34C == 0) exe::HudSupportManagerScreen_RebuildUnitMarkers(self);
    exe::HudSupportManager_SyncCursorIterators(self);
    if (self->field_34C != 0) {
        checked::checkIteratorNode(at<u32>(self, 848), at<u32>(self, 852));
        auto* child_354 = self->field_354.get();
        auto* object = as<Object_11>(&child_354->field_8);
        self->field_358.address = child_354->field_8.field_0.address;
        auto* object2 = as<Object_3>(advance(object, 4));
        auto* object3 = &self->field_35C;
        if (object3 != object2) {
            auto* child_4 = object2->field_4.get();
            string2.characters.address = (*child_4).address;
            exe::function_665D20(object3, object2, string2.characters, object2, child_4, string.length);
        }
        self->field_368 = object->field_10;
    }
    String string4{};
    struct { String part; u8 rest[56]; } string5_{};
    String& string5 = string5_.part;
    void* child_7C{};
    do {
        if (self->field_1F4 != 0) {
            auto* object4 = &self->entryCursor;
            checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
            const bool hasEntry = bool(object4->field_4->field_8);
            if (hasEntry) checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
            if (hasEntry && object4->field_4->field_8->field_5D == 0) {
                if (self->field_1F4 == 1) {
                    exe::HudSupportManagerScreen_BuildEntries(self);
                    Object_17* child_F4{};
                    if (self->field_384 == 0 && self->field_2EC == 0) {
                        self->field_5C = 1;
                        callVirtual(self->field_F0.get(), 13, {1});
                        child_F4 = self->field_F4.get();
                    }
                    else {
                        self->field_5C = 2;
                        callVirtual(self->field_12C.get(), 13, {0});
                        callVirtual(self->field_130.get(), 13, {0});
                        child_F4 = self->field_134.get();
                    }
                    callVirtual(child_F4, 13, {0});
                }
                checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                const s32 result = callVirtual<s32>(object4->field_4->field_8.get(), 5);
                exe::GuiText_SetLocalisedCString(self->guiText_170, 0, result, 1);
                exe::HudSupportManager_LayoutNameLabel(self, 0);
                checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                if (callVirtual<bool>(object4->field_4->field_8.get(), 23, {70})) {
                    callVirtual(self->field_1CC.get(), 34, {0, 0, 1.0f});
                    child_7C = nullptr;
                    break;
                }
                auto* result2 = exe::function_658A60(object4);
                if (callVirtual<bool>((*result2).get(), 23, {9})) {
                    callVirtual(self->field_1CC.get(), 34, {1, 0, 1.0f});
                    child_7C = nullptr;
                    break;
                }
                auto* result3 = exe::function_658A60(object4);
                if (!callVirtual<bool>((*result3).get(), 23, {69})) {
                    child_7C = nullptr;
                    break;
                }
                callVirtual(self->field_1CC.get(), 34, {2, 0, 1.0f});
                child_7C = nullptr;
                break;
            }
        }
        const s32 value_34C = self->field_34C;
        Object_20* child_1CC{};
        if (value_34C == 0) {
            exe::GuiText_SetLocalisedCString(self->guiText_170, 0, s32(game::exe::var::rdata::rdata_CEED40), 1);
            exe::HudSupportManager_LayoutNameLabel(self, 0);
            child_1CC = self->field_1CC.get();
            child_7C = nullptr;
        }
        else {
            if (value_34C == 1) {
                exe::function_4E7A40(&self->field_370);
                auto* game2 = g_E188A8.get();
                Object_22* object5 = pointer<Object_22>(at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40));
                string.length = addressOf(object5);
                checked::checkIteratorNode(at<u32>(self, 848), at<u32>(self, 852));
                auto* child_3542 = self->field_354.get();
                auto* object6 = &child_3542->field_8;
                at<s32>(&string5, 40) = child_3542->field_8.field_0.address;
                exe::function_5AAAF0(advance(&string5, 44), &object6->field_4);
                at<s32>(&string5, 56) = object6->field_10;
                exe::function_5AAAF0(advance(&string5, 12), advance(&string5, 44));
                exe::function_5A0B80(advance(&string5, 44));
                char* characters2 = pointer<char>(at<s32>(pointer<u8>(at<s32>(&string5, 16)), 0));
                char* p3{};
                Object_23* buyNode{};
                Object_24* child_374{};
                for (;;) {
                    string2.characters.address = addressOf(characters2);
                    if (addressOf(characters2) == u32(at<s32>(&string5, 16))) break;
                    exe::SupportSite_BuildSupplyClassList(at<s32>(characters2, 8), &string5, string.length, 1);
                    auto* characters3 = string5.characters.get();
                    char* p4 = pointer<char>(at<s32>(characters3, 0));
                    while (p4 != characters3) {
                        child_374 = self->field_374.get();
                        buyNode = exe::STL_List_BuyNode(child_374, child_374->field_4, advance(p4, 8));
                        exe::function_662A70(&self->field_370, 1);
                        child_374->field_4.address = addressOf(buyNode);
                        (*buyNode->field_4.get()).address = addressOf(buyNode);
                        characters3 = string5.characters.get();
                        checked::checkIterator(p4 != characters3);
                        p4 = pointer<char>(at<s32>(p4, 0));
                        characters2 = string2.characters.get();
                    }
                    char* p2 = pointer<char>(at<s32>(characters3, 0));
                    at<s32>(characters3, 0) = addressOf(characters3);
                    auto* characters4 = string5.characters.get();
                    at<s32>(characters4, 4) = addressOf(characters4);
                    auto* characters5 = string5.characters.get();
                    at<s32>(&string5, 8) = 0;
                    if (p2 != characters5) {
                        for (;;) {
                            p3 = pointer<char>(at<s32>(p2, 0));
                            exe::free(p2);
                            characters5 = string5.characters.get();
                            if (p3 == characters5) break;
                            p2 = p3;
                        }
                    }
                    exe::free(characters5);
                    string5.characters.address = 0;
                    checked::checkIterator(addressOf(characters2) != at<u32>(&string5, 16));
                    characters2 = pointer<char>(at<s32>(characters2, 0));
                }
                exe::HudSupportManagerScreen_BuildEntries(self);
                s32 value2{};
                if (self->field_384 == 0 && self->field_2EC == 0) {
                    self->field_5C = 1;
                    callVirtual(self->field_F0.get(), 13, {1});
                    value2 = 0;
                    child_7C = nullptr;
                    callVirtual(self->field_F4.get(), 13, {value2});
                    exe::function_5A0B80(advance(&string5, 12));
                    break;
                }
                bool leave = false;
                do {
                    self->field_5C = 2;
                    callVirtual(self->field_12C.get(), 13, {0});
                    callVirtual(self->field_130.get(), 13, {0});
                    callVirtual(self->field_134.get(), 13, {0});
                    GUI* gui_158{};
                    s32 value3{};
                    if (self->field_384 == 0) {
                        if (self->field_2EC == 0) {
                            child_7C = nullptr;
                            exe::function_5A0B80(advance(&string5, 12));
                            leave = true;
                            break;
                        }
                        auto* child_2E8 = self->field_2E8.get();
                        auto* child_2E82 = (*child_2E8).get();
                        checked::checkIterator(addressOf(child_2E82) != addressOf(child_2E8));
                        self->field_2A0.address = child_2E82->field_8.address;
                        exe::HudSupportManagerScreen_SelectWeaponValue(self);
                        if (!callVirtual<bool>(self->field_2A0.get(), 6, {15})) break;
                        auto* child_2A0 = self->field_2A0.get();
                        auto* record = exe::class_loadout_record(child_2A0, child_2A0->field_134);
                        auto* resolveAndActivate = exe::DeviceClass_ResolveAndActivate(record->field_4->field_8->deviceClass_4, 0);
                        child_7C = resolveAndActivate->field_74->field_34->field_7C.get();
                        auto* record2 = as<Object_31>(exe::class_loadout_record(child_2A0, child_2A0->field_134));
                        auto* child_42 = record2->field_4.get();
                        auto* resolveAndActivate2 = exe::DeviceClass_ResolveAndActivate(child_42->field_8->deviceClass_4, addressOf(child_42) & 0xFFFFFF00u);
                        auto* child_34 = resolveAndActivate2->field_74->field_34.get();
                        at<s32>(&string5, 24) = child_34->field_90;
                        at<s32>(&string5, 28) = child_34->field_94;
                        auto* gui_1582 = self->gui_158.get();
                        at<s32>(&string5, 32) = child_34->field_98;
                        at<s32>(&string5, 36) = child_34->field_9C;
                        exe::GUI_SetStateTextureAndUV(gui_1582, 3, child_7C, advance(&string5, 24));
                        callVirtual(self->gui_158.get(), 34, {0, 0, 1.0f});
                        gui_158 = self->gui_158.get();
                        value3 = 3;
                    }
                    else {
                        if (self->field_58 == 0) {
                            auto* child_380 = self->field_380.get();
                            auto* child_3802 = (*child_380).get();
                            checked::checkIterator(addressOf(child_3802) != addressOf(child_380));
                            self->field_3A4.address = child_3802->field_8.address;
                        }
                        else {
                            exe::HudSupportManagerScreen_RefreshSelection(self);
                        }
                        auto* p5 = &self->field_3A4;
                        if (!callVirtual<bool>(self->field_3A4.get(), 6, {15})) break;
                        auto* p52 = (*p5).get();
                        child_7C = &self->field_50;
                        string5.characters.address = self->sizedStoragePool_54.address;
                        auto* find = exe::STL_Tree_Find(child_7C, &string4, p5);
                        string.length = addressOf(find);
                        checked::checkIteratorOwner(at<u32>(find, 0), addressOf(child_7C));
                        if (at<s32>(pointer<u8>(string.length), 4) == s32(string5.characters.address)) {
                            self->field_334 = p52->field_134;
                        }
                        else {
                            auto* result4 = exe::function_667D60(child_7C, p5);
                            self->field_334 = *result4;
                        }
                        const s32 value_334 = self->field_334;
                        if (value_334 == 0) {
                            const bool result5 = callVirtual<bool>(p52, 6, {23});
                            gui_158 = self->gui_158.get();
                            value3 = result5;
                        }
                        else {
                            auto* record3 = as<Object_36>(exe::class_loadout_record(p52, value_334));
                            auto* resolveAndActivate3 = exe::DeviceClass_ResolveAndActivate(record3->field_4->field_8->deviceClass_4, 0);
                            child_7C = resolveAndActivate3->field_74->field_34->field_7C.get();
                            auto* record4 = as<Object_39>(exe::class_loadout_record(p52, self->field_334));
                            auto* resolveAndActivate4 = exe::DeviceClass_ResolveAndActivate(record4->field_4->field_8->deviceClass_4, 0);
                            auto* child_342 = resolveAndActivate4->field_74->field_34.get();
                            at<s32>(&string5, 24) = child_342->field_90;
                            at<s32>(&string5, 28) = child_342->field_94;
                            at<s32>(&string5, 32) = child_342->field_98;
                            auto* gui_1583 = self->gui_158.get();
                            at<s32>(&string5, 36) = child_342->field_9C;
                            exe::GUI_SetStateTextureAndUV(gui_1583, 3, child_7C, advance(&string5, 24));
                            callVirtual(self->gui_158.get(), 34, {0, 0, 1.0f});
                            gui_158 = self->gui_158.get();
                            value3 = 3;
                        }
                    }
                    callVirtual(gui_158, 34, {value3, 0, 1.0f});
                    callVirtual(self->field_F0.get(), 13, {0});
                    value2 = 1;
                    callVirtual(self->field_F4.get(), 13, {value2});
                    exe::function_5A0B80(advance(&string5, 12));
                    leave = true;
                    break;
                } while (false);
                if (leave) break;
                callVirtual(self->field_F0.get(), 13, {1});
                value2 = 0;
                child_7C = nullptr;
                callVirtual(self->field_F4.get(), 13, {value2});
                exe::function_5A0B80(advance(&string5, 12));
                break;
            }
            checked::checkIteratorNode(at<u32>(self, 848), at<u32>(self, 852));
            auto* child_3543 = self->field_354.get();
            auto* object7 = &child_3543->field_8;
            at<s32>(&string5, 40) = child_3543->field_8.field_0.address;
            exe::function_5AAAF0(advance(&string5, 44), &object7->field_4);
            at<s32>(&string5, 56) = object7->field_10;
            string.length = 1;
            u32 value4 = (value & 0xFFFFFFu) | 0x1000000u;
            if (at<s32>(&string5, 40) == 0) value4 &= 0xFFFFFFu;
            if (part<u8>(string.length, 0) & 1) {
                string.length &= 0xFFFFFFFEu;
                exe::function_5A0B80(advance(&string5, 44));
            }
            do {
                if (value4 >> 24 == 0u) {
                    do {
                        if (self->field_34C != 0) {
                            void* p6 = &self->siteCursor;
                            Object_22* result6 = pointer<Object_22>(exe::function_5AAAF0(advance(&string5, 24), exe::function_658B50(p6) + 4));
                            char* p7 = pointer<char>(at<s32>(pointer<u8>(at<s32>(&result6->field_1, 3)), 0));
                            string.length |= 2;
                            string2.characters.address = addressOf(p7);
                            string2.length = addressOf(result6);
                            auto* result7 = exe::function_59FB60(&string2);
                            if ((*result7)->field_3C) {
                                Object_22* result8 = pointer<Object_22>(exe::function_5AAAF0(advance(&string5, 12), exe::function_658B50(p6) + 4));
                                char* p8 = pointer<char>(at<s32>(pointer<u8>(at<s32>(&result8->field_1, 3)), 0));
                                string.length |= 4;
                                string2.characters.address = addressOf(p8);
                                string2.length = addressOf(result8);
                                auto* result9 = exe::function_59FB60(&string2);
                                const bool result10 = callVirtual<bool>((*result9)->field_3C.get(), 23, {9});
                                value4 = (value4 & 0xFFFFFFu) | 0x1000000u;
                                if (result10) break;
                            }
                        }
                        value4 &= 0xFFFFFFu;
                    } while (false);
                    if (part<u8>(string.length, 0) & 4) {
                        string.length &= 0xFFFFFFFBu;
                        exe::function_5A0B80(advance(&string5, 12));
                    }
                    if (part<u8>(string.length, 0) & 2) exe::function_5A0B80(advance(&string5, 24));
                    if (value4 >> 24 == 0u) {
                        s32 result11{};
                        if (self->field_34C == 0) {
                            auto* result12 = exe::function_658A60(&self->entryCursor);
                            result11 = callVirtual<s32>((*result12).get(), 5 /* Stub */);
                            child_7C = nullptr;
                        }
                        else {
                            void* p9 = &self->siteCursor;
                            Object_22* result13 = pointer<Object_22>(exe::function_5AAAF0(advance(&string5, 24), exe::function_658B50(p9) + 4));
                            string2.characters.address = at<s32>(pointer<u8>(at<s32>(&result13->field_1, 3)), 0);
                            string2.length = addressOf(result13);
                            auto* result14 = exe::function_59FB60(&string2);
                            child_7C = pointer<void>((*result14)->field_15C != 0);
                            exe::function_5A0B80(advance(&string5, 24));
                            if (u8(addressOf(child_7C)) != 0) {
                                Object_22* result15 = pointer<Object_22>(exe::function_5AAAF0(advance(&string5, 24), exe::function_658B50(p9) + 4));
                                string2.characters.address = at<s32>(pointer<u8>(at<s32>(&result15->field_1, 3)), 0);
                                string2.length = addressOf(result15);
                                auto* result16 = exe::function_59FB60(&string2);
                                const s32 result17 = callVirtual<s32>((*result16).get(), 5);
                                exe::GuiText_SetLocalisedCString(self->guiText_170, child_7C, result17, 1);
                                exe::function_5A0B80(advance(&string5, 24));
                                break;
                            }
                            result11 = kText_globals_unitclass_spawnpoint;
                        }
                        exe::GuiText_SetLocalisedCString(self->guiText_170, child_7C, result11, 1);
                    }
                    else {
                        Object_22* result18 = pointer<Object_22>(exe::function_5AAAF0(advance(&string5, 24), exe::function_658B50(&self->siteCursor) + 4));
                        string2.characters.address = at<s32>(pointer<u8>(at<s32>(&result18->field_1, 3)), 0);
                        string2.length = addressOf(result18);
                        auto* result19 = exe::function_59FB60(&string2);
                        const s32 result20 = callVirtual<s32>((*result19)->field_3C.get(), 5);
                        exe::GuiText_SetLocalisedCString(self->guiText_170, 0, result20, 1);
                        exe::function_5A0B80(advance(&string5, 24));
                        child_7C = nullptr;
                    }
                }
                else {
                    checked::checkIteratorNode(at<u32>(self, 848), at<u32>(self, 852));
                    auto* child_3544 = self->field_354.get();
                    auto* object8 = &child_3544->field_8;
                    at<s32>(&string5, 40) = child_3544->field_8.field_0.address;
                    exe::function_5AAAF0(advance(&string5, 44), &object8->field_4);
                    at<s32>(&string5, 56) = object8->field_10;
                    const s32 result21 = callVirtual<s32>(pointer<void>(at<s32>(&string5, 40)), 5);
                    exe::GuiText_SetLocalisedCString(self->guiText_170, 0, result21, 1);
                    exe::function_5A0B80(advance(&string5, 44));
                    child_7C = nullptr;
                }
            } while (false);
            exe::HudSupportManager_LayoutNameLabel(self, child_7C);
            child_1CC = self->field_1CC.get();
        }
        callVirtual(child_1CC, 34, {1, 0, 1.0f});
    } while (false);
    bool leave2 = false;
    bool leave3 = false;
    String string3{};
    s32 value5{};
    Object_43* child_F0{};
    s32 value6{};
    do {
        if (self->field_34C != 1 && self->field_1F4 != 1) {
            const s32 effectiveGameMode2 = exe::Game_GetEffectiveGameMode(g_E188A8);
            if (effectiveGameMode2 != 8) exe::HudSupportManager_RebuildLists(self);
            exe::HudSupportManagerScreen_RefreshView(self);
            Object_22* length2{};
            char* characters6{};
            if (self->field_1F4 != 0 && effectiveGameMode2 == 8) {
                auto* object9 = &self->entryCursor;
                checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                if (!callVirtual<bool>(object9->field_4->field_8.get(), 23, {9})) {
                    auto* result22 = exe::function_658A60(object9);
                    if (!callVirtual<bool>((*result22).get(), 23, {69})) {
                        auto* assign = exe::NativeString_Assign(&string, kText_ingame_sm_slots);
                        auto* result23 = exe::function_658A60(object9);
                        const s32 concatInt = exe::NativeString_ConcatInt(assign, &string2, exe::Shipyard_CountIdleSlots(*result23));
                        exe::GuiText_SetLocalisedSource(self->text, 13, concatInt, 1);
                        exe::NativeString_DestroyStorage(&string2);
                        exe::NativeString_DestroyStorage(&string);
                        break;
                    }
                }
                AirOps* airOps{};
                do {
                    auto* result24 = exe::function_658A60(object9);
                    if (!callVirtual<bool>((*result24).get(), 23, {69})) {
                        auto* result25 = exe::function_658A60(object9);
                        auto* result252 = (*result25).get();
                        if (result252) {
                            airOps = &result252->field_1188;
                            break;
                        }
                    }
                    else {
                        auto* result26 = exe::function_658A60(object9);
                        auto* result262 = (*result26).get();
                        if (result262) {
                            airOps = &result262->field_72C;
                            break;
                        }
                    }
                    airOps = nullptr;
                } while (false);
                auto* assign2 = exe::NativeString_Assign(&string, kText_ingame_sm_slots);
                const s32 concatInt2 = exe::NativeString_ConcatInt(assign2, &string2, exe::AirOps_CountIdleSlots(airOps));
                exe::GuiText_SetLocalisedSource(self->text, 11, concatInt2, 1);
                string2.destroy();
                characters6 = string.characters.get();
                if (!characters6) break;
                length2 = pointer<Object_22>(string.length);
            }
            else {
                const s32 fromInt = exe::NativeString_FromInt(&string5, s32(exe::player_support_points(g_E188A8->localPlayer)));
                const s32 concat = exe::NativeString_Concat(exe::NativeString_Assign(&string4, kText_ingame_sm_cp), &string3, fromInt);
                exe::GuiText_SetLocalisedSource(self->text, (addressOf(child_7C) & 0xFFFFFF00u) | 0x10u, concat, 1);
                string3.destroy();
                string4.destroy();
                characters6 = string5.characters.get();
                if (!characters6) break;
                length2 = pointer<Object_22>(string5.length);
            }
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters6);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters6, &length2->field_1, 1);
        }
        else {
            exe::HudSupportManagerScreen_RefreshSelection(self);
            auto* child_2A02 = self->field_2A0.get();
            if (child_2A02) {
                const bool result27 = callVirtual<bool>(child_2A02, 6, {15});
                child_F0 = self->field_F0.get();
                value5 = at<s32>(pointer<u8>(child_F0->table), 52);
                if (!result27) {
                    leave3 = true;
                    break;
                }
                callVirtual(child_F0, 13, {0});
                value6 = 1;
                leave2 = true;
                break;
            }
        }
    } while (false);
    if (!leave3 && !leave2) {
        child_F0 = self->field_F0.get();
        value5 = at<s32>(pointer<u8>(child_F0->table), 52);
    }
    if (!leave2) {
        call(u32(value5), child_F0, {1});
        value6 = 0;
    }
    callVirtual(self->field_F4.get(), 13, {value6});
    callVirtual(self->panel.get(), 13, {1});
    if (g_E198C4->field_54->field_4 != 0) self->field_3DC = 1;
    exe::SupportManager_PlayOpenSound(self);
    exe::HudCounters_HideUnderManagerPanel(g_E198C4->hudCounters_C8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudSupportManagerScreen_Enter), "auto_menu", "HudSupportManagerScreen_Enter", GAME_MEMBER(HudSupportManagerScreen_Enter)},
};
const bool installed = install(rows);
}  // namespace
}
