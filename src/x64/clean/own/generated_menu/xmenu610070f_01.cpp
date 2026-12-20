// xmenu610070f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu610070f_calls.h"

namespace game::xmenu610070f {
namespace {
// 610070
// to polish: 159 places without a name, block left with break, long
void HudScoringScreen_Enter(HudScoringScreen* self) {
    GuiListbox* guiListbox = pointer<GuiListbox>(part<s32>(self->vtable, 24));
    struct { String part; u8 rest[8]; } string5_{};
    String& string5 = string5_.part;
    at<s32>(&string5, 8) = addressOf(self);
    self->guiWidget_40.address = 0;
    self->guiWidget_3C.address = 0;
    exe::GuiListbox_ClearRows(guiListbox);
    callVirtual(pointer<void>(part<s32>(self->vtable, 24)), 13, {1});
    callVirtual(pointer<void>(part<s32>(self->vtable, 24)), 24, {1});
    GuiListbox* guiListbox2 = pointer<GuiListbox>(part<s32>(self->vtable, 24));
    guiListbox2->field_12C = 0.0225f;
    guiListbox2->field_130 = 0.0f;
    guiListbox2->field_134 = 0.0f;
    auto* object_5 = g_E188A8.get();
    if (object_5->field_1FE4 != 0 || object_5->field_218C != 0) {
        const s32 value_8 = self->field_1C.field_8;
        auto* object = &self->field_1C;
        checked::checkIteratorRange(object->sizedStoragePool_4.address, value_8);
        auto* sizedStoragePool_4 = object->sizedStoragePool_4.get();
        String string6{};
        checked::checkIteratorRange(addressOf(sizedStoragePool_4), object->field_8);
        exe::STL_HudScoreRowVector_Erase(object, &string6, object, sizedStoragePool_4, object, value_8);
        HudScoringScreen* hudScoringScreen = pointer<HudScoringScreen>(at<s32>(&string5, 8));
        const s32 value_34 = hudScoringScreen->field_34;
        auto* hudScoringScreen2 = advance(hudScoringScreen, 44);
        checked::checkIteratorRange(at<u32>(hudScoringScreen2, 4), value_34);
        const s32 value = part<s32>(hudScoringScreen2->vtable, 4);
        checked::checkIteratorRange(value, at<u32>(hudScoringScreen2, 8));
        exe::STL_HudScoreRowVector_Erase(hudScoringScreen2, &string6, hudScoringScreen2, value, hudScoringScreen2, value_34);
        struct { String part; u8 rest[12]; } string2_{};
        String& string2 = string2_.part;
        at<s32>(&string2, 16) = 0;
        at<s32>(&string5, 12) = 0;
        struct { String part; u8 rest[8]; } string_{};
        String& string = string_.part;
        at<float>(&string, 12) = 0.0f;
        at<s32>(&string, 8) = 0;
        at<s32>(&string2, 12) = 0;
        auto* hudScoringScreen3 = pointer<HudScoringScreen>(0x18CC);
        struct { String part; u8 rest[44]; } string10_{};
        String& string10 = string10_.part;
        void* p{};
        s32 value2{};
        s32 characters{};
        HudScoringScreen* hudScoringScreen4{};
        s32 entry_E08940{};
        void* p2{};
        s32 characters2{};
        bool leave{};
        s32 value3{};
        s32 value4{};
        s32 value5{};
        do {
            string10.length = 0;
            string10.characters.address = 0;
            at<s32>(&string10, 8) = 0;
            at<s32>(&string10, 12) = 0;
            at<u8>(&string10, 20) = 0;
            auto* object_52 = g_E188A8.get();
            Object_7* object2 = pointer<Object_7>(at<s32>(object_52, s32(addressOf(hudScoringScreen3))));
            at<s32>(&string10, 28) = addressOf(object2);
            if (object2->field_8 != 0) {
                do {
                    leave = false;
                    if (object2->field_9 == 0) {
                        p2 = pointer<void>(at<s32>(object_52, s32(addressOf(hudScoringScreen3))) + 88);
                        if (!p2) {
                            value2 = 0;
                        }
                        else {
                            value2 = s32(std::strlen(as<char>(p2)));
                        }
                        exe::NativeString_Resize(&string10, value2, 0);
                        characters2 = string10.characters.address;
                        if (characters2 != 0) std::memcpy(pointer<void>(characters2), p2, u32(string10.length));
                        p = pointer<void>(at<s32>(g_E188A8, s32(addressOf(hudScoringScreen3))) + 120);
                        if (!p) {
                            value4 = 0;
                        }
                        else {
                            value4 = s32(std::strlen(as<char>(p)));
                        }
                        exe::NativeString_Resize(advance(&string10, 8), value4, 0);
                        value5 = at<s32>(&string10, 12);
                        if (value5 == 0) break;
                        hudScoringScreen4 = pointer<HudScoringScreen>(at<s32>(&string10, 8));
                    }
                    else {
                        if (object2->field_A == 0) {
                            leave = true;
                            break;
                        }
                        entry_E08940 = table_E08940[object2->field_2C];
                        if (entry_E08940 == 0) {
                            value3 = 0;
                        }
                        else {
                            value3 = s32(std::strlen(as<char>(pointer<void>(entry_E08940))));
                        }
                        exe::NativeString_Resize(&string10, value3, 0);
                        characters = string10.characters.address;
                        if (characters != 0) std::memcpy(pointer<void>(characters), pointer<void>(entry_E08940), u32(string10.length));
                        exe::NativeString_Resize(advance(&string10, 8), 1, 0);
                        value5 = at<s32>(&string10, 12);
                        if (value5 == 0) break;
                        hudScoringScreen4 = pointer<HudScoringScreen>(at<s32>(&string10, 8));
                        p = pointer<void>(game::exe::var::rdata::rdata_CE3A90);
                    }
                    std::memcpy(pointer<void>(value5), p, addressOf(hudScoringScreen4));
                } while (false);
                if (!leave) {
                    auto* object_53 = g_E188A8.get();
                    at<s32>(&string10, 24) = at<s32>(&string, 8);
                    at<s32>(&string10, 16) = at<s32>(object_53->field_21A0, at<s32>(&string2, 12) + 484);
                    at<u8>(&string10, 20) = 1;
                    Object_7* object3 = pointer<Object_7>(at<s32>(object_53, s32(addressOf(hudScoringScreen3))));
                    if (object3->field_28 == 0) {
                        exe::STL_HudScoreRowVector_PushBack(object, &string10);
                        at<s32>(&string2, 16) = at<s32>(&string2, 16) + at<s32>(&string10, 16);
                    }
                    else if (object3->field_28 == 1) {
                        exe::STL_HudScoreRowVector_PushBack(at<s32>(&string5, 8) + 44, &string10);
                        at<s32>(&string5, 12) = at<s32>(&string5, 12) + at<s32>(&string10, 16);
                    }
                }
            }
            exe::HudScoreRow_Destroy(&string10);
            ++at<s32>(&string, 8);
            at<s32>(&string2, 12) += 644;
            hudScoringScreen3 = advance(hudScoringScreen3, 4);
        } while (s32(addressOf(hudScoringScreen3)) < 6380);
        auto* sizedStoragePool_42 = object->sizedStoragePool_4.get();
        String string3{};
        String string4{};
        struct { String part; u8 rest[4]; } string7_{};
        String& string7 = string7_.part;
        String string8{};
        String string9{};
        if (sizedStoragePool_42) {
            const s32 value6 = (object->field_8 - s32(addressOf(sizedStoragePool_42))) / 36;
            if (value6 != 0) {
                HudScoringScreen* hudScoringScreen5 = pointer<HudScoringScreen>(at<s32>(&string5, 8));
                if (!hudScoringScreen5->guiWidget_3C) {
                    hudScoringScreen5->guiWidget_3C.address = addressOf(exe::GuiWidget_CloneSubtree(part<s32>(hudScoringScreen5->vtable, 16), 0));
                }
                callVirtual(pointer<void>(part<s32>(hudScoringScreen5->vtable, 16)), 13, {0});
                callVirtual(hudScoringScreen5->guiWidget_3C.get(), 13 /* SetVisible */, {1});
                auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(hudScoringScreen5->guiWidget_3C, &string7);
                auto* guiWidget_3C = hudScoringScreen5->guiWidget_3C.get();
                at<float>(&string2, 12) = resolvedPosition->x + 0.0f;
                at<float>(&string, 8) = resolvedPosition->y + 0.0f;
                at<float>(&string, 12) = 0.0f + resolvedPosition->z;
                string2.length = bitsOf(at<float>(&string2, 12));
                string2.characters.address = bitsOf(at<float>(&string, 8));
                at<float>(&string2, 8) = at<float>(&string, 12);
                exe::GuiWidget_SetResolvedPosition(guiWidget_3C, &string2);
                string5.length = 0;
                string5.characters.address = 0;
                at<float>(&string, 12) = 0.0f + 0.03f;
                exe::NativeString_Resize(&string5, 8, 1);
                const s32 characters3 = string5.characters.address;
                if (characters3 != 0) std::memcpy(pointer<void>(characters3), pointer<void>(kText_USN_Icon), u32(string5.length + 1));
                callVirtual(exe::GuiWidget_FindChildByName(hudScoringScreen5->guiWidget_3C, &string5, 1), 34, {0, 0, 1.0f});
                string5.destroy();
                exe::NativeString_FromInt(&string6, at<s32>(&string2, 16));
                string.construct(pointer<char>(kText_USN_point_Text));
                exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(hudScoringScreen5->guiWidget_3C, &string, 1), 0, &string6, 1);
                string.destroy();
                string.construct(pointer<char>(kText_USN_Text));
                exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(hudScoringScreen5->guiWidget_3C, &string, 1), 0, kText_ingame_score_usa, 1);
                string.destroy();
                at<s32>(&string, 8) = 0;
                u32 value7 = 0u;
                hudScoringScreen3 = nullptr;
                s32 characters4{};
                SizedStoragePool* sizedStoragePool_43{};
                s32 length2{};
                s32 allocateBlock{};
                String* string11{};
                HudScoringScreen* hudScoringScreen6{};
                s32 characters5{};
                s32 characters6{};
                for (;;) {
                    auto* sizedStoragePool_44 = object->sizedStoragePool_4.get();
                    if (!sizedStoragePool_44) break;
                    const u32 value8 = (object->field_8 - s32(addressOf(sizedStoragePool_44))) / 36;
                    if (value7 >= value8) break;
                    checked::checkIndex<36>(object, value7);
                    auto* sizedStoragePool_46 = object->sizedStoragePool_4.get();
                    if (sizedStoragePool_46->system[s32(addressOf(hudScoringScreen3))] == 0) break;
                    string.length = 0;
                    string.characters.address = 0;
                    checked::checkIndex<36>(object, value7);
                    if (sizedStoragePool_46) sizedStoragePool_46 = pointer<SizedStoragePool>(object->field_8 - s32(addressOf(sizedStoragePool_46)));
                    do {
                        sizedStoragePool_43 = object->sizedStoragePool_4.get();
                        if (at<s32>(hudScoringScreen3, s32(addressOf(sizedStoragePool_43))) == 0) {
                            if (string.length != 23) {
                                allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_46), 24, 1);
                                string.destroy();
                                string.characters.address = allocateBlock;
                                string.length = 23;
                                pointer<char>(allocateBlock)[23] = 0;
                            }
                            characters6 = string.characters.address;
                            if (characters6 == 0) break;
                            length2 = string.length;
                            characters4 = kText_FE_multi_lobby_normalai;
                        }
                        else {
                            checked::checkIndex<36>(object, value7);
                            string11 = as<String>(advance(object->sizedStoragePool_4.get(), s32(addressOf(hudScoringScreen3))));
                            if (&string == string11) break;
                            exe::NativeString_Resize(&string, string11->length, 1);
                            if (string11->length == 0) break;
                            length2 = string.length;
                            characters4 = string11->characters.address;
                            characters6 = string.characters.address;
                        }
                        std::memcpy(pointer<void>(characters6), pointer<void>(characters4), u32(length2));
                    } while (false);
                    HudScoringScreen* hudScoringScreen7 = pointer<HudScoringScreen>(at<s32>(&string5, 8));
                    auto* cloneSubtree = exe::GuiWidget_CloneSubtree(part<s32>(hudScoringScreen7->vtable, 20), 0);
                    checked::checkIndex<36>(object, value7);
                    callVirtual(cloneSubtree, 11 /* AssignNodeName */, {exe::NativeString_FromInt(&string9, at<s32>(object->sizedStoragePool_4, at<s32>(&string, 8) + 24))});
                    string9.destroy();
                    cloneSubtree->field_D8 = at<s32>(pointer<u8>(part<s32>(hudScoringScreen7->vtable, 24)), 260);
                    exe::GuiListbox_InsertRow(part<s32>(hudScoringScreen7->vtable, 24), cloneSubtree, 0, 0);
                    exe::GuiListbox_SelectRow(part<s32>(hudScoringScreen7->vtable, 24), cloneSubtree);
                    callVirtual(cloneSubtree, 13 /* SetVisible */, {1});
                    checked::checkIndex<36>(object, value7);
                    HudScoringScreen* hudScoringScreen8 = pointer<HudScoringScreen>(at<s32>(&string, 8));
                    at<s32>(object->sizedStoragePool_4, s32(addressOf(hudScoringScreen8)) + 32) = addressOf(cloneSubtree);
                    auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(cloneSubtree, advance(&string10, 36));
                    at<float>(&string2, 16) = resolvedPosition2->x + 0.0f;
                    at<float>(&string2, 12) = resolvedPosition2->y + at<float>(&string, 12);
                    string5.length = bitsOf(0.0f + resolvedPosition2->z);
                    string7.length = bitsOf(at<float>(&string2, 16));
                    string7.characters.address = bitsOf(at<float>(&string2, 12));
                    at<float>(&string7, 8) = floatOf(string5.length);
                    exe::GuiWidget_SetResolvedPosition(cloneSubtree, &string7);
                    at<float>(&string, 12) += 0.03f;
                    checked::checkIndex<36>(object, value7);
                    exe::NativeString_FromInt(&string8, at<s32>(object->sizedStoragePool_4, s32(addressOf(hudScoringScreen8)) + 16));
                    string3.construct(pointer<char>(kText_Player_point_Text));
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree, &string3, 1), hudScoringScreen8, &string8, 1);
                    string3.destroy();
                    checked::checkIndex<36>(object, value7);
                    do {
                        if (pointer<u8>(at<s32>(object->sizedStoragePool_4, s32(addressOf(hudScoringScreen8)) + 28))[9] == 0) {
                            characters5 = string.characters.address;
                            if (characters5 == 0 || exe::stricmp(characters5, kText_globals_newplayer) != 0) {
                                hudScoringScreen6 = pointer<HudScoringScreen>(addressOf(hudScoringScreen8) & 0xFFFFFF00u);
                                break;
                            }
                        }
                        hudScoringScreen6 = pointer<HudScoringScreen>((addressOf(hudScoringScreen8) & 0xFFFFFF00u) | 1);
                    } while (false);
                    string4.construct(pointer<char>(kText_Player_name_Text));
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree, &string4, 1), hudScoringScreen6, &string, hudScoringScreen6);
                    string4.destroy();
                    string2.construct(pointer<char>(kText_Player_clan_Text));
                    checked::checkIndex<36>(object, value7);
                    auto* string12 = as<String>(advance(object->sizedStoragePool_4.get(), at<s32>(&string, 8) + 8));
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree, &string2, 1), 0, string12, 1);
                    string2.destroy();
                    string8.destroy();
                    string.destroy();
                    ++value7;
                    at<s32>(&string, 8) += 36;
                    hudScoringScreen3 = pointer<HudScoringScreen>(at<s32>(&string, 8));
                }
                string6.destroy();
            }
        }
        HudScoringScreen* hudScoringScreen9 = pointer<HudScoringScreen>(at<s32>(&string5, 8));
        const s32 value_30 = hudScoringScreen9->field_30;
        if (value_30 != 0) {
            const s32 value9 = (hudScoringScreen9->field_34 - value_30) / 36;
            if (value9 != 0) {
                if (!hudScoringScreen9->guiWidget_40) {
                    hudScoringScreen9->guiWidget_40.address = addressOf(exe::GuiWidget_CloneSubtree(part<s32>(hudScoringScreen9->vtable, 16), 0));
                }
                callVirtual(pointer<void>(part<s32>(hudScoringScreen9->vtable, 16)), 13, {0});
                callVirtual(hudScoringScreen9->guiWidget_40.get(), 13 /* SetVisible */, {1});
                auto* guiWidget_40 = hudScoringScreen9->guiWidget_40.get();
                at<float>(&string, 12) += 0.015f;
                auto* resolvedPosition3 = exe::GuiWidget_GetResolvedPosition(guiWidget_40, advance(&string10, 36));
                auto* guiWidget_402 = hudScoringScreen9->guiWidget_40.get();
                string5.length = bitsOf(resolvedPosition3->x + 0.0f);
                at<float>(&string2, 16) = resolvedPosition3->y + at<float>(&string, 12);
                at<float>(&string2, 12) = 0.0f + resolvedPosition3->z;
                string7.length = string5.length;
                string7.characters.address = bitsOf(at<float>(&string2, 16));
                at<float>(&string7, 8) = at<float>(&string2, 12);
                exe::GuiWidget_SetResolvedPosition(guiWidget_402, &string7);
                string2.length = 0;
                at<float>(&string, 12) += 0.03f;
                string2.characters.address = 0;
                exe::NativeString_Resize(&string2, 8, 1);
                const s32 characters7 = string2.characters.address;
                if (characters7 != 0) std::memcpy(pointer<void>(characters7), pointer<void>(kText_USN_Icon), u32(string2.length + 1));
                callVirtual(exe::GuiWidget_FindChildByName(hudScoringScreen9->guiWidget_40, &string2, 1), 34, {1, 0, 1.0f});
                string2.destroy();
                exe::NativeString_FromInt(&string9, at<s32>(&string5, 12));
                string2.construct(pointer<char>(kText_USN_point_Text));
                exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(hudScoringScreen9->guiWidget_40, &string2, 1), hudScoringScreen3, &string9, 1);
                string2.destroy();
                string2.construct(pointer<char>(kText_USN_Text));
                exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(hudScoringScreen9->guiWidget_40, &string2, 1), hudScoringScreen3, kText_ingame_score_jap, 1);
                string2.destroy();
                HudScoringScreen* hudScoringScreen10 = nullptr;
                u32 value10 = 0u;
                s32 characters8{};
                s32 characters9{};
                s32 value11{};
                s32 length3{};
                s32 allocateBlock2{};
                String* string13{};
                HudScoringScreen* hudScoringScreen12{};
                s32 characters10{};
                for (;;) {
                    const s32 value_302 = hudScoringScreen9->field_30;
                    auto* hudScoringScreen11 = advance(hudScoringScreen9, 44);
                    at<s32>(&string, 8) = addressOf(hudScoringScreen10);
                    if (value_302 == 0) break;
                    const u32 value12 = (part<s32>(hudScoringScreen11->vtable, 8) - value_302) / 36;
                    if (value10 >= value12) break;
                    checked::checkIndex<36>(hudScoringScreen11, value10);
                    if (at<u8>(hudScoringScreen10, part<s32>(hudScoringScreen11->vtable, 4) + 20) == 0) break;
                    string.length = 0;
                    string.characters.address = 0;
                    checked::checkIndex<36>(hudScoringScreen11, value10);
                    const s32 value14 = part<s32>(hudScoringScreen11->vtable, 4);
                    auto* sizedStoragePool = value14 == 0 ? nullptr : pointer<SizedStoragePool>(part<s32>(hudScoringScreen11->vtable, 8) - value14);
                    do {
                        value11 = part<s32>(hudScoringScreen11->vtable, 4);
                        if (at<s32>(hudScoringScreen10, value11) == 0) {
                            if (string.length != 23) {
                                allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), 24, 1);
                                string.destroy();
                                string.characters.address = allocateBlock2;
                                string.length = 23;
                                pointer<char>(allocateBlock2)[23] = 0;
                            }
                            if (!string.characters) break;
                            length3 = string.length;
                            characters8 = string.characters.address;
                            characters9 = kText_FE_multi_lobby_normalai;
                        }
                        else {
                            checked::checkIndex<36>(hudScoringScreen11, value10);
                            string13 = pointer<String>(part<s32>(hudScoringScreen11->vtable, 4) + at<s32>(&string, 8));
                            if (&string == string13) break;
                            exe::NativeString_Resize(&string, string13->length, 1);
                            if (string13->length == 0) break;
                            length3 = string.length;
                            characters9 = string13->characters.address;
                            characters8 = string.characters.address;
                        }
                        std::memcpy(pointer<void>(characters8), pointer<void>(characters9), u32(length3));
                    } while (false);
                    auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(part<s32>(hudScoringScreen9->vtable, 20), 0);
                    checked::checkIndex<36>(hudScoringScreen11, value10);
                    callVirtual(cloneSubtree2, 11 /* AssignNodeName */, {exe::NativeString_FromInt(&string6, at<s32>(pointer<u8>(part<s32>(hudScoringScreen11->vtable, 4)), at<s32>(&string, 8) + 24))});
                    string6.destroy();
                    cloneSubtree2->field_D8 = at<s32>(pointer<u8>(part<s32>(hudScoringScreen9->vtable, 24)), 260);
                    exe::GuiListbox_InsertRow(part<s32>(hudScoringScreen9->vtable, 24), cloneSubtree2, 0, 0);
                    exe::GuiListbox_SelectRow(part<s32>(hudScoringScreen9->vtable, 24), cloneSubtree2);
                    callVirtual(cloneSubtree2, 13 /* SetVisible */, {1});
                    checked::checkIndex<36>(hudScoringScreen11, value10);
                    HudScoringScreen* hudScoringScreen13 = pointer<HudScoringScreen>(at<s32>(&string, 8));
                    at<s32>(&hudScoringScreen13->field_1C, part<s32>(hudScoringScreen11->vtable, 4) + 4) = addressOf(cloneSubtree2);
                    auto* resolvedPosition4 = exe::GuiWidget_GetResolvedPosition(cloneSubtree2, advance(&string10, 36));
                    string5.length = bitsOf(resolvedPosition4->x + 0.0f);
                    at<float>(&string5, 12) = resolvedPosition4->y + at<float>(&string, 12);
                    at<float>(&string2, 16) = 0.0f + resolvedPosition4->z;
                    string7.length = string5.length;
                    string7.characters.address = bitsOf(at<float>(&string5, 12));
                    at<float>(&string7, 8) = at<float>(&string2, 16);
                    exe::GuiWidget_SetResolvedPosition(cloneSubtree2, &string7);
                    at<float>(&string, 12) += 0.03f;
                    checked::checkIndex<36>(hudScoringScreen11, value10);
                    exe::NativeString_FromInt(&string8, at<s32>(hudScoringScreen13, part<s32>(hudScoringScreen11->vtable, 4) + 16));
                    string2.construct(pointer<char>(kText_Player_point_Text));
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree2, &string2, 1), hudScoringScreen11, &string8, 1);
                    string2.destroy();
                    checked::checkIndex<36>(hudScoringScreen11, value10);
                    do {
                        if (pointer<u8>(at<s32>(&hudScoringScreen13->field_1C, part<s32>(hudScoringScreen11->vtable, 4)))[9] == 0) {
                            characters10 = string.characters.address;
                            if (characters10 == 0 || exe::stricmp(characters10, kText_globals_newplayer) != 0) {
                                hudScoringScreen12 = pointer<HudScoringScreen>(addressOf(hudScoringScreen11) & 0xFFFFFF00u);
                                break;
                            }
                        }
                        hudScoringScreen12 = pointer<HudScoringScreen>((addressOf(hudScoringScreen11) & 0xFFFFFF00u) | 1);
                    } while (false);
                    string4.construct(pointer<char>(kText_Player_name_Text));
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree2, &string4, 1), hudScoringScreen12, &string, hudScoringScreen12);
                    string4.destroy();
                    string3.construct(pointer<char>(kText_Player_clan_Text));
                    HudScoringScreen* hudScoringScreen14 = pointer<HudScoringScreen>(at<s32>(&string5, 8));
                    auto* hudScoringScreen15 = advance(hudScoringScreen14, 44);
                    checked::checkIndex<36>(hudScoringScreen15, value10);
                    String* string14 = pointer<String>(part<s32>(hudScoringScreen15->vtable, 4) + at<s32>(&string, 8) + 8);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree2, &string3, 1), hudScoringScreen15, string14, 1);
                    string3.destroy();
                    string8.destroy();
                    string.destroy();
                    hudScoringScreen9 = pointer<HudScoringScreen>(at<s32>(&string5, 8));
                    ++value10;
                    hudScoringScreen10 = pointer<HudScoringScreen>(at<s32>(&string, 8) + 36);
                }
                string9.destroy();
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudScoringScreen_Enter), "auto_menu", "HudScoringScreen_Enter", GAME_MEMBER(HudScoringScreen_Enter)},
};
const bool installed = install(rows);
}  // namespace
}
