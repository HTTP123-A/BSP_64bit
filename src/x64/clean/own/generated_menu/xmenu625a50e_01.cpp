// xmenu625a50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu625a50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu625a50e {
namespace {
// 625A50
RewardsScreen* function_625A50(Object_1* self, RewardsScreen* rewardsScreen, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* result = exe::function_6230B0(arg5, self->field_8, arg3);
        exe::function_6243C0(result, self->field_8, self, rewardsScreen);
        self->field_8.address = addressOf(result);
    }
    rewardsScreen->field_0 = arg2;
    rewardsScreen->field_4 = arg3;
    return rewardsScreen;
}

// 625E40
Object_8* function_625E40(Object_7* self, Object_8* object, Object_7* object2, ProfileBonusRecord* profileBonusRecord, Object_7* object3, ProfileBonusRecord* profileBonusRecord2) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object3));
    if (profileBonusRecord != profileBonusRecord2) {
        auto* record1C = exe::STL_Copy_Record1C(profileBonusRecord2, self->profileBonusRecord_8, profileBonusRecord);
        auto* profileBonusRecord_8 = self->profileBonusRecord_8.get();
        for (auto* profileBonusRecord3 = record1C; profileBonusRecord3 != profileBonusRecord_8; profileBonusRecord3 += 7) {
            exe::ProfileBonusRecord_DestroyStrings(profileBonusRecord3);
        }
        self->profileBonusRecord_8.address = addressOf(record1C);
    }
    object->field_0.address = addressOf(object2);
    object->profileBonusRecord_4.address = addressOf(profileBonusRecord);
    return object;
}

// 626630
RewardsScreen* RewardsScreen_Construct(RewardsScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8 = kTable_BriefingScreen;
    self->field_C = kTable_BriefingScreen_;
    self->field_0 = kTable_RewardsScreen;
    self->field_8 = kText_Pgb;
    self->field_C = kTable_RewardsScreen_;
    self->field_10.address = 0;
    self->field_14.address = 0;
    self->field_28.length = 0;
    self->field_28.characters.address = 0;
    self->field_30.length = 0;
    self->field_30.characters.address = 0;
    exe::GuiScroller_Construct(&self->field_68);
    self->field_FC = 0;
    self->field_100 = 0;
    self->field_104 = 0;
    exe::GuiScroller_Construct(&self->field_128);
    exe::GuiScroller_Construct(&self->field_19C);
    self->field_220.field_4.address = 0;
    self->field_220.field_8 = 0;
    self->field_22C = 0;
    self->field_238.field_4.address = 0;
    self->field_238.field_8.address = 0;
    self->field_238.field_C = 0;
    self->field_248.field_4.address = 0;
    self->field_248.field_8.address = 0;
    self->field_248.field_C = 0;
    return self;
}

// 626770
void RewardsScreen_Destruct(RewardsScreen* self) {
    self->field_0 = kTable_RewardsScreen;
    self->field_8 = kText_Pgb;
    self->field_C = kTable_RewardsScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->page);
    exe::RewardsScreen_ReleaseSoundHandles(self);
    auto* child_4 = self->field_248.field_4.get();
    auto* object = &self->field_248;
    if (child_4) {
        exe::function_6243C0(child_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4.address = 0;
    object->field_8.address = 0;
    object->field_C = 0;
    auto* child_42 = self->field_238.field_4.get();
    auto* object2 = &self->field_238;
    if (child_42) {
        exe::function_6243C0(child_42, object2->field_8, object2, self);
        exe::free(object2->field_4);
    }
    object2->field_4.address = 0;
    object2->field_8.address = 0;
    object2->field_C = 0;
    exe::function_625A00(&self->field_220);
    const s32 value_FC = self->field_FC;
    if (value_FC != 0) exe::free(value_FC);
    self->field_FC = 0;
    self->field_100 = 0;
    self->field_104 = 0;
    self->field_30.destroy();
    self->field_28.destroy();
    auto* child_14 = self->field_14.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    self->field_8 = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

// 627660
Object_14* function_627660(Object_13* self, Object_14* object, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value{};
    s32 value_42{};
    s32 value2{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 96;
        if (value3 != 0) {
            checked::checkIteratorRange(value_4, value_8);
            checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value4 = (arg3 - value_4) / 96;
            value = value4;
            exe::STL_Vector_InsertN(self, arg2, arg3, 1, arg4);
            value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            value2 = value * 96 + value_42;
            checked::checkIteratorPoint(self, value2);
            object->field_4 = value2;
            object->field_0.address = addressOf(self);
            return object;
        }
    }
    value = 0;
    exe::STL_Vector_InsertN(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    value2 = value * 96 + value_42;
    checked::checkIteratorPoint(self, value2);
    object->field_4 = value2;
    object->field_0.address = addressOf(self);
    return object;
}

// 6277C0
void function_6277C0(s32 value) {
    Object_7* object = pointer<Object_7>(value + 188);
    auto* profileBonusRecord_8 = object->profileBonusRecord_8.get();
    checked::checkIteratorRange(object->profileBonusRecord_4.address, addressOf(profileBonusRecord_8));
    auto* profileBonusRecord_4 = object->profileBonusRecord_4.get();
    Object_8 local{};
    checked::checkIteratorRange(addressOf(profileBonusRecord_4), object->profileBonusRecord_8.address);
    exe::function_625E40(object, &local, object, profileBonusRecord_4, object, profileBonusRecord_8);
}

// 62A0B0
// to polish: 27 places without a name, block left with break, long
void RewardsScreen_BuildScoreRows(RewardsScreen* self) {
    auto* object = &self->field_220;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(object->field_4.address, value_8);
    auto* child_4 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), object->field_8);
    Object_16 local2{};
    exe::function_625980(object, &local2, object, child_4, object, value_8);
    auto* game2 = g_E188A8.get();
    s32 value_14 = game2->scoring + 4;
    Object_15 local{};
    local.field_14 = value_14;
    local.field_10 = exe::Game_GetEffectiveGameMode(game2);
    local.field_8 = 0;
    s32 value_82 = 0;
    String string{};
    struct { RewardsScoreRow part; u8 rest[16]; } rewardsScoreRow_{};
    RewardsScoreRow& rewardsScoreRow = rewardsScoreRow_.part;
    s32 value{};
    s32 value2{};
    s32 allocateBlock{};
    String* string2{};
    Object_21* object2{};
    s32 characters{};
    Object_21* object3{};
    Object_21* object4{};
    String* string3{};
    s32 length2{};
    String* string4{};
    Object_21* object5{};
    String* string5{};
    s32 length3{};
    s32 value3{};
    s32 length4{};
    s32 value4{};
    s32 allocateBlock2{};
    s32 allocateBlock3{};
    s32 length5{};
    s32 value5{};
    s32 allocateBlock4{};
    s32 characters2{};
    s32 value6{};
    SizedStoragePool* singleton{};
    s32 characters3{};
    s32 value7{};
    SizedStoragePool* singleton2{};
    s32 characters4{};
    s32 value8{};
    SizedStoragePool* singleton3{};
    s32 value9{};
    Object_18* object6{};
    void* entry_E08940{};
    s32 characters5{};
    s32 length6{};
    s32 value10{};
    Object_18* child_44{};
    Object_18* child_45{};
    Object_18* object8{};
    s32 value11{};
    Object_18* child_46{};
    Object_18* child_47{};
    s32 value12{};
    s32 value13{};
    s32 value14{};
    s32 value15{};
    Object_24* object9{};
    String* string6{};
    for (;;) {
        Object_23* object7 = pointer<Object_23>(at<s32>(g_E188A8, value_82 * 4 + 6348));
        if (object7 && object7->field_20 >= 0 && (object7->field_9 == 0 || object7->field_A != 0)) {
            rewardsScoreRow.name = 0;
            rewardsScoreRow.field_C = 0;
            rewardsScoreRow.clan = 0;
            rewardsScoreRow.field_14 = 0;
            rewardsScoreRow.field_20 = 0;
            rewardsScoreRow.field_28 = 0;
            rewardsScoreRow.field_2C = 0;
            rewardsScoreRow.field_30 = 0;
            rewardsScoreRow.field_34 = 0;
            rewardsScoreRow.field_38 = 0;
            rewardsScoreRow.field_3C = 0;
            rewardsScoreRow.field_40 = 0;
            rewardsScoreRow.field_44 = 0;
            rewardsScoreRow.field_48 = 0;
            rewardsScoreRow.field_4C = 0;
            rewardsScoreRow.score = 0;
            exe::function_627820(object, &rewardsScoreRow);
            exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow);
            Object_25* object10 = pointer<Object_25>(value_14 + value_82 * 644);
            auto* child_0 = object10->field_6C.field_4->field_0.get();
            local.field_C.address = addressOf(object10);
            auto* object11 = &object10->field_6C;
            local.field_0.address = addressOf(object11);
            local.field_4.address = addressOf(child_0);
            s32 value16 = 0;
            for (;;) {
                local2.field_4.address = object11->field_4.address;
                checked::checkIteratorOwner(local.field_0.address, addressOf(object11));
                if (local.field_4.get() == local2.field_4.get()) break;
                checked::checkIteratorNode(local.field_0.address, local.field_4.address);
                string4 = as<String>(advance(local.field_4.get(), 12));
                string.length = 0;
                string.characters.address = 0;
                string.assign(*string4);
                if (exe::ScoreTable_IsBadgeEarned(string.length, string.characters)) ++value16;
                exe::STL_NativeStringIntTree_IncrementIterator(&local);
            }
            do {
                if (object7->field_9 == 0) {
                    child_44 = object->field_4.get();
                    if (!child_44) {
                        value12 = 0;
                    }
                    else {
                        value11 = (object->field_8 - s32(addressOf(child_44))) / 96;
                        value12 = value11;
                    }
                    value15 = value12 - 1;
                    checked::checkIndex<96>(object, value15);
                    entry_E08940 = &object7->field_58;
                    string3 = as<String>(advance(object->field_4.get(), value15 * 96 + 8));
                    if (!entry_E08940) {
                        value4 = 0;
                    }
                    else {
                        value4 = s32(std::strlen(as<char>(entry_E08940)));
                    }
                    length4 = string3->length;
                    if (value4 != length4) {
                        if (value4 == 0) {
                            characters3 = string3->characters.address;
                            if (characters3 != 0) {
                                value7 = length4 + 1;
                                singleton2 = exe::SizedStoragePool_GetSingleton(value7);
                                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, value7, 1);
                            }
                            string3->characters.address = 0;
                            string3->length = 0;
                        }
                        else {
                            allocateBlock3 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(length4), value4 + 1, 1);
                            string3->destroy();
                            string3->characters.address = allocateBlock3;
                            string3->length = value4;
                            pointer<char>(allocateBlock3)[value4] = 0;
                        }
                    }
                    characters5 = string3->characters.address;
                    if (characters5 == 0) break;
                    length6 = string3->length;
                }
                else {
                    entry_E08940 = &object7->field_58;
                    if (u32(s32(std::strlen(as<char>(entry_E08940)))) <= 1u) entry_E08940 = table_E08940[object7->field_2C].get();
                    child_45 = object->field_4.get();
                    if (!child_45) {
                        value = 0;
                    }
                    else {
                        value14 = (object->field_8 - s32(addressOf(child_45))) / 96;
                        value = value14;
                    }
                    value2 = value - 1;
                    checked::checkIndex<96>(object, value2);
                    string5 = as<String>(advance(object->field_4.get(), value2 * 96 + 8));
                    if (!entry_E08940) {
                        value5 = 0;
                    }
                    else {
                        value5 = s32(std::strlen(as<char>(entry_E08940)));
                    }
                    length5 = string5->length;
                    if (value5 != length5) {
                        if (value5 == 0) {
                            characters4 = string5->characters.address;
                            if (characters4 != 0) {
                                value8 = length5 + 1;
                                singleton3 = exe::SizedStoragePool_GetSingleton(value8);
                                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, value8, 1);
                            }
                            string5->characters.address = 0;
                            string5->length = 0;
                        }
                        else {
                            allocateBlock4 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(length5), value5 + 1, 1);
                            string5->destroy();
                            string5->characters.address = allocateBlock4;
                            string5->length = value5;
                            pointer<char>(allocateBlock4)[value5] = 0;
                        }
                    }
                    characters5 = string5->characters.address;
                    if (characters5 == 0) break;
                    length6 = string5->length;
                }
                std::memcpy(pointer<void>(characters5), entry_E08940, u32(length6));
            } while (false);
            do {
                child_47 = object->field_4.get();
                if (object7->field_9 == 0) {
                    if (child_47) {
                        object8 = pointer<Object_18>((object->field_8 - s32(addressOf(child_47))) / 96);
                        child_47 = object8;
                    }
                    value13 = addressOf(advance(child_47, -1));
                    checked::checkIndex<96>(object, value13);
                    object3 = &object7->field_78;
                    string2 = as<String>(advance(object->field_4.get(), value13 * 96 + 16));
                    if (!object3) {
                        value3 = 0;
                    }
                    else {
                        object2 = advance(object3, 1);
                        for (;;) {
                            object5 = advance(object3, 1);
                            if (object3->field_0 == 0) break;
                            object3 = object5;
                        }
                        value3 = s32(addressOf(object5) - addressOf(object2));
                    }
                    length3 = string2->length;
                    if (value3 != length3) {
                        if (value3 == 0) {
                            characters2 = string2->characters.address;
                            if (characters2 != 0) {
                                value6 = length3 + 1;
                                singleton = exe::SizedStoragePool_GetSingleton(value6);
                                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value6, 1);
                            }
                            string2->characters.address = 0;
                            string2->length = 0;
                        }
                        else {
                            allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(length3), value3 + 1, 1);
                            string2->destroy();
                            string2->characters.address = allocateBlock2;
                            string2->length = value3;
                            pointer<char>(allocateBlock2)[value3] = 0;
                        }
                    }
                    characters = string2->characters.address;
                    if (characters == 0) break;
                    length2 = string2->length;
                    object4 = &object7->field_78;
                }
                else {
                    if (child_47) {
                        value9 = object->field_8 - s32(addressOf(child_47));
                        object6 = pointer<Object_18>(value9 / 96);
                        child_47 = object6;
                    }
                    value10 = addressOf(advance(child_47, -1));
                    checked::checkIndex<96>(object, value10);
                    child_46 = object->field_4.get();
                    object9 = pointer<Object_24>(value10 * 96);
                    string6 = as<String>(advance(object9, s32(addressOf(child_46)) + 16));
                    if (at<s32>(object9, s32(addressOf(child_46)) + 16) != 1) {
                        allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 2, 1);
                        string6->destroy();
                        string6->characters.address = allocateBlock;
                        string6->length = 1;
                        pointer<char>(allocateBlock)[1] = 0;
                    }
                    characters = string6->characters.address;
                    if (characters == 0) break;
                    length2 = string6->length;
                    object4 = pointer<Object_21>(game::exe::var::rdata::rdata_CE3A90);
                }
                std::memcpy(pointer<void>(characters), object4, u32(length2));
            } while (false);
            auto* child_410 = object->field_4.get();
            const s32 value_80 = object7->field_80;
            const s32 value_84 = object7->field_84;
            if (child_410) {
                Object_18* object12 = pointer<Object_18>((object->field_8 - s32(addressOf(child_410))) / 96);
                child_410 = object12;
            }
            const s32 value17 = addressOf(advance(child_410, -1));
            checked::checkIndex<96>(object, value17);
            auto* child_412 = object->field_4.get();
            Object_28* object13 = pointer<Object_28>(value17 * 96);
            at<s32>(object13, s32(addressOf(child_412))) = value_80;
            at<s32>(object13, s32(addressOf(child_412)) + 4) = value_84;
            auto* child_413 = object->field_4.get();
            const s32 value_9 = object7->field_9;
            if (child_413) {
                Object_18* object14 = pointer<Object_18>((object->field_8 - s32(addressOf(child_413))) / 96);
                child_413 = object14;
            }
            const s32 value18 = addressOf(advance(child_413, -1));
            checked::checkIndex<96>(object, value18);
            at<u8>(object->field_4, value18 * 96 + 92) = u8(value_9);
            auto* child_415 = object->field_4.get();
            const s32 value_28 = object7->field_28;
            if (child_415) {
                Object_18* object15 = pointer<Object_18>((object->field_8 - s32(addressOf(child_415))) / 96);
                child_415 = object15;
            }
            void* p = as<void>(advance(child_415, -1));
            checked::checkIndex<96>(object, addressOf(p));
            at<s32>(object->field_4, s32(addressOf(p)) * 96 + 24) = value_28;
            auto* child_417 = object->field_4.get();
            if (child_417) {
                Object_18* object16 = pointer<Object_18>((object->field_8 - s32(addressOf(child_417))) / 96);
                child_417 = object16;
            }
            void* p2 = as<void>(advance(child_417, -1));
            checked::checkIndex<96>(object, addressOf(p2));
            at<s32>(object->field_4, s32(addressOf(p2)) * 96 + 80) = local.field_C->field_1E0;
            auto* child_419 = object->field_4.get();
            if (child_419) {
                Object_18* object17 = pointer<Object_18>((object->field_8 - s32(addressOf(child_419))) / 96);
                child_419 = object17;
            }
            void* p3 = as<void>(advance(child_419, -1));
            checked::checkIndex<96>(object, addressOf(p3));
            at<s32>(object->field_4, s32(addressOf(p3)) * 96 + 52) = local.field_10;
            auto* child_421 = object->field_4.get();
            if (child_421) {
                Object_18* object18 = pointer<Object_18>((object->field_8 - s32(addressOf(child_421))) / 96);
                child_421 = object18;
            }
            void* p4 = as<void>(advance(child_421, -1));
            checked::checkIndex<96>(object, addressOf(p4));
            at<s32>(object->field_4, s32(addressOf(p4)) * 96 + 72) = value16;
            auto* game3 = g_E188A8.get();
            s32 value_90{};
            if (object7->field_20 == game3->localPlayer) {
                value_90 = exe::SessionFilter_ReadRankSetting(&game3->profile);
            }
            else {
                value_90 = object7->field_90;
            }
            auto* child_423 = object->field_4.get();
            if (child_423) {
                Object_18* object19 = pointer<Object_18>((object->field_8 - s32(addressOf(child_423))) / 96);
                child_423 = object19;
            }
            void* p5 = as<void>(advance(child_423, -1));
            checked::checkIndex<96>(object, addressOf(p5));
            value_14 = local.field_14;
            value_82 = local.field_8;
            at<s32>(object->field_4, s32(addressOf(p5)) * 96 + 88) = u8(value_90);
        }
        ++value_82;
        local.field_8 = value_82;
        if (value_82 >= 8) return;
    }
}

// 62A970
s32 RewardsScreen_FillRankPage(RewardsScreen* self) {
    callVirtual(self->guiWidget_25C.get(), 13 /* SetVisible */, {1});
    const s32 global_F88A30 = g_F88A30;
    String string{};
    part<u8>(string.length, 0) = u8(global_F88A30);
    String string2{};
    string2.construct(pointer<char>(kText_A_Text));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string2, 1);
    callVirtual(childByName, 13 /* SetVisible */, {string.length});
    string2.destroy();
    const s32 value = u8(global_F88A30) != 0 ? kText_globals_continue : kText_FE_pc_init_enter;
    string2.construct(pointer<char>(kText_B_Text));
    exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string2, 1), 0, value, 1);
    string2.destroy();
    checked::checkIterator(at<u32>(&self->field_238, 4) && u32(0) < u32(s32(at<u32>(&self->field_238, 8) - at<u32>(&self->field_238, 4)) >> 4));
    if (self->field_238.field_4->field_0 != 0) {
        exe::NativeString_Assign(&string2, kText_info_Text);
        exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string2, 1), 0, kText_FE_scoring_unlock_text, 1);
        string2.destroy();
        exe::NativeString_Assign(&string2, kText_rank_Icon);
        callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string2, 1), 13 /* SetVisible */, {0});
        string2.destroy();
        exe::NativeString_Assign(&string, kText_rank_Text);
        checked::checkIterator(at<u32>(&self->field_238, 4) && u32(0) < u32(s32(at<u32>(&self->field_238, 8) - at<u32>(&self->field_238, 4)) >> 4));
        void* p = &self->field_238.field_4->field_8;
        exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string, 1), 0, p, 1);
        string.destroy();
        exe::NativeString_Assign(&string2, kText_unit_Icon);
        callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string2, 1), 13 /* SetVisible */, {1});
        string2.destroy();
        exe::NativeString_Assign(&string, kText_unit_Icon);
        checked::checkIterator(at<u32>(&self->field_238, 4) && u32(0) < u32(s32(at<u32>(&self->field_238, 8) - at<u32>(&self->field_238, 4)) >> 4));
        auto* child_4 = self->field_238.field_4.get();
        auto* childByName2 = exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string, 1);
        exe::IconAtlas_ApplyById(g_E198AC->iconAtlas_70, child_4->field_4, childByName2);
        string.destroy();
        checked::checkIterator(at<u32>(&self->field_238, 4) && u32(0) < u32(s32(at<u32>(&self->field_238, 8) - at<u32>(&self->field_238, 4)) >> 4));
        return exe::function_6278D0(&self->field_248, self->field_238.field_4);
    }
    exe::NativeString_Assign(&string2, kText_info_Text);
    exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string2, 1), 0, kText_FE_scoring_rank_text, 1);
    string2.destroy();
    exe::NativeString_Assign(&string2, kText_rank_Icon);
    callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string2, 1), 13 /* SetVisible */, {1});
    string2.destroy();
    const s32 value2 = exe::SessionFilter_ReadRankSetting(&g_E188A8->profile) - 1;
    string.length = value2;
    string2.length = 0;
    auto* string4 = value2 > 0 ? &string : &string2;
    const s32 length2 = string4->length;
    exe::NativeString_Assign(&string2, kText_rank_Icon);
    callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string2, 1), 34, {length2, 0, 1.0f});
    string2.destroy();
    exe::NativeString_Assign(&string2, kText_rank_Text);
    const s32 entry_E08E00 = table_E08E00[length2];
    exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string2, 1), 0, entry_E08E00, 1);
    string2.destroy();
    String string3{};
    exe::NativeString_Assign(&string3, kText_unit_Icon);
    callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_25C, &string3, 1), 13 /* SetVisible */, {0});
    const s32 characters = string3.characters.address;
    if (characters == 0) return characters;
    const s32 value3 = string3.length + 1;
    auto* singleton = exe::SizedStoragePool_GetSingleton(value3);
    const s32 returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value3, 1);
    return returnBlock;
}

// 62B3B0
// to polish: 5 places without a name, block left with break
void RewardsScreen_HandleGuiEvent(RewardsScreen* self, Object_31* object) {
    if (callVirtual<s32>(object, 23) == 3) {
        callVirtual(object, 19, {1.0f});
        auto* child_F0 = object->field_F0.get();
        if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E196AC);
        if (*child_F0 == 162) {
            exe::RewardsScreen_Continue(advance(self, -12));
        }
        else {
            auto* child_F02 = object->field_F0.get();
            if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E196AC);
            if (*child_F02 == 165) {
                if (self->field_4C == 1) {
                    auto* rewardsScreen = advance(self, -12);
                    if (exe::RewardsScreen_IsSelectedEntryFlagged(rewardsScreen)) {
                        auto* xenonSystemManager = g_F8ABE8.get();
                        const u64 result = exe::function_61D710(rewardsScreen);
                        exe::function_A4D440(exe::XenonSystemManager_GetActiveUserSlot(xenonSystemManager), u32(result), u32(result >> 32));
                    }
                }
            }
            else {
                auto* child_F03 = object->field_F0.get();
                if (!child_F03) child_F03 = pointer<u8>(game::exe::var::data::data_E196AC);
                if (*child_F03 == 167 && self->field_4C == 1 && callVirtual<bool>(g_F8A2FC.get(), 102)) {
                    auto* xenonSystemManager2 = g_F8ABE8.get();
                    auto* rewardsScreen2 = advance(self, -12);
                    const u64 result2 = exe::function_61D710(rewardsScreen2);
                    const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(xenonSystemManager2);
                    if (activeXuid != result2) {
                        auto* xenonSystemManager3 = g_F8ABE8.get();
                        const u64 result3 = exe::function_61D710(rewardsScreen2);
                        exe::function_A4D470(exe::XenonSystemManager_GetActiveUserSlot(xenonSystemManager3), u32(result3), u32(result3 >> 32));
                    }
                }
            }
        }
    }
    else {
        do {
            if (object == self->field_B8.get()) {
                exe::GuiScroller_SetAutoScroll(&self->previousArrow, 1, s32(floatBits(0.004f)), 1);
            }
            else if (object == self->field_BC.get()) {
                exe::GuiScroller_SetAutoScroll(&self->previousArrow, 2, s32(floatBits(0.004f)), 1);
            }
            else {
                GuiScroller* guiScroller{};
                if (object == self->field_C0.get()) {
                    guiScroller = &self->previousArrow;
                }
                else {
                    if (object == self->field_54.get()) {
                        exe::RewardsScreen_StepPage(advance(self, -12), 1);
                        break;
                    }
                    if (object == self->field_50.get()) {
                        exe::RewardsScreen_StepPage(advance(self, -12), -1);
                        break;
                    }
                    if (object == self->field_110.get()) {
                        exe::GuiScroller_SetAutoScroll(&self->field_11C, 1, s32(floatBits(0.004f)), 1);
                        break;
                    }
                    if (object == self->field_114.get()) {
                        exe::GuiScroller_SetAutoScroll(&self->field_11C, 2, s32(floatBits(0.004f)), 1);
                        break;
                    }
                    if (object == self->field_118.get()) {
                        guiScroller = &self->field_11C;
                    }
                    else {
                        if (object == self->field_184.get()) {
                            exe::GuiScroller_SetAutoScroll(&self->field_190, 1, s32(floatBits(0.004f)), 1);
                            break;
                        }
                        if (object == self->field_188.get()) {
                            exe::GuiScroller_SetAutoScroll(&self->field_190, 2, s32(floatBits(0.004f)), 1);
                            break;
                        }
                        if (object != self->field_18C.get()) break;
                        guiScroller = &self->field_190;
                    }
                }
                exe::GuiScroller_BeginThumbDrag(guiScroller);
            }
        } while (false);
        if (callVirtual<s32>(object, 23) == 6) {
            callVirtual(object, 34, {2, 0, 1.0f});
        }
        else if (callVirtual<s32>(object, 23) == 18) callVirtual(object, 33, {2});
    }
}

// 636E00
void HudSceneInitScreen_Destruct(HudSceneInitScreen* self) {
    auto* callbackOwner = &self->field_8;
    self->field_0 = kTable_HudSceneInitScreen;
    callbackOwner->field_0 = kTable_HudSceneInitScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->page);
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

// 636E80
bool HudSceneInitScreen_Update(HudSceneInitScreen* self, u32) {
    const s32 value_28 = self->field_28;
    Object_35 local{};
    local.field_0 = self->messageColour;
    const s32 value_2C = self->field_2C;
    local.field_4 = value_28;
    const s32 value_30 = self->field_30;
    local.field_8 = value_2C;
    local.field_C = floatOf(value_30);
    const float clock = g_E188A8->clock;
    auto* message = self->message.get();
    local.field_C = std::fabs(float(std::sin(double(clock + clock)))) * 0.75f + 0.25f;
    callVirtual(message, 20 /* SetColor */, {&local});
    return exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 11);
}

// 637080
// to polish: block left with break
Game* HudSceneInitScreen_Enter(HudSceneInitScreen* self) {
    String string{};
    string.length = 0;
    auto* game2 = g_E188A8.get();
    const s32 value = game2->sessionMode != 0 && game2->paused == 0 ? kText_ingame_init_waitothers : kText_FE_pc_init_start;
    String string3{};
    void* assign{};
    do {
        exe::GuiText_SetLocalisedCString(self->message, 0, value, 1);
        callVirtual(self->page.get(), 13 /* SetVisible */, {1});
        s32 global_E08784 = g_E08784;
        if (global_E08784 != 0) {
            const u32 value2 = g_E08788 - global_E08784 >> 3;
            if (value2 != 0u) {
                const u32 global_E0877C = g_E0877C;
                checked::checkIterator(global_E0877C < value2);
                assign = pointer<void>(global_E08784 + s32(global_E0877C * 8));
                break;
            }
        }
        assign = pointer<void>(exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty)));
        string.length = 1;
    } while (false);
    String string2{};
    string2.construct(pointer<char>(kText_hint_Text));
    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->page, &string2, 1), 0, assign, 1);
    string2.destroy();
    if (part<u8>(string.length, 0) & 1) string3.destroy();
    string2.construct(pointer<char>(kText_bg_Group));
    auto* childByName = exe::GuiWidget_FindChildByName(self->page, &string2, 1);
    string2.destroy();
    string.construct(pointer<char>(kText_title_Text));
    auto* childByName2 = exe::GuiWidget_FindChildByName(childByName, &string, 1);
    string.destroy();
    exe::GuiText_SetLocalisedSource(childByName2, 0, game::exe::var::data::missionTitle, 1);
    string3.construct(pointer<char>(kText_frameFlag_Icon));
    auto* childByName3 = exe::GuiWidget_FindChildByName(childByName, &string3, 1);
    callVirtual(childByName3, 34, {g_E08798 != 0, 0, 1.0f});
    string3.destroy();
    string3.construct(pointer<char>(kText_loadingLogo_FrameBox));
    auto* childByName4 = exe::GuiWidget_FindChildByName(childByName, &string3, 1);
    string3.destroy();
    string.length = bitsOf(childByName2->width / 9.6e+02f);
    const float length2 = floatOf(string.length);
    String string4{};
    String* string5{};
    if (length2 > 0.26666666666666666) {
        string.length = bitsOf(length2);
        auto* size = exe::GuiWidget_GetSize(childByName4);
        string2.characters.address = bitsOf(size->field_4);
        string2.length = bitsOf(floatOf(string.length) + 0.26666667f);
        string5 = &string2;
    }
    else {
        auto* size2 = exe::GuiWidget_GetSize(childByName4);
        const float x_4 = size2->field_4;
        string4.length = bitsOf(0.53333336f);
        string4.characters.address = bitsOf(x_4);
        string5 = &string4;
    }
    callVirtual(childByName4, 22 /* SetSizeAndRebuild */, {string5});
    auto* game3 = g_E188A8.get();
    if (game3->sessionMode == 0 || game3->paused != 0) return game3;
    auto* frontEndScreen = g_E19698.get();
    frontEndScreen->field_4 = 1;
    frontEndScreen->field_5 = 1;
    exe::FrontEndScreen_CommitVisibility(frontEndScreen);
    auto* result = callVirtual<Game*>(frontEndScreen, 6 /* BaseEnter */);
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_625A50), "auto_menu", "function_625A50", GAME_MEMBER(function_625A50)},
    {EXE_ROW(fn::menu::fn_625E40), "auto_menu", "function_625E40", GAME_MEMBER(function_625E40)},
    {EXE_ROW(fn::other::BSP_RewardsScreen_Construct), "auto_menu", "RewardsScreen_Construct", GAME_MEMBER(RewardsScreen_Construct)},
    {EXE_ROW(fn::other::BSP_RewardsScreen_Destruct), "auto_menu", "RewardsScreen_Destruct", GAME_MEMBER(RewardsScreen_Destruct)},
    {EXE_ROW(fn::menu::function_627660), "auto_menu", "function_627660", GAME_MEMBER(function_627660)},
    {EXE_ROW(fn::menu::fn_6277C0), "auto_menu", "function_6277C0", GAME_MEMBER(function_6277C0)},
    {EXE_ROW(fn::other::BSP_RewardsScreen_BuildScoreRows), "auto_menu", "RewardsScreen_BuildScoreRows", GAME_MEMBER(RewardsScreen_BuildScoreRows)},
    {EXE_ROW(fn::other::BSP_RewardsScreen_FillRankPage), "auto_menu", "RewardsScreen_FillRankPage", GAME_MEMBER(RewardsScreen_FillRankPage)},
    {EXE_ROW(fn::menu::RewardsScreen_HandleGuiEvent), "auto_menu", "RewardsScreen_HandleGuiEvent", GAME_MEMBER(RewardsScreen_HandleGuiEvent)},
    {EXE_ROW(fn::hud::BSP_HudSceneInitScreen_Destruct), "auto_menu", "HudSceneInitScreen_Destruct", GAME_MEMBER(HudSceneInitScreen_Destruct)},
    {EXE_ROW(fn::menu::HudSceneInitScreen_Update), "auto_menu", "HudSceneInitScreen_Update", GAME_MEMBER(HudSceneInitScreen_Update)},
    {EXE_ROW(fn::menu::HudSceneInitScreen_Enter), "auto_menu", "HudSceneInitScreen_Enter", GAME_MEMBER(HudSceneInitScreen_Enter)},
};
extern "C" const x32::Fn k3a_0062A970 = GAME_MEMBER(RewardsScreen_FillRankPage); extern "C" void k3_0062A970(x32::Cpu& c) { k3a_0062A970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00625A50 = GAME_MEMBER(function_625A50); extern "C" void k3_00625A50(x32::Cpu& c) { k3a_00625A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00625E40 = GAME_MEMBER(function_625E40); extern "C" void k3_00625E40(x32::Cpu& c) { k3a_00625E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00626630 = GAME_MEMBER(RewardsScreen_Construct); extern "C" void k3_00626630(x32::Cpu& c) { k3a_00626630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006277C0 = GAME_MEMBER(function_6277C0); extern "C" void k3_006277C0(x32::Cpu& c) { k3a_006277C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0062A0B0 = GAME_MEMBER(RewardsScreen_BuildScoreRows); extern "C" void k3_0062A0B0(x32::Cpu& c) { k3a_0062A0B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
