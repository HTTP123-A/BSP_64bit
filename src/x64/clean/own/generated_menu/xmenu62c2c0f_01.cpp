// xmenu62c2c0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/menu/objective_pages.h"   // 25.12: objectives of more than one line, rows and frames follow
#include "xmenu62c2c0f_calls.h"

namespace game::xmenu62c2c0f {
namespace {
// The exe checks the range of a vector it empties (first <= last) before it erases it; a made-up vector stops the game in _invalid_parameter_noinfo.
void checkRange(s32 first, s32 last) {
    if (u32(first) > u32(last)) call(::game::exe::fn::crt::invalidParameter, 0);
}

// 62C2C0
// to polish: 956 places without a name, block left with break, long
void RewardsScreen_Enter(RewardsScreen* self) {
    struct { String part; u8 rest[68]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 12) = 0;
    auto* object_17 = g_F8A2FC.get();
    at<s32>(&string2, 64) = addressOf(self);
    if (object_17 && callVirtual<bool>(object_17, 102)) callVirtual(g_F8A2FC.get(), 22);
    self->arrowTime = float(0.0);
    (&self->field_238)[32] = 0;
    callVirtual(pointer<void>(at<s32>(&self->field_238, 36)), 13, {0});
    const s32 value = at<s32>(&self->field_238, 8);
    auto* p = &self->field_238;
    const s32 value2 = at<s32>(p, 4);
    Object_6 local2{};
    checked::checkIteratorRange(value2, value);
    checked::checkIteratorRange(value2, at<u32>(p, 8));
    exe::function_625A50(p, &local2, p, value2, p, value);
    const s32 value3 = at<s32>(&self->field_238, 24);
    auto* p2 = &self->field_238 + 16;
    const s32 value4 = at<s32>(p2, 4);
    checked::checkIteratorRange(value4, value3);
    checked::checkIteratorRange(value4, at<u32>(p2, 8));
    exe::function_625A50(p2, &local2, p2, value4, p2, value3);
    const s32 commitRecord = exe::MissionScoring_GetCommitRecord(g_E188A8);
    const bool yes = at<float>(pointer<String>(commitRecord), 12) == 0.0;
    self->field_18 = yes;
    auto* missionScoring = g_E188A8.get();
    auto* index = exe::STL_MissionScoreMap_Index(missionScoring->field_6B4, &missionScoring->field_2198);
    auto* missionTreeScreen_5C = g_E198AC->missionTreeScreen_5C.get();
    at<s32>(&string2, 36) = addressOf(index);
    Object_7 local3{};
    local3.missionRecord_C.address = addressOf(exe::MissionTreeScreen_GetSelectedMission(missionTreeScreen_5C));
    s32 commitRecord2 = exe::MissionScoring_GetCommitRecord(g_E188A8);
    at<s32>(&string2, 16) = commitRecord2;
    const bool isCompleted = exe::MissionScore_IsCompleted(index);
    auto* string5 = &g_E188A8->field_2198;
    auto* string6 = &self->field_28;
    at<u8>(&string2, 11) = isCompleted;
    string6->assign(*string5);
    auto* string7 = &g_E188A8->field_2198;
    auto* string8 = &self->field_30;
    string8->assign(*string7);
    self->saveSlot = pointer<String>(commitRecord2)->length != 0;
    self->field_24 = 0;
    self->field_25 = 0;
    self->field_27 = 0;
    self->field_1C = 0;
    self->field_1D = 0;
    struct { Object_9 part; u8 rest[12]; } local5_{};
    Object_9& local5 = local5_.part;
    if (self->leaving != 0) {
        exe::NativeString_Assign(&local5.field_640, s32(game::exe::var::strings::empty));
        exe::FrontEndFrame_Select(0, 0, 0, &local5.field_640);
        local5.field_640.destroy();
        return;
    }
    struct { String part; u8 rest[16]; } string3_{};
    String& string3 = string3_.part;
    u32 local7[2]{};
    if (self->field_18 == 0) {
        exe::NativeString_Assign(&string2, kText_RANK);
        const s32 namedCounter = exe::Profile_GetNamedCounter(&g_E188A8->field_650, &string2);
        string2.destroy();
        exe::Rewards_EvaluateRankAward(&g_E188A8->field_650, 0);
        exe::NativeString_Assign(&string2, kText_RANK);
        const s32 namedCounter2 = exe::Profile_GetNamedCounter(&g_E188A8->field_650, &string2);
        const s32 characters = string2.characters.address;
        const bool yes2 = namedCounter != namedCounter2;
        if (characters != 0) {
            const s32 value5 = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(value5);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value5, 1);
        }
        if (yes2) {
            local5.field_C0C.length = 0;
            local5.field_C0C.characters.address = 0;
            const s32 value6 = addressOf(&self->field_238);
            exe::function_6278D0(value6, &local5.field_C04);
            local5.field_C0C.destroy();
            const s32 value7 = at<s32>(pointer<char>(value6), 4);
            const s32 value8 = value7 != 0 ? at<s32>(pointer<char>(value6), 8) - value7 >> 4 : 0;
            *exe::function_61C960(value6, value8 - 1) = 0;
        }
        auto* missionScoring2 = g_E188A8.get();
        if (!missionScoring2->items_18CC[454]) {
            const bool hasUnseenUnlock = exe::PlayerProfile_HasUnseenUnlock(&missionScoring2->field_650);
            self->field_24 = hasUnseenUnlock;
            if (hasUnseenUnlock) {
                auto* missionScoring3 = g_E188A8.get();
                s32 length2 = addressOf(&missionScoring3->field_6C0 + 12);
                string2.characters.address = at<s32>(pointer<u8>(at<s32>(&missionScoring3->field_6C0, 16)), 0);
                string2.length = length2;
                u8* result{};
                s32 value10{};
                s32 value11{};
                s32 value12{};
                s32 value9{};
                for (;;) {
                    auto* missionScoring4 = g_E188A8.get();
                    const s32 value13 = at<s32>(&missionScoring4->field_6C0, 16);
                    checked::checkIteratorOwner(length2, addressOf(&missionScoring4->field_6C0) + 12);
                    if (addressOf(string2.characters.get()) == u32(value13)) break;
                    auto* missionScoring5 = g_E188A8.get();
                    const s32 value14 = at<s32>(&missionScoring5->field_6C0, 4);
                    const s32 value15 = addressOf(&missionScoring5->field_6C0);
                    checked::checkIteratorNode(string2.length, string2.characters.address);
                    const s32 value16 = string2.characters.address + 12;
                    at<s32>(&string2, 20) = value16;
                    auto* find = exe::NativeStringSet_Find(&g_E188A8->field_6C0, local7, value16);
                    checked::checkIteratorOwner(at<u32>(find, 0), value15);
                    if (find->field_4 == value14) {
                        s32 collectVehicleUnlocks = exe::RewardsScreen_CollectVehicleUnlocks(self, value15, exe::function_61E350(&string2), 1);
                        if (collectVehicleUnlocks != 0) {
                            if (collectVehicleUnlocks > 0) {
                                for (;;) {
                                    local5.field_B8C.length = 0;
                                    local5.field_B8C.characters.address = 0;
                                    value9 = addressOf(&self->field_238);
                                    exe::function_6278D0(value9, &local5.field_B84);
                                    local5.field_B8C.destroy();
                                    value10 = at<s32>(pointer<char>(value9), 4);
                                    value11 = value10 != 0 ? at<s32>(pointer<char>(value9), 8) - value10 >> 4 : 0;
                                    result = exe::function_61C960(value9, value11 - 1);
                                    value12 = collectVehicleUnlocks - 1;
                                    *result = 1;
                                    if (collectVehicleUnlocks == 1) break;
                                    collectVehicleUnlocks = value12;
                                }
                            }
                            checked::checkIterator(u32(string2.characters.address) != at<u32>(string2.length, 4));
                            exe::RewardsScreen_CollectVehicleUnlocks(self, 0, at<s32>(&string2, 20), 0);
                        }
                    }
                    exe::RawStringTree_Increment(&string2);
                    length2 = string2.length;
                }
            }
            exe::Profile_FlushPendingUnlocks(&g_E188A8->field_650);
            const bool advanceToNextMission = exe::MissionTree_AdvanceToNextMission(g_E198AC->missionTreeScreen_5C);
            self->field_27 = advanceToNextMission;
            if (advanceToNextMission) {
                exe::NativeString_AssignHeader(&self->field_30, exe::PlayerProfile_CopyMissionId68(&g_E188A8->field_650, &local5.field_740));
                local5.field_740.destroy();
            }
            if (self->saveSlot != 0) {
                const bool yes3 = self->field_27 != 0 && at<u8>(&string2, 11) == 0;
                const s32 value17 = at<u8>(&string2, 11);
                self->field_25 = yes3;
                if (value17 == 0 && exe::MissionTreeScreen_IsGroupCompleted(g_E198AC->missionTreeScreen_5C, &self->field_28)) self->field_1C = 1;
            }
        }
        const s32 value18 = at<s32>(&string2, 16);
        s32 characters2 = at<s32>(pointer<u8>(at<s32>(pointer<String>(value18), 112)), 0);
        commitRecord2 = value18 + 108;
        at<s32>(&string3, 16) = commitRecord2;
        string2.characters.address = characters2;
        string2.length = commitRecord2;
        s32 value19 = commitRecord2;
        s32 value20{};
        s32 value21{};
        s32 value22{};
        s32 value23{};
        s32 value24{};
        for (;;) {
            const s32 characters3 = pointer<String>(value19)->characters.address;
            checked::checkIteratorOwner(commitRecord2, value19);
            if (characters2 == characters3) break;
            checked::checkIteratorNode(commitRecord2, characters2);
            const s32 value25 = characters2 + 12;
            at<s32>(&string2, 20) = value25;
            if (exe::NativeString_HasPrefixAt(value25, kText_RANK_SR, 0)) {
                checked::checkIterator(u32(characters2) != at<u32>(commitRecord2, 4));
                const s32 collectVehicleUnlocks2 = exe::RewardsScreen_CollectVehicleUnlocks(self, characters2, value25, 1);
                if (collectVehicleUnlocks2 != 0) {
                    if (collectVehicleUnlocks2 > 0) {
                        at<s32>(&string2, 68) = collectVehicleUnlocks2;
                        do {
                            local5.field_BEC.length = 0;
                            local5.field_BEC.characters.address = 0;
                            characters2 = addressOf(&self->field_238);
                            exe::function_6278D0(characters2, &local5.field_BE4);
                            local5.field_BEC.destroy();
                            value23 = at<s32>(pointer<char>(characters2), 4);
                            value20 = value23 != 0 ? at<s32>(pointer<char>(characters2), 8) - value23 >> 4 : 0;
                            value22 = value20 - 1;
                            checked::checkIterator(value23 != 0 && u32(value22) < u32(s32(at<u32>(characters2, 8) - u32(value23)) >> 4));
                            value24 = at<s32>(pointer<char>(characters2), 4);
                            value21 = at<s32>(&string2, 68);
                            at<s32>(&string2, 68) = value21 - 1;
                            at<u8>(pointer<String>(value24), s32(u32(value22) * 16)) = 1;
                        } while (value21 != 1);
                    }
                    checked::checkIterator(u32(string2.characters.address) != at<u32>(string2.length, 4));
                    exe::RewardsScreen_CollectVehicleUnlocks(self, characters2, at<s32>(&string2, 20), 0);
                }
            }
            exe::STL_NativeStringIntTree_IncrementIterator(&string2);
            characters2 = string2.characters.address;
            commitRecord2 = string2.length;
            value19 = at<s32>(&string3, 16);
        }
    }
    const s32 value26 = at<s32>(&self->field_238, 4);
    if (value26 != 0 && at<s32>(&self->field_238, 8) - value26 >> 4 != 0) (&self->field_238)[32] = 1;
    exe::NativeString_Assign(&local5.field_650, kText_backgrnd_Icon);
    auto* childByName = exe::GuiWidget_FindChildByName(self->page, &local5.field_650, 1);
    callVirtual(childByName, 34, {self->saveSlot == 0, 0, 1.0f});
    local5.field_650.destroy();
    exe::NativeString_Assign(&local5.field_660, kText_back_Icon);
    auto* childByName2 = exe::GuiWidget_FindChildByName(at<s32>(&self->field_238, 36), &local5.field_660, 1);
    callVirtual(childByName2, 34, {self->saveSlot == 0, 0, 1.0f});
    local5.field_660.destroy();
    auto* missionScoring6 = g_E188A8.get();
    if (part<u8>(missionScoring6->items_18CC, 1559) == 0 && !missionScoring6->items_18CC[454]) {
        self->field_58 = (self->saveSlot != 0 ? -2 : 0) + 2;
        g_E08C88 = self->saveSlot;
        g_E08C89 = 0;
    }
    else {
        self->field_58 = 1;
        g_E08C88 = 0;
        g_E08C89 = 1;
    }
    const s32 value_58 = self->field_58;
    Object_5 local{};
    if (value_58 == 0) {
        exe::NativeString_Assign(&local5.field_674, kText_debriefing_Clipbox);
        auto* childByName3 = exe::GuiWidget_FindChildByName(self->guiWidget_40, &local5.field_674, 1);
        local5.field_674.destroy();
        exe::NativeString_Assign(&local5.field_694, kText_congrat1_Text);
        exe::NativeString_Assign(&local5.field_684, kText_move_Group);
        const s32 value27 = addressOf(advance(local3.missionRecord_C.get(), 56));
        exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(exe::GuiWidget_FindChildByName(childByName3, &local5.field_684, 1), &local5.field_694, 1), 10, value27, 1);
        local5.field_684.destroy();
        local5.field_694.destroy();
        exe::NativeString_Assign(&local5.field_6B4, kText_congrat1_Text);
        exe::NativeString_Assign(&local5.field_6A4, kText_move_Group);
        at<float>(&string2, 20) = exe::TextContext_GetNormalizedTextHeight(exe::GuiWidget_FindChildByName(exe::GuiWidget_FindChildByName(childByName3, &local5.field_6A4, 1), &local5.field_6B4, 1));
        local5.field_6A4.destroy();
        local5.field_6B4.destroy();
        at<float>(&string2, 20) = float(double(at<float>(&string2, 20)) - self->field_D0);
        exe::GuiScroller_SetScrollRange(&self->field_68, at<s32>(&string2, 20));
        exe::NativeString_Assign(&local5.field_6C4, kText_rank_Icon);
        auto* childByName4 = exe::GuiWidget_FindChildByName(self->guiWidget_40, &local5.field_6C4, 1);
        local5.field_6C4.destroy();
        const s32 value28 = exe::SessionFilter_ReadRankSetting(&g_E188A8->field_650) - 1;
        local5.field_628.field_0 = value28;
        local5.field_634.field_0 = 0;
        auto* object = value28 > 0 ? &local5.field_628 : &local5.field_634;
        callVirtual(childByName4, 34, {part<u16>(object->field_0, 0), 0, 1.0f});
        exe::NativeString_Assign(&local5.field_6D4, kText_info_Group);
        auto* childByName5 = exe::GuiWidget_FindChildByName(self->guiWidget_40, &local5.field_6D4, 1);
        local5.field_6D4.destroy();
        exe::NativeString_Assign(&local5.field_518, kText_time_value_Text);
        auto* childByName6 = exe::GuiWidget_FindChildByName(childByName5, &local5.field_518, 1);
        local5.field_518.destroy();
        exe::GuiText_SetLocalisedSource(childByName6, -1, exe::Text_FormatPlayTime(&local5.field_938, childByName5, exe::HudDigitGauge_RoundValue(at<s32>(pointer<u8>(at<s32>(&string2, 16)), 12))), 1);
        as<String>(&local5.field_938)->destroy();
        exe::NativeString_Assign(&local5.field_80, kText_score_value_Text);
        auto* childByName7 = exe::GuiWidget_FindChildByName(childByName5, &local5.field_80, 1);
        local5.field_80.destroy();
        const s32 value29 = at<s32>(&string2, 16);
        exe::GuiText_SetLocalisedSource(childByName7, -1, exe::NativeString_FromInt(&local5.field_8C8, at<s32>(pointer<String>(value29), 480)), 1);
        local5.field_8C8.destroy();
        exe::NativeString_Assign(&local5.field_528, kText_medal_Icon);
        auto* childByName8 = exe::GuiWidget_FindChildByName(self->guiWidget_40, &local5.field_528, 1);
        local5.field_528.destroy();
        if (self->saveSlot == 0) {
            callVirtual(childByName8, 13 /* SetVisible */, {0});
        }
        else {
            callVirtual(childByName8, 13 /* SetVisible */, {1});
            auto* object2 = pointer<Object_27>(u32(at<s32>(pointer<String>(value29), 4)) - 1u);   // by hand: the number of the medal, 0 = none; no address (it went through the check of a pointer at 0 and 1)
            local5.field_188.field_0.address = addressOf(object2);
            local5.field_3DC.field_0.address = 0;
            auto* object3 = s32(addressOf(object2)) > 0 ? &local5.field_188 : &local5.field_3DC;
            callVirtual(childByName8, 34, {part<u16>(object3->field_0, 0), 0, 1.0f});
        }
        if (self->field_10 == 0) {
            exe::NativeString_Assign(&string2, exe::GameSettings_GetVoiceLanguageName(game::exe::var::settingsObject, -1));
            const s32 assign = exe::NativeString_Assign(&local5.field_918, kText_streamed_dialogs);
            const s32 concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&local5.field_908, kText_sound_messages), &local5.field_8F8, &string2), &local5.field_8E8, assign);
            const s32 concat2 = exe::NativeString_Concat(concat, &local5.field_8D8, advance(local3.missionRecord_C.get(), 80));
            exe::FileStore_RequestFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), concat2, kFunction_RewardsScreen_PlayAndRemoveFile);
            local5.field_8D8.destroy();
            local5.field_8E8.destroy();
            local5.field_8F8.destroy();
            local5.field_908.destroy();
            local5.field_918.destroy();
            string2.destroy();
        }
    }
    else if (value_58 == 1) {
        exe::NativeString_Assign(&local5.field_90, kText_time_value_Text);
        const s32 formatPlayTime = exe::Text_FormatPlayTime(&local5.field_928, -1, exe::HudDigitGauge_RoundValue(at<s32>(pointer<u8>(at<s32>(&string2, 16)), 12)));
        exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->guiWidget_44, &local5.field_90, 1), commitRecord2, formatPlayTime, 1);
        as<String>(&local5.field_928)->destroy();
        local5.field_90.destroy();
        part<s32>(self->items_22F, 1) = 0;
        part<s32>(self->items_22F, 5) = 0;
        exe::GuiListbox_ClearRows(self->guiListbox_D4);
        exe::GuiListbox_SetListener(self->guiListbox_D4, 0);
        exe::RewardsScreen_BuildScoreRows(self);
        const s32 value_228 = self->field_228;
        const s32 value30 = addressOf(&self->field_220);
        const s32 characters4 = pointer<String>(value30)->characters.address;
        checked::checkIteratorRange(characters4, value_228);
        checked::checkIteratorRange(characters4, at<u32>(value30, 8));
        checked::checkIterator(u32(value30) == addressOf(&self->field_220));
        const s32 value31 = (value_228 - characters4) / 96;
        exe::STL_RewardsScoreRows_Sort(characters4, value_228, value31);
        auto* missionScoring7 = g_E188A8.get();
        const s32 value_614 = missionScoring7->field_614;
        const s32 value32 = at<s32>(&string2, 16);
        at<s32>(&string3, 20) = 0;
        if (value_614 == 7) {
            const s32 value33 = pointer<String>(value32)->length != 0 ? kText_FE_rewards_missioncompleted : kText_FE_rewards_missionfailed;
            s32 global_E196C0 = g_E196C0;
            checked::checkIterator(global_E196C0 != 0 && u32(s32(u32(g_E196C4) - u32(global_E196C0)) >> 3) > 1u);
            exe::NativeString_AssignCString(global_E196C0 + 8, value33);
            exe::NativeString_Assign(&local5.field_538, kText_END_Text);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->guiWidget_44, &local5.field_538, 1), value30, value32 + 596, 1);
            local5.field_538.destroy();
            exe::NativeString_Assign(&local5.field_A0, kText_END_Text);
            callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_44, &local5.field_A0, 1), 13 /* SetVisible */, {1});
            local5.field_A0.destroy();
            exe::NativeString_Assign(&local5.field_548, kText_USA_Text);
            callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_44, &local5.field_548, 1), 13 /* SetVisible */, {0});
            local5.field_548.destroy();
            exe::NativeString_Assign(&local5.field_B0, kText_JAP_Text);
            callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_44, &local5.field_B0, 1), 13 /* SetVisible */, {0});
            local5.field_B0.destroy();
            at<s32>(&string2, 44) = 0;
            at<s32>(&string2, 48) = 0;
            s32 value34 = 0;
            Vec3 place4{};
            for (;;) {
                const s32 characters5 = self->field_220.characters.address;
                if (characters5 == 0) break;
                const u32 value35 = (self->field_228 - characters5) / 96;
                if (u32(value34) >= value35) break;
                checked::checkIndex<96>(&self->field_220, value34);
                auto* object4 = as<Object_30>(advance(self->field_220.characters.get(), at<s32>(&string2, 48)));
                auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_D8, 0);
                callVirtual(cloneSubtree, 13 /* SetVisible */, {1});
                exe::GuiListbox_InsertRowWithData(self->guiListbox_D4, cloneSubtree, value34, 0, 0);
                at<u8>(self, s32(0x22Fu + u32(self->guiListbox_D4->rowCount))) = object4->field_5C == 0;
                exe::NativeString_Assign(&local5.field_558, kText_rank_Text);
                const s32 value36 = value34 + 1;
                at<s32>(&string3, 16) = value36;
                const s32 fromInt = exe::NativeString_FromInt(&local5.field_748, value36);
                exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree, &local5.field_558, 1), value36, fromInt, 0);
                local5.field_748.destroy();
                local5.field_558.destroy();
                s32 value37{};
                if (object4->field_5C == 0 && !exe::NativeString_EqualsCStringInsensitive(&object4->field_8, kText_globals_newplayer)) {
                    value37 = value36 & 0xFFFFFF00u;
                }
                else {
                    value37 = (value36 & 0xFFFFFF00u) | 1;
                }
                exe::NativeString_Assign(&local5.field_C0, kText_name_Text);
                const s32 value38 = addressOf(&object4->field_8);
                at<s32>(&string2, 68) = value38;
                exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree, &local5.field_C0, 1), value37, value38, value37);
                local5.field_C0.destroy();
                exe::NativeString_Assign(&local5.field_568, kText_clan_Text);
                exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree, &local5.field_568, 1), value37, &object4->field_10, 1);
                local5.field_568.destroy();
                exe::NativeString_Assign(&local5.field_D0, kText_score_Text);
                const s32 fromInt2 = exe::NativeString_FromInt(&local5.field_750, object4->field_50);
                exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree, &local5.field_D0, 1), -1, fromInt2, 0);
                local5.field_750.destroy();
                local5.field_D0.destroy();
                exe::NativeString_Assign(&local5.field_578, kText_flag_Icon);
                auto* childByName9 = exe::GuiWidget_FindChildByName(cloneSubtree, &local5.field_578, 1);
                callVirtual(childByName9, 34, {object4->field_18 != 0, 0, 1.0f});
                local5.field_578.destroy();
                local5.field_54.field_0 = object4->field_58 - 1;
                local5.field_48.field_0 = 0;
                exe::NativeString_Assign(&local5.field_E0, kText_rank_Icon);
                auto* childByName10 = exe::GuiWidget_FindChildByName(cloneSubtree, &local5.field_E0, 1);
                auto* object5 = local5.field_48.field_0 < local5.field_54.field_0 ? &local5.field_54 : &local5.field_48;
                callVirtual(childByName10, 34, {part<u16>(object5->field_0, 0), 0, 1.0f});
                local5.field_E0.destroy();
                exe::NativeString_Assign(&local5.field_588, kText_rank_Icon);
                auto* childByName11 = exe::GuiWidget_FindChildByName(cloneSubtree, &local5.field_588, 1);
                callVirtual(childByName11, 13 /* SetVisible */, {object4->field_5C == 0});
                local5.field_588.destroy();
                auto* size = exe::GuiWidget_GetSize(self->guiWidget_D8);
                auto* guiWidget_D8 = self->guiWidget_D8.get();
                part<float>(local2.field_0, 4) = float((size->field_4 + 0.008333333333333333) * double(at<s32>(&string2, 44)));
                auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget_D8, &place4);
                at<float>(&string2, 20) = float(double(resolvedPosition->y) + part<float>(local2.field_0, 4));
                local.field_0 = bitsOf(float(resolvedPosition->z + 0.0));
                local5.field_9D0.field_0 = float(0.0 + resolvedPosition->x);
                local5.field_9D0.field_4 = at<float>(&string2, 20);
                local5.field_9D0.field_8 = floatOf(local.field_0);
                exe::GuiWidget_SetResolvedPosition(cloneSubtree, &local5.field_9D0);
                auto* missionScoring8 = g_E188A8.get();
                const s32 value_18CC = missionScoring8->items_18CC[8].address;
                if (value_18CC >= 0 && value_18CC <= 7) {
                    auto* child_18CC = missionScoring8->items_18CC[value_18CC].get();
                    if (object4->field_0 == child_18CC->field_80 && object4->field_4 == child_18CC->field_84 && exe::NativeString_EqualsCStringInsensitive(at<s32>(&string2, 68), &child_18CC->field_58)) {
                        at<s32>(&string3, 20) = at<s32>(&string2, 44);
                    }
                }
                value34 = at<s32>(&string3, 16);
                at<s32>(&string2, 48) += 96;
                at<s32>(&string2, 44) = value34;
            }
        }
        else {
            bool yes4{};
            if (pointer<String>(value32)->length == 0) {
                yes4 = (*advance(&missionScoring7->items_18CC[0], s32(missionScoring7->items_18CC[8].address * 4)))->field_28 == 1;
            }
            else {
                yes4 = (*advance(&missionScoring7->items_18CC[0], s32(missionScoring7->items_18CC[8].address * 4)))->field_28 == 0;
            }
            const s32 value39 = yes4 ? kText_FE_scoring_USN_wins : kText_FE_scoring_IJN_wins;
            s32 global_E196C02 = g_E196C0;
            checked::checkIterator(global_E196C02 != 0 && u32(s32(u32(g_E196C4) - u32(global_E196C02)) >> 3) > 1u);
            exe::NativeString_AssignCString(global_E196C02 + 8, value39);
            exe::NativeString_Assign(&local5.field_F0, kText_END_Text);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(self->guiWidget_44, &local5.field_F0, 1), value30, value32 + 596, 1);
            local5.field_F0.destroy();
            exe::NativeString_Assign(&local5.field_598, kText_END_Text);
            callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_44, &local5.field_598, 1), 13 /* SetVisible */, {1});
            local5.field_598.destroy();
            exe::NativeString_Assign(&local5.field_100, kText_USA_Text);
            auto* childByName12 = exe::GuiWidget_FindChildByName(self->guiWidget_44, &local5.field_100, 1);
            const s32 characters7 = local5.field_100.characters.address;
            at<s32>(&string2, 28) = addressOf(childByName12);
            if (characters7 != 0) {
                const s32 value40 = local5.field_100.length + 1;
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(value40);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters7, value40, 1);
            }
            exe::GuiText_SetLocalisedSource(childByName12, value30, at<s32>(&string2, 16) + 604, 1);
            callVirtual(childByName12, 13 /* SetVisible */, {1});
            at<s32>(&string2, 44) = 0;
            at<s32>(&string3, 8) = 0;
            s32 value41 = 0;
            Vec3 place19{};
            for (;;) {
                const s32 characters8 = self->field_220.characters.address;
                at<s32>(&string2, 48) = value41;
                if (characters8 == 0) break;
                const u32 value42 = (self->field_228 - characters8) / 96;
                if (u32(value41) >= value42) break;
                checked::checkIndex<96>(&self->field_220, value41);
                auto* object6 = as<Object_34>(advance(self->field_220.characters.get(), at<s32>(&string3, 8)));
                if (object6->field_18 == 0) {
                    auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(self->guiWidget_D8, 0);
                    callVirtual(cloneSubtree2, 13 /* SetVisible */, {1});
                    exe::GuiListbox_InsertRowWithData(self->guiListbox_D4, cloneSubtree2, value41, 0, 0);
                    at<u8>(self, s32(0x22Fu + u32(self->guiListbox_D4->rowCount))) = object6->field_5C == 0;
                    exe::NativeString_Assign(&local5.field_5A8, kText_rank_Text);
                    const s32 value43 = at<s32>(&string2, 44) + 1;
                    at<s32>(&string3, 16) = value43;
                    const s32 fromInt3 = exe::NativeString_FromInt(&local5.field_760, value43);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree2, &local5.field_5A8, 1), value41, fromInt3, 0);
                    local5.field_760.destroy();
                    local5.field_5A8.destroy();
                    s32 value44{};
                    if (object6->field_5C == 0 && !exe::NativeString_EqualsCStringInsensitive(&object6->field_8, kText_globals_newplayer)) {
                        value44 = value41 & 0xFFFFFF00u;
                    }
                    else {
                        value44 = (value41 & 0xFFFFFF00u) | 1;
                    }
                    exe::NativeString_Assign(&local5.field_110, kText_name_Text);
                    const s32 value45 = addressOf(&object6->field_8);
                    at<s32>(&string2, 68) = value45;
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree2, &local5.field_110, 1), value44, value45, value44);
                    local5.field_110.destroy();
                    exe::NativeString_Assign(&local5.field_5B8, kText_clan_Text);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree2, &local5.field_5B8, 1), value44, &object6->field_10, 1);
                    local5.field_5B8.destroy();
                    exe::NativeString_Assign(&local5.field_120, kText_score_Text);
                    const s32 fromInt4 = exe::NativeString_FromInt(&local5.field_770, object6->field_50);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree2, &local5.field_120, 1), -1, fromInt4, 0);
                    local5.field_770.destroy();
                    local5.field_120.destroy();
                    exe::NativeString_Assign(&local5.field_5C8, kText_flag_Icon);
                    callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree2, &local5.field_5C8, 1), 34, {0, 0, 1.0f});
                    local5.field_5C8.destroy();
                    local5.field_4C.field_0 = object6->field_58 - 1;
                    local5.field_50.field_0 = 0;
                    exe::NativeString_Assign(&local5.field_130, kText_rank_Icon);
                    auto* childByName13 = exe::GuiWidget_FindChildByName(cloneSubtree2, &local5.field_130, 1);
                    auto* object7 = local5.field_50.field_0 < local5.field_4C.field_0 ? &local5.field_4C : &local5.field_50;
                    callVirtual(childByName13, 34, {part<u16>(object7->field_0, 0), 0, 1.0f});
                    local5.field_130.destroy();
                    exe::NativeString_Assign(&local5.field_5D8, kText_rank_Icon);
                    auto* childByName14 = exe::GuiWidget_FindChildByName(cloneSubtree2, &local5.field_5D8, 1);
                    callVirtual(childByName14, 13 /* SetVisible */, {object6->field_5C == 0});
                    local5.field_5D8.destroy();
                    auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_D8);
                    auto* guiWidget_D82 = self->guiWidget_D8.get();
                    part<float>(local2.field_0, 4) = float((size2->field_4 + 0.008333333333333333) * double(at<s32>(&string2, 44)));
                    auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(guiWidget_D82, &place19);
                    at<float>(&string2, 20) = float(double(resolvedPosition2->y) + part<float>(local2.field_0, 4));
                    local.field_0 = bitsOf(float(resolvedPosition2->z + 0.0));
                    local5.field_AA8.field_0 = float(0.0 + resolvedPosition2->x);
                    local5.field_AA8.field_4 = at<float>(&string2, 20);
                    local5.field_AA8.field_8 = floatOf(local.field_0);
                    exe::GuiWidget_SetResolvedPosition(cloneSubtree2, &local5.field_AA8);
                    auto* missionScoring9 = g_E188A8.get();
                    const s32 value_18CC2 = missionScoring9->items_18CC[8].address;
                    if (value_18CC2 >= 0 && value_18CC2 <= 7) {
                        auto* child_18CC2 = missionScoring9->items_18CC[value_18CC2].get();
                        if (object6->field_0 == child_18CC2->field_80 && object6->field_4 == child_18CC2->field_84 && exe::NativeString_EqualsCStringInsensitive(at<s32>(&string2, 68), &child_18CC2->field_58)) {
                            at<s32>(&string3, 20) = at<s32>(&string2, 48);
                        }
                    }
                    value41 = at<s32>(&string2, 48);
                    at<s32>(&string2, 44) = at<s32>(&string3, 16);
                }
                ++value41;
                at<s32>(&string3, 8) += 96;
            }
            at<s32>(&string2, 44) = 6;
            exe::NativeString_Assign(&local5.field_140, kText_JAP_Text);
            auto* childByName15 = exe::GuiWidget_FindChildByName(self->guiWidget_44, &local5.field_140, 1);
            local5.field_140.destroy();
            callVirtual(childByName15, 13 /* SetVisible */, {1});
            exe::GuiText_SetLocalisedSource(childByName15, value41, at<s32>(&string2, 16) + 612, 1);
            auto* size3 = exe::GuiWidget_GetSize(self->guiWidget_D8);
            at<float>(&string2, 20) = float((size3->field_4 + 0.008333333333333333) * 6.0);
            Vec3 place6{};
            auto* resolvedPosition3 = exe::GuiWidget_GetResolvedPosition(at<s32>(&string2, 28), &place6);
            at<float>(&string2, 28) = float(resolvedPosition3->x + 0.0);
            at<float>(&string2, 20) = float(double(resolvedPosition3->y) + at<float>(&string2, 20));
            local.field_0 = bitsOf(float(0.0 + resolvedPosition3->z));
            local5.field_B08.missionRecord_C.address = bitsOf(at<float>(&string2, 28));
            at<float>(&local5, 2840) = at<float>(&string2, 20);
            at<float>(&local5, 2844) = floatOf(local.field_0);
            exe::GuiWidget_SetResolvedPosition(childByName15, &local5.field_B08.missionRecord_C);
            at<s32>(&string3, 8) = 0;
            s32 value46 = 0;
            Vec3 place14{};
            for (;;) {
                const s32 characters10 = self->field_220.characters.address;
                at<s32>(&string2, 48) = value46;
                if (characters10 == 0) break;
                const u32 value47 = (self->field_228 - characters10) / 96;
                if (u32(value46) >= value47) break;
                checked::checkIndex<96>(&self->field_220, value46);
                auto* object8 = as<Object_35>(advance(self->field_220.characters.get(), at<s32>(&string3, 8)));
                if (object8->field_18 == 1) {
                    auto* cloneSubtree3 = exe::GuiWidget_CloneSubtree(self->guiWidget_D8, 0);
                    callVirtual(cloneSubtree3, 13 /* SetVisible */, {1});
                    exe::GuiListbox_InsertRowWithData(self->guiListbox_D4, cloneSubtree3, value46, 0, 0);
                    at<u8>(self, s32(0x22Fu + u32(self->guiListbox_D4->rowCount))) = object8->field_5C == 0;
                    exe::NativeString_Assign(&local5.field_5E8, kText_rank_Text);
                    const s32 fromInt5 = exe::NativeString_FromInt(&local5.field_780, at<s32>(&string2, 44) - 5);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree3, &local5.field_5E8, 1), value46, fromInt5, 0);
                    local5.field_780.destroy();
                    local5.field_5E8.destroy();
                    s32 value48{};
                    if (object8->field_5C == 0 && !exe::NativeString_EqualsCStringInsensitive(&object8->field_8, kText_globals_newplayer)) {
                        value48 = value46 & 0xFFFFFF00u;
                    }
                    else {
                        value48 = (value46 & 0xFFFFFF00u) | 1;
                    }
                    exe::NativeString_Assign(&local5.field_150, kText_name_Text);
                    const s32 value49 = addressOf(&object8->field_8);
                    local.field_0 = value49;
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree3, &local5.field_150, 1), value48, value49, value48);
                    local5.field_150.destroy();
                    exe::NativeString_Assign(&local5.field_5F8, kText_clan_Text);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree3, &local5.field_5F8, 1), value48, &object8->field_10, 1);
                    local5.field_5F8.destroy();
                    exe::NativeString_Assign(&local5.field_160, kText_score_Text);
                    const s32 fromInt6 = exe::NativeString_FromInt(&local5.field_790, object8->field_50);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree3, &local5.field_160, 1), -1, fromInt6, 0);
                    local5.field_790.destroy();
                    local5.field_160.destroy();
                    exe::NativeString_Assign(&local5.field_608, kText_flag_Icon);
                    callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree3, &local5.field_608, 1), 34, {1, 0, 1.0f});
                    local5.field_608.destroy();
                    local5.field_44.field_0 = object8->field_58 - 1;
                    local5.field_58.field_0 = 0;
                    exe::NativeString_Assign(&local5.field_618, kText_rank_Icon);
                    auto* childByName16 = exe::GuiWidget_FindChildByName(cloneSubtree3, &local5.field_618, 1);
                    auto* object9 = local5.field_58.field_0 < local5.field_44.field_0 ? &local5.field_44 : &local5.field_58;
                    callVirtual(childByName16, 34, {part<u16>(object9->field_0, 0), 0, 1.0f});
                    local5.field_618.destroy();
                    exe::NativeString_Assign(&local5.field_178, kText_rank_Icon);
                    auto* childByName17 = exe::GuiWidget_FindChildByName(cloneSubtree3, &local5.field_178, 1);
                    callVirtual(childByName17, 13 /* SetVisible */, {object8->field_5C == 0});
                    local5.field_178.destroy();
                    auto* size4 = exe::GuiWidget_GetSize(self->guiWidget_D8);
                    auto* guiWidget_D83 = self->guiWidget_D8.get();
                    part<float>(local2.field_0, 4) = float((size4->field_4 + 0.008333333333333333) * double(at<s32>(&string2, 44)));
                    auto* resolvedPosition4 = exe::GuiWidget_GetResolvedPosition(guiWidget_D83, &place14);
                    at<float>(&string2, 28) = float(double(resolvedPosition4->y) + part<float>(local2.field_0, 4));
                    at<float>(&string2, 20) = float(resolvedPosition4->z + 0.0);
                    local5.field_A18.missionRecord_C.address = bitsOf(float(0.0 + resolvedPosition4->x));
                    at<float>(&local5, 2600) = at<float>(&string2, 28);
                    at<float>(&local5, 2604) = at<float>(&string2, 20);
                    exe::GuiWidget_SetResolvedPosition(cloneSubtree3, &local5.field_A18.missionRecord_C);
                    auto* missionScoring10 = g_E188A8.get();
                    const s32 value_18CC3 = missionScoring10->items_18CC[8].address;
                    if (value_18CC3 >= 0 && value_18CC3 <= 7) {
                        auto* child_18CC3 = missionScoring10->items_18CC[value_18CC3].get();
                        if (object8->field_0 == child_18CC3->field_80 && object8->field_4 == child_18CC3->field_84 && exe::NativeString_EqualsCStringInsensitive(local.field_0, &child_18CC3->field_58)) {
                            at<s32>(&string3, 20) = at<s32>(&string2, 48);
                        }
                    }
                    ++at<s32>(&string2, 44);
                    value46 = at<s32>(&string2, 48);
                }
                ++value46;
                at<s32>(&string3, 8) += 96;
            }
        }
        exe::GuiListbox_SetListener(self->guiListbox_D4, &self->field_8);
        exe::GuiListbox_SelectIndex(self->guiListbox_D4, at<s32>(&string3, 20));
        callVirtual(self->guiListbox_D4.get(), 24 /* SetActive */, {1});
        auto* guiListbox_D4 = self->guiListbox_D4.get();
        guiListbox_D4->field_12C = float(-0.05416666716337204);
        guiListbox_D4->field_130 = float(0.0076388888992369175);
        guiListbox_D4->field_134 = float(0.0);
        exe::GuiListbox_SetField124(guiListbox_D4, s32(floatBits(0.575f)), 0);
        self->guiListbox_D4->field_128 = float(0.0055555556900799274);
    }
    s32 value50{};
    do {
        auto* missionScoring11 = g_E188A8.get();
        if (part<u8>(missionScoring11->items_18CC, 1559) == 0) {
            if (!missionScoring11->items_18CC[454] && self->saveSlot == 0) {
                s32 global_E196C03 = g_E196C0;
                checked::checkIterator(global_E196C03 != 0 && u32(s32(u32(g_E196C4) - u32(global_E196C03)) >> 3) > 2u);
                exe::NativeString_AssignCString(global_E196C03 + 16, kText_FE_scoring_missionfailed);
                missionScoring11 = g_E188A8.get();
            }
            if (part<u8>(missionScoring11->items_18CC, 1559) == 0) {
                at<s32>(&string2, 44) = exe::MissionRecord_SideIndex(local3.missionRecord_C);
                value50 = at<s32>(&string2, 16);
                break;
            }
        }
        value50 = at<s32>(&string2, 16);
        at<s32>(&string2, 44) = at<s32>(pointer<String>(value50), 484) == 0;
    } while (false);
    s32 value51{};
    s32 value52{};
    s32 value53{};
    if (at<s32>(&string2, 44) == 0) {
        value53 = value50 + 516;
        value51 = value50 + 528;
        local.field_0 = value53;
        at<s32>(&string3, 16) = value51;
        value52 = value50 + 540;
    }
    else {
        value53 = value50 + 552;
        value51 = value50 + 564;
        local.field_0 = value53;
        at<s32>(&string3, 16) = value51;
        value52 = value50 + 576;
    }
    String string4{};
    Object_8 local4{};
    Vec3 place8{};
    Vec3 place10{};
    Vec3 place12{};
    Vec3 place16{};
    Vec3 place18{};
    RewardsScreen* rewardsScreen{};
    do {
        auto* guiWidget_E0 = self->guiWidget_E0.get();
        at<s32>(&string3, 8) = value52;
        auto* resolvedPosition5 = exe::GuiWidget_GetResolvedPosition(guiWidget_E0, &place8);
        auto* guiWidget_EC = self->guiWidget_EC.get();
        at<double>(&string4, 0) = resolvedPosition5->y;
        auto* resolvedPosition6 = exe::GuiWidget_GetResolvedPosition(guiWidget_EC, &place18);
        const s32 value54 = at<s32>(pointer<u8>(at<s32>(&string3, 8)), 8);
        const s32 value55 = at<s32>(pointer<String>(value51), 8);
        const s32 value56 = at<s32>(pointer<String>(value53), 8);
        at<float>(&string3, 20) = float(at<double>(&string4, 0) - resolvedPosition6->y);
        at<s32>(&string2, 68) = value54;
        string2.length = value56;
        at<s32>(&string2, 20) = value55;
        at<s32>(&string2, 28) = value54 + value55 + value56;
        auto* guiWidget_DC = self->guiWidget_DC.get();
        MissionRecord* missionRecord = pointer<MissionRecord>((value54 > 0) + (value55 > 0) + (value56 > 0));
        local3.missionRecord_C.address = addressOf(missionRecord);
        const double value57 = 0.6527777910232544 - double(at<s32>(&string2, 28)) * 0.02777777798473835;
        at<s32>(&string2, 28) = addressOf(&missionRecord->field_1);
        const double value58 = (value57 - (0.02777777798473835 + at<float>(&string3, 20)) * double(s32(local3.missionRecord_C.address))) / double(at<s32>(&string2, 28));
        at<float>(&string2, 48) = float(value58);
        auto* resolvedPosition7 = exe::GuiWidget_GetResolvedPosition(guiWidget_DC, &place10);
        local3.field_0 = resolvedPosition7->x;
        local3.field_4 = float(at<float>(&string2, 48) + 0.1736111111111111);
        local3.field_8 = float(-1.0);
        if (value56 == 0 && value55 == 0 && at<s32>(&string2, 68) == value55) {
            g_E08C8A = u8(value55);
        }
        else {
            g_E08C8A = 1;
            if (value56 > 0) {
                rewardsScreen = pointer<RewardsScreen>(at<s32>(&string2, 64));
                callVirtual(rewardsScreen->guiWidget_E0.get(), 13 /* SetVisible */, {1});
                callVirtual(rewardsScreen->guiWidget_EC.get(), 13 /* SetVisible */, {1});
                auto* resolvedPosition8 = exe::GuiWidget_GetResolvedPosition(rewardsScreen->guiWidget_F0, &place16);
                local5.field_AA8.missionRecord_C.address = bitsOf(resolvedPosition8->x);
                at<float>(&local5, 2744) = local3.field_4;
                at<float>(&local5, 2748) = local3.field_8;
                exe::GuiWidget_SetResolvedPosition(rewardsScreen->guiWidget_EC, &local5.field_AA8.missionRecord_C);
                local3.field_4 = float(double(local3.field_4) + at<float>(&string3, 20));
                auto* resolvedPosition9 = exe::GuiWidget_GetResolvedPosition(rewardsScreen->guiWidget_E0, &place12);
                local5.field_A30.missionRecord_C.address = bitsOf(resolvedPosition9->x);
                at<float>(&string2, 28) = float(local3.field_8 + 1.0);
                at<float>(&local5, 2624) = local3.field_4;
                at<float>(&local5, 2628) = at<float>(&string2, 28);
                exe::GuiWidget_SetResolvedPosition(rewardsScreen->guiWidget_E0, &local5.field_A30.missionRecord_C);
                auto* size5 = exe::GuiWidget_GetSize(rewardsScreen->guiWidget_E0);
                local5.field_7A0 = size5->field_0;
                local5.field_7A4 = float(double(string2.length) * 0.02777777798473835 + 0.02777777798473835);
                callVirtual(rewardsScreen->guiWidget_E0.get(), 22 /* SetSize */, {&local5.field_7A0});
                at<s32>(&string2, 28) = value53;
                local3.missionRecord_C.address = addressOf(pointer<MissionRecord>(0x1));
                local3.field_4 = float(local3.field_4 + 0.013888888992369175);
                s32 value59 = at<s32>(pointer<String>(value53)->characters.get(), 0);
                at<s32>(&string2, 32) = value59;
                s32 value_0 = value53;
                for (;;) {
                    part<s32>(local4.field_0, 4) = pointer<String>(value_0)->characters.address;
                    checked::checkIteratorOwner(value53, value_0);
                    if (value59 == part<s32>(local4.field_0, 4)) break;
                    checked::checkIteratorNode(value53, value59);
                    auto* guiWidget_DC2 = rewardsScreen->guiWidget_DC.get();
                    at<u8>(&string2, 11) = at<s32>(pointer<char>(value59), 28) != 0;
                    auto* cloneSubtree4 = exe::GuiWidget_CloneSubtree(guiWidget_DC2, 0);
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::dot));
                    exe::NativeString_Assign(&local5.field_450, kText_number_Text);
                    const s32 concat3 = exe::NativeString_Concat(exe::NativeString_FromInt(&local5.field_7C0, local3.missionRecord_C), &local5.field_7B0, &string3);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree4, &local5.field_450, 1), rewardsScreen, concat3, 1);
                    local5.field_7B0.destroy();
                    local5.field_7C0.destroy();
                    local5.field_450.destroy();
                    string3.destroy();
                    exe::NativeString_Assign(&local5.field_5C0, kText_primary_Text);
                    checked::checkIterator(u32(value59) != at<u32>(value53, 4));
                    const s32 substring = exe::NativeString_Substring(value59 + 12, &local5.field_7D0, 1, 0x7fffffff);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree4, &local5.field_5C0, 1), rewardsScreen, substring, 1);   // 25.12: was cut with "..."; now it breaks
                    local5.field_7D0.destroy();
                    local5.field_5C0.destroy();
                    const s32 value60 = at<u8>(&string2, 11) != 0 ? kText_FE_rewards_completed : kText_FE_rewards_failed;
                    exe::NativeString_Assign(&local5.field_194, kText_primary_value_Text);
                    exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(cloneSubtree4, &local5.field_194, 1), rewardsScreen, value60, 1);
                    local5.field_194.destroy();
                    Object_36* object10 = pointer<Object_36>(at<s32>(&string2, 16) + 24);
                    checked::checkIterator(u32(value59) != at<u32>(at<u32>(&string2, 28), 4));
                    exe::function_61EC70(object10, &string4, value59 + 20);
                    part<s32>(local2.field_0, 4) = object10->field_4;
                    const s32 characters12 = string4.characters.address;
                    s32 assign2{};
                    checked::checkIteratorOwner(string4.length, addressOf(object10));
                    if (characters12 == part<s32>(local2.field_0, 4)) {
                        assign2 = exe::NativeString_Assign(&local5.field_758, s32(game::exe::var::rdata::rdata_CE43BC));
                        at<s32>(&string2, 12) |= 2;
                    }
                    else {
                        checked::checkIteratorNode(string4.length, characters12);
                        assign2 = exe::NativeString_FromInt(&local5.field_948, at<s32>(pointer<char>(characters12), 20));
                        at<s32>(&string2, 12) |= 1;
                    }
                    exe::NativeString_Assign(&local5.field_460, kText_primary_point_value_Text);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree4, &local5.field_460, 1), rewardsScreen, assign2, 0);
                    local5.field_460.destroy();
                    if (at<u8>(&string2, 12) & 2) {
                        const s32 characters13 = local5.field_758.characters.address;
                        at<s32>(&string2, 12) &= 0xFFFFFFFDu;
                        if (characters13 != 0) {
                            const s32 value61 = local5.field_758.length + 1;
                            auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters13);
                            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters13, value61, 1);
                        }
                    }
                    if (at<u8>(&string2, 12) & 1) {
                        const s32 characters14 = local5.field_948.characters.address;
                        at<s32>(&string2, 12) &= 0xFFFFFFFEu;
                        if (characters14 != 0) {
                            const s32 value62 = local5.field_948.length + 1;
                            auto* singleton4 = exe::SizedStoragePool_GetSingleton(characters14);
                            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters14, value62, 1);
                        }
                    }
                    if (at<u8>(&string2, 11) == 0) {
                        local5.field_BA4 = float(0.699999988079071);
                        local5.field_BA8 = float(0.10000000149011612);
                        local5.field_BAC = float(0.10000000149011612);
                        local5.field_BB0 = float(1.0);
                        exe::NativeString_Assign(&local5.field_1A4, kText_primary_value_Text);
                        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree4, &local5.field_1A4, 1), 20 /* SetColor */, {&local5.field_BA4});
                        local5.field_1A4.destroy();
                    }
                    callVirtual(cloneSubtree4, 13 /* SetVisible */, {1});
                    string2.length = addressOf(cloneSubtree4);
                    exe::CreditsScreen_PushWidget(&rewardsScreen->field_F8, &string2);
                    exe::GuiWidget_SetResolvedPosition(cloneSubtree4, &local3);
                    local3.field_4 = float(local3.field_4 + 0.02777777798473835);
                    exe::function_57F010(advance(&string2, 28));
                    local3.missionRecord_C.address = addressOf(&local3.missionRecord_C->field_1);
                    value59 = at<s32>(&string2, 32);
                    value_0 = local.field_0;
                    value53 = at<s32>(&string2, 28);
                }
                local3.field_4 = float(at<float>(&string2, 48) + 0.013888888992369175 + local3.field_4);
                break;
            }
        }
        callVirtual(self->guiWidget_E0.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_EC.get(), 13 /* SetVisible */, {0});
        rewardsScreen = pointer<RewardsScreen>(at<s32>(&string2, 64));
    } while (false);
    auto* guiWidget_E4 = rewardsScreen->guiWidget_E4.get();
    if (at<s32>(&string2, 20) <= 0) {
        callVirtual(guiWidget_E4, 13 /* SetVisible */, {0});
        callVirtual(rewardsScreen->guiWidget_F0.get(), 13 /* SetVisible */, {0});
    }
    else {
        callVirtual(guiWidget_E4, 13 /* SetVisible */, {1});
        callVirtual(rewardsScreen->guiWidget_F0.get(), 13 /* SetVisible */, {1});
        Vec3 place20{};
        auto* resolvedPosition10 = exe::GuiWidget_GetResolvedPosition(rewardsScreen->guiWidget_F0, &place20);
        local5.field_AF0.missionRecord_C.address = bitsOf(resolvedPosition10->x);
        at<float>(&local5, 2816) = local3.field_4;
        at<float>(&local5, 2820) = local3.field_8;
        exe::GuiWidget_SetResolvedPosition(rewardsScreen->guiWidget_F0, &local5.field_AF0.missionRecord_C);
        local3.field_4 = float(double(local3.field_4) + at<float>(&string3, 20));
        Vec3 place5{};
        auto* resolvedPosition11 = exe::GuiWidget_GetResolvedPosition(rewardsScreen->guiWidget_E4, &place5);
        local5.field_A48.missionRecord_C.address = bitsOf(resolvedPosition11->x);
        string2.length = bitsOf(float(local3.field_8 + 1.0));
        at<float>(&local5, 2648) = local3.field_4;
        at<float>(&local5, 2652) = floatOf(string2.length);
        exe::GuiWidget_SetResolvedPosition(rewardsScreen->guiWidget_E4, &local5.field_A48.missionRecord_C);
        auto* size6 = exe::GuiWidget_GetSize(rewardsScreen->guiWidget_E4);
        local5.field_768 = size6->field_0;
        local5.field_76C = float(double(at<s32>(&string2, 20)) * 0.02777777798473835 + 0.02777777798473835);
        callVirtual(rewardsScreen->guiWidget_E4.get(), 22 /* SetSize */, {&local5.field_768});
        s32 value63 = at<s32>(&string3, 16);
        at<s32>(&string2, 28) = value63;
        local3.field_4 = float(local3.field_4 + 0.013888888992369175);
        s32 value64 = at<s32>(pointer<String>(value63)->characters.get(), 0);
        at<s32>(&string2, 32) = value64;
        local3.missionRecord_C.address = addressOf(pointer<MissionRecord>(0x1));
        s32 value65 = value63;
        for (;;) {
            const s32 characters15 = pointer<String>(value65)->characters.address;
            checked::checkIteratorOwner(value63, value65);
            if (value64 == characters15) break;
            checked::checkIteratorNode(value63, value64);
            auto* guiWidget_DC3 = rewardsScreen->guiWidget_DC.get();
            at<u8>(&string2, 11) = at<s32>(pointer<char>(value64), 28) != 0;
            auto* cloneSubtree5 = exe::GuiWidget_CloneSubtree(guiWidget_DC3, 0);
            exe::NativeString_Assign(&string3, s32(game::exe::var::strings::dot));
            exe::NativeString_Assign(&local5.field_6CC, kText_number_Text);
            const s32 concat4 = exe::NativeString_Concat(exe::NativeString_FromInt(&local5.field_778, local3.missionRecord_C), &local5.field_958, &string3);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree5, &local5.field_6CC, 1), rewardsScreen, concat4, 1);
            local5.field_958.destroy();
            local5.field_778.destroy();
            local5.field_6CC.destroy();
            string3.destroy();
            exe::NativeString_Assign(&local5.field_1B4, kText_primary_Text);
            checked::checkIterator(u32(value64) != at<u32>(at<u32>(&string2, 28), 4));
            const s32 substring2 = exe::NativeString_Substring(value64 + 12, &local5.field_968, 1, 0x7fffffff);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree5, &local5.field_1B4, 1), rewardsScreen, substring2, 1);
            local5.field_968.destroy();
            local5.field_1B4.destroy();
            const s32 value66 = at<u8>(&string2, 11) != 0 ? kText_FE_rewards_completed : kText_FE_rewards_failed;
            exe::NativeString_Assign(&local5.field_470, kText_primary_value_Text);
            exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(cloneSubtree5, &local5.field_470, 1), rewardsScreen, value66, 1);
            local5.field_470.destroy();
            Object_36* object11 = pointer<Object_36>(at<s32>(&string2, 16) + 24);
            checked::checkIterator(u32(value64) != at<u32>(at<u32>(&string2, 28), 4));
            exe::function_61EC70(object11, &string4, value64 + 20);
            part<s32>(local2.field_0, 4) = object11->field_4;
            const s32 characters16 = string4.characters.address;
            s32 assign3{};
            checked::checkIteratorOwner(string4.length, addressOf(object11));
            if (characters16 == part<s32>(local2.field_0, 4)) {
                assign3 = exe::NativeString_Assign(&local5.field_788, s32(game::exe::var::rdata::rdata_CE43BC));
                at<s32>(&string2, 12) |= 8;
            }
            else {
                checked::checkIteratorNode(string4.length, characters16);
                assign3 = exe::NativeString_FromInt(&local5.field_978, at<s32>(pointer<char>(characters16), 20));
                at<s32>(&string2, 12) |= 4;
            }
            exe::NativeString_Assign(&local5.field_1C4, kText_primary_point_value_Text);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree5, &local5.field_1C4, 1), rewardsScreen, assign3, 0);
            local5.field_1C4.destroy();
            if (at<u8>(&string2, 12) & 8) {
                const s32 characters17 = local5.field_788.characters.address;
                at<s32>(&string2, 12) &= 0xFFFFFFF7u;
                if (characters17 != 0) {
                    const s32 value67 = local5.field_788.length + 1;
                    auto* singleton5 = exe::SizedStoragePool_GetSingleton(characters17);
                    exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters17, value67, 1);
                }
            }
            if (at<u8>(&string2, 12) & 4) {
                const s32 characters18 = local5.field_978.characters.address;
                at<s32>(&string2, 12) &= 0xFFFFFFFBu;
                if (characters18 != 0) {
                    const s32 value68 = local5.field_978.length + 1;
                    auto* singleton6 = exe::SizedStoragePool_GetSingleton(characters18);
                    exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters18, value68, 1);
                }
            }
            if (at<u8>(&string2, 11) == 0) {
                local5.field_C24 = float(0.699999988079071);
                local5.field_C28 = float(0.10000000149011612);
                local5.field_C2C = float(0.10000000149011612);
                local5.field_C30 = float(1.0);
                exe::NativeString_Assign(&local5.field_5D0, kText_primary_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree5, &local5.field_5D0, 1), 20 /* SetColor */, {&local5.field_C24});
                local5.field_5D0.destroy();
            }
            callVirtual(cloneSubtree5, 13 /* SetVisible */, {1});
            string2.length = addressOf(cloneSubtree5);
            exe::CreditsScreen_PushWidget(&rewardsScreen->field_F8, &string2);
            exe::GuiWidget_SetResolvedPosition(cloneSubtree5, &local3);
            local3.field_4 = float(local3.field_4 + 0.02777777798473835);
            exe::function_57F010(advance(&string2, 28));
            local3.missionRecord_C.address = addressOf(&local3.missionRecord_C->field_1);
            value64 = at<s32>(&string2, 32);
            value63 = at<s32>(&string2, 28);
            value65 = at<s32>(&string3, 16);
        }
        local3.field_4 = float(at<float>(&string2, 48) + 0.013888888992369175 + local3.field_4);
    }
    auto* guiWidget_E8 = rewardsScreen->guiWidget_E8.get();
    if (at<s32>(&string2, 68) <= 0) {
        callVirtual(guiWidget_E8, 13 /* SetVisible */, {0});
        callVirtual(rewardsScreen->guiWidget_F4.get(), 13 /* SetVisible */, {0});
    }
    else {
        callVirtual(guiWidget_E8, 13 /* SetVisible */, {1});
        callVirtual(rewardsScreen->guiWidget_F4.get(), 13 /* SetVisible */, {1});
        Vec3 place7{};
        auto* resolvedPosition12 = exe::GuiWidget_GetResolvedPosition(rewardsScreen->guiWidget_F4, &place7);
        local5.field_AC0.missionRecord_C.address = bitsOf(resolvedPosition12->x);
        at<float>(&local5, 2768) = local3.field_4;
        at<float>(&local5, 2772) = local3.field_8;
        exe::GuiWidget_SetResolvedPosition(rewardsScreen->guiWidget_F4, &local5.field_AC0.missionRecord_C);
        local3.field_4 = float(double(local3.field_4) + at<float>(&string3, 20));
        Vec3 place9{};
        auto* resolvedPosition13 = exe::GuiWidget_GetResolvedPosition(rewardsScreen->guiWidget_E8, &place9);
        local5.field_A60.missionRecord_C.address = bitsOf(resolvedPosition13->x);
        string2.length = bitsOf(float(local3.field_8 + 1.0));
        at<float>(&local5, 2672) = local3.field_4;
        at<float>(&local5, 2676) = floatOf(string2.length);
        exe::GuiWidget_SetResolvedPosition(rewardsScreen->guiWidget_E8, &local5.field_A60.missionRecord_C);
        auto* size7 = exe::GuiWidget_GetSize(rewardsScreen->guiWidget_E8);
        local5.field_798 = size7->field_0;
        local5.field_79C = float(double(at<s32>(&string2, 68)) * 0.02777777798473835 + 0.02777777798473835);
        callVirtual(rewardsScreen->guiWidget_E8.get(), 22 /* SetSize */, {&local5.field_798});
        s32 value69 = at<s32>(&string3, 8);
        at<s32>(&string2, 28) = value69;
        local3.field_4 = float(local3.field_4 + 0.013888888992369175);
        s32 value70 = at<s32>(pointer<String>(value69)->characters.get(), 0);
        at<s32>(&string2, 32) = value70;
        at<s32>(&string2, 68) = 1;
        s32 value71 = value69;
        u32 local6[2]{};
        u32 local8[2]{};
        for (;;) {
            MissionScore* missionScore = pointer<MissionScore>(at<s32>(&string2, 36));
            part<s32>(local2.field_0, 4) = pointer<String>(value71)->characters.address;
            checked::checkIteratorOwner(value69, value71);
            if (value70 == part<s32>(local2.field_0, 4)) break;
            checked::checkIteratorNode(value69, value70);
            at<u8>(&string3, 15) = at<s32>(pointer<char>(value70), 28) != 0;
            String* string9{};
            void* p3{};
            Object_21* object12{};
            if (at<s32>(&string2, 44) == 0) {
                checked::checkIterator(u32(value70) != at<u32>(value69, 4));
                string9 = pointer<String>(value70 + 12);
                object12 = &missionScore->field_21C;
                p3 = local8;
            }
            else {
                checked::checkIterator(u32(value70) != at<u32>(value69, 4));
                string9 = pointer<String>(value70 + 12);
                object12 = &missionScore->field_240;
                p3 = local6;
            }
            auto* result2 = exe::function_61F340(object12, p3, string9);
            auto* child_4 = result2->field_4.get();
            auto* object13 = &missionScore->field_21C;
            if (at<s32>(&string2, 44) != 0) object13 = &missionScore->field_240;
            auto* child_42 = object13->field_4.get();
            checked::checkIteratorOwner(at<u32>(result2, 0), addressOf(object13));
            const bool yes5 = child_4 != child_42;
            at<u8>(&string2, 11) = yes5;
            if (yes5) {
                checked::checkIteratorNode(at<u32>(result2, 0), addressOf(child_4));
                at<u8>(&string2, 11) = child_4->field_1C != 0;
            }
            auto* cloneSubtree6 = exe::GuiWidget_CloneSubtree(rewardsScreen->guiWidget_DC, 0);
            exe::NativeString_Assign(&string3, s32(game::exe::var::strings::dot));
            exe::NativeString_Assign(&local5.field_1D4, kText_number_Text);
            const s32 concat5 = exe::NativeString_Concat(exe::NativeString_FromInt(&local5.field_7A8, at<s32>(&string2, 68)), &local5.field_988, &string3);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree6, &local5.field_1D4, 1), rewardsScreen, concat5, 1);
            local5.field_988.destroy();
            local5.field_7A8.destroy();
            local5.field_1D4.destroy();
            string3.destroy();
            s32 assign4{};
            s32 value72{};
            if (at<u8>(&string2, 11) == 0) {
                assign4 = exe::NativeString_Assign(&local5.field_998, kText_globals_obj_hid);
                at<s32>(&string2, 12) |= 0x20u;
                value72 = at<s32>(&string2, 32);
            }
            else {
                value72 = at<s32>(&string2, 32);
                checked::checkIterator(u32(value72) != at<u32>(at<u32>(&string2, 28), 4));
                assign4 = exe::NativeString_Substring(value72 + 12, &local5.field_7B8, 1, 0x7fffffff);
                at<s32>(&string2, 12) |= 0x10u;
            }
            exe::NativeString_Assign(&local5.field_480, kText_primary_Text);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree6, &local5.field_480, 1), rewardsScreen, assign4, 1);
            local5.field_480.destroy();
            if (at<u8>(&string2, 12) & 0x20u) {
                const s32 characters19 = local5.field_998.characters.address;
                at<s32>(&string2, 12) &= 0xFFFFFFDFu;
                if (characters19 != 0) {
                    const s32 value73 = local5.field_998.length + 1;
                    auto* singleton7 = exe::SizedStoragePool_GetSingleton(characters19);
                    exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters19, value73, 1);
                }
            }
            if (at<u8>(&string2, 12) & 0x10u) {
                const s32 characters20 = local5.field_7B8.characters.address;
                at<s32>(&string2, 12) &= 0xFFFFFFEFu;
                if (characters20 != 0) {
                    const s32 value74 = local5.field_7B8.length + 1;
                    auto* singleton8 = exe::SizedStoragePool_GetSingleton(characters20);
                    exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters20, value74, 1);
                }
            }
            const s32 value75 = at<u8>(&string3, 15) != 0 ? kText_FE_rewards_completed : kText_FE_rewards_failed;
            exe::NativeString_Assign(&local5.field_1E4, kText_primary_value_Text);
            exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(cloneSubtree6, &local5.field_1E4, 1), rewardsScreen, value75, 1);
            local5.field_1E4.destroy();
            Object_36* object14 = pointer<Object_36>(at<s32>(&string2, 16) + 24);
            checked::checkIterator(u32(value72) != at<u32>(at<u32>(&string2, 28), 4));
            exe::function_61EC70(object14, &string4, at<s32>(&string2, 32) + 20);
            part<s32>(local4.field_0, 4) = object14->field_4;
            const s32 characters21 = string4.characters.address;
            s32 assign5{};
            checked::checkIteratorOwner(string4.length, addressOf(object14));
            if (characters21 == part<s32>(local4.field_0, 4)) {
                assign5 = exe::NativeString_Assign(&local5.field_9A8, s32(game::exe::var::rdata::rdata_CE43BC));
                at<s32>(&string2, 12) |= 0x80u;
            }
            else {
                checked::checkIteratorNode(string4.length, characters21);
                assign5 = exe::NativeString_FromInt(&local5.field_7C8, at<s32>(pointer<char>(characters21), 20));
                at<s32>(&string2, 12) |= 0x40u;
            }
            exe::NativeString_Assign(&local5.field_67C, kText_primary_point_value_Text);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree6, &local5.field_67C, 1), rewardsScreen, assign5, 0);
            local5.field_67C.destroy();
            if (at<u8>(&string2, 12) & 0x80u) {
                const s32 characters22 = local5.field_9A8.characters.address;
                at<s32>(&string2, 12) &= 0xFFFFFF7Fu;
                if (characters22 != 0) {
                    const s32 value76 = local5.field_9A8.length + 1;
                    auto* singleton9 = exe::SizedStoragePool_GetSingleton(characters22);
                    exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters22, value76, 1);
                }
            }
            if (at<u8>(&string2, 12) & 0x40u) {
                const s32 characters23 = local5.field_7C8.characters.address;
                at<s32>(&string2, 12) &= 0xFFFFFFBFu;
                if (characters23 != 0) {
                    const s32 value77 = local5.field_7C8.length + 1;
                    auto* singleton10 = exe::SizedStoragePool_GetSingleton(characters23);
                    exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters23, value77, 1);
                }
            }
            if (at<u8>(&string3, 15) == 0) {
                local5.field_BC4 = float(0.699999988079071);
                local5.field_BC8 = float(0.10000000149011612);
                local5.field_BCC = float(0.10000000149011612);
                local5.field_BD0 = float(1.0);
                exe::NativeString_Assign(&local5.field_1F4, kText_primary_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree6, &local5.field_1F4, 1), 20 /* SetColor */, {&local5.field_BC4});
                local5.field_1F4.destroy();
            }
            callVirtual(cloneSubtree6, 13 /* SetVisible */, {1});
            string2.length = addressOf(cloneSubtree6);
            exe::CreditsScreen_PushWidget(&rewardsScreen->field_F8, &string2);
            exe::GuiWidget_SetResolvedPosition(cloneSubtree6, &local3);
            local3.field_4 = float(local3.field_4 + 0.02777777798473835);
            exe::function_57F010(advance(&string2, 28));
            ++at<s32>(&string2, 68);
            value71 = at<s32>(&string3, 8);
            value70 = at<s32>(&string2, 32);
            value69 = at<s32>(&string2, 28);
        }
        local3.field_4 = float(at<float>(&string2, 48) + 0.013888888992369175 + local3.field_4);
    }
    ::menu::objective_pages::fitResultPage(u32(addressOf(rewardsScreen)));
    auto* missionScoring12 = g_E188A8.get();
    g_E08C8B = 0;
    if (!missionScoring12->items_18CC[454]) {
        at<s32>(&string2, 44) = missionScoring12->field_6AC;
    }
    else {
        at<s32>(&string2, 44) = 2;
    }
    exe::GuiWidget_GetResolvedPosition(rewardsScreen->guiWidget_10C, &local5.field_5C);
    Vec3 place{};
    exe::GuiWidget_GetResolvedPosition(rewardsScreen->guiWidget_110, &place);
    Vec3 place3{};
    exe::GuiWidget_GetResolvedPosition(rewardsScreen->guiWidget_114, &place3);
    at<float>(&string2, 52) = local5.field_5C.x;
    at<float>(&string2, 56) = local5.field_5C.y;
    at<float>(&string2, 60) = local5.field_5C.z;
    exe::NativeString_Assign(&local5.field_490, kText_separator_line_FrameBox);
    auto* localPosition = exe::GuiWidget_GetLocalPosition(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_10C, &local5.field_490, 1));
    local5.field_668 = localPosition->x;
    local5.field_66C = localPosition->y;
    const s32 characters24 = local5.field_490.characters.address;
    local5.field_670 = localPosition->z;
    if (characters24 != 0) {
        const s32 value78 = local5.field_490.length + 1;
        auto* singleton11 = exe::SizedStoragePool_GetSingleton(value78);
        exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters24, value78, 1);
    }
    exe::NativeString_Assign(&local5.field_204, kText_row_line_FrameBox);
    auto* localPosition2 = exe::GuiWidget_GetLocalPosition(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_10C, &local5.field_204, 1));
    local5.field_734 = localPosition2->x;
    local5.field_738 = localPosition2->y;
    const s32 characters25 = local5.field_204.characters.address;
    local5.field_73C = localPosition2->z;
    if (characters25 != 0) {
        const s32 value79 = local5.field_204.length + 1;
        auto* singleton12 = exe::SizedStoragePool_GetSingleton(value79);
        exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, characters25, value79, 1);
    }
    exe::NativeString_Assign(&local5.field_5E0, kText_vline1_FrameBox);
    auto* localPosition3 = exe::GuiWidget_GetLocalPosition(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_10C, &local5.field_5E0, 1));
    local5.field_6E4 = localPosition3->x;
    local5.field_6E8 = localPosition3->y;
    const s32 characters26 = local5.field_5E0.characters.address;
    local5.field_6EC = localPosition3->z;
    if (characters26 != 0) {
        const s32 value80 = local5.field_5E0.length + 1;
        auto* singleton13 = exe::SizedStoragePool_GetSingleton(value80);
        exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, characters26, value80, 1);
    }
    exe::NativeString_Assign(&local5.field_214, kText_vline2_FrameBox);
    auto* localPosition4 = exe::GuiWidget_GetLocalPosition(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_10C, &local5.field_214, 1));
    local5.field_6F8 = localPosition4->x;
    local5.field_6FC = localPosition4->y;
    const s32 characters27 = local5.field_214.characters.address;
    local5.field_700 = localPosition4->z;
    if (characters27 != 0) {
        const s32 value81 = local5.field_214.length + 1;
        auto* singleton14 = exe::SizedStoragePool_GetSingleton(value81);
        exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, characters27, value81, 1);
    }
    exe::NativeString_Assign(&local5.field_4A0, kText_vline3_FrameBox);
    auto* localPosition5 = exe::GuiWidget_GetLocalPosition(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_10C, &local5.field_4A0, 1));
    local5.field_70C = localPosition5->x;
    local5.field_710 = localPosition5->y;
    const s32 characters28 = local5.field_4A0.characters.address;
    local5.field_714 = localPosition5->z;
    if (characters28 != 0) {
        const s32 value82 = local5.field_4A0.length + 1;
        auto* singleton15 = exe::SizedStoragePool_GetSingleton(value82);
        exe::SizedStoragePool_ReturnBlock(singleton15, singleton15, characters28, value82, 1);
    }
    exe::NativeString_Assign(&local5.field_224, kText_vline4_FrameBox);
    auto* localPosition6 = exe::GuiWidget_GetLocalPosition(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_10C, &local5.field_224, 1));
    local5.field_720 = localPosition6->x;
    local5.field_724 = localPosition6->y;
    const s32 characters29 = local5.field_224.characters.address;
    local5.field_728 = localPosition6->z;
    if (characters29 != 0) {
        const s32 value83 = local5.field_224.length + 1;
        auto* singleton16 = exe::SizedStoragePool_GetSingleton(value83);
        exe::SizedStoragePool_ReturnBlock(singleton16, singleton16, characters29, value83, 1);
    }
    exe::NativeString_Assign(&local5.field_704, kText_row_line_FrameBox);
    Vec3 place2{};
    exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_10C, &local5.field_704, 1), &place2);
    local5.field_704.destroy();
    exe::NativeString_Assign(&local5.field_234, kText_row_line_FrameBox);
    auto* size8 = exe::GuiWidget_GetSize(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_10C, &local5.field_234, 1));
    local5.field_14 = size8->field_0;
    const s32 characters30 = local5.field_234.characters.address;
    local5.field_18 = size8->field_4;
    if (characters30 != 0) {
        const s32 value84 = local5.field_234.length + 1;
        auto* singleton17 = exe::SizedStoragePool_GetSingleton(value84);
        exe::SizedStoragePool_ReturnBlock(singleton17, singleton17, characters30, value84, 1);
    }
    exe::NativeString_Assign(&local5.field_4B0, kText_vline1_FrameBox);
    auto* size9 = exe::GuiWidget_GetSize(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_10C, &local5.field_4B0, 1));
    const s32 characters31 = local5.field_4B0.characters.address;
    at<float>(&string2, 68) = size9->field_0;
    if (characters31 != 0) {
        const s32 value85 = local5.field_4B0.length + 1;
        auto* singleton18 = exe::SizedStoragePool_GetSingleton(value85);
        exe::SizedStoragePool_ReturnBlock(singleton18, singleton18, characters31, value85, 1);
    }
    exe::NativeString_Assign(&local5.field_244, kText_row_line_FrameBox);
    auto* size10 = exe::GuiWidget_GetSize(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_110, &local5.field_244, 1));
    local5.field_0 = size10->field_0;
    const s32 characters32 = local5.field_244.characters.address;
    local5.field_4 = size10->field_4;
    if (characters32 != 0) {
        const s32 value86 = local5.field_244.length + 1;
        auto* singleton19 = exe::SizedStoragePool_GetSingleton(value86);
        exe::SizedStoragePool_ReturnBlock(singleton19, singleton19, characters32, value86, 1);
    }
    exe::NativeString_Assign(&local5.field_5F0, kText_done_to_value_Text);
    auto* size11 = exe::GuiWidget_GetSize(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_114, &local5.field_5F0, 1));
    local5.field_1C = size11->field_0;
    const s32 characters33 = local5.field_5F0.characters.address;
    local5.field_20 = size11->field_4;
    if (characters33 != 0) {
        const s32 value87 = local5.field_5F0.length + 1;
        auto* singleton20 = exe::SizedStoragePool_GetSingleton(value87);
        exe::SizedStoragePool_ReturnBlock(singleton20, singleton20, characters33, value87, 1);
    }
    exe::NativeString_Assign(&local5.field_4C0, kText_total_value_Text);
    exe::NativeString_Assign(&local5.field_254, kText_done_to_value_Text);
    auto* localPosition7 = exe::GuiWidget_GetLocalPosition(exe::GuiWidget_FindChildByName(rewardsScreen->guiWidget_114, &local5.field_4C0, 1));
    auto* guiWidget_114 = rewardsScreen->guiWidget_114.get();
    local2.field_0 = localPosition7->x;
    auto* localPosition8 = exe::GuiWidget_GetLocalPosition(exe::GuiWidget_FindChildByName(guiWidget_114, &local5.field_254, 1));
    const s32 characters34 = local5.field_254.characters.address;
    local5.field_1C = float(local2.field_0 - localPosition8->x - 0.020833333333333332);
    if (characters34 != 0) {
        const s32 value88 = local5.field_254.length + 1;
        auto* singleton21 = exe::SizedStoragePool_GetSingleton(value88);
        exe::SizedStoragePool_ReturnBlock(singleton21, singleton21, characters34, value88, 1);
    }
    local5.field_4C0.destroy();
    Vec3 place11{};
    if (at<s32>(pointer<u8>(at<s32>(&string2, 16)), 164) != 0) {
        g_E08C8B = 0;
        auto* cloneSubtree7 = exe::GuiWidget_CloneSubtree(rewardsScreen->guiWidget_10C, rewardsScreen->field_118);
        at<s32>(&string2, 28) = addressOf(cloneSubtree7);
        exe::GuiWidget_SetResolvedPosition(cloneSubtree7, advance(&string2, 52));
        exe::NativeString_Assign(&local5.field_68C, kText_FE_scoring_playeract);
        exe::NativeString_Assign(&local5.field_264, kText_header_Text);
        exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_264, 1), 111, &local5.field_68C, -1.0f, 1);
        local5.field_264.destroy();
        local5.field_68C.destroy();
        exe::NativeString_Assign(&local5.field_274, kText_vline1_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_274, 1), &local5.field_6E4);
        local5.field_274.destroy();
        exe::NativeString_Assign(&local5.field_4D0, kText_vline2_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_4D0, 1), &local5.field_6F8);
        local5.field_4D0.destroy();
        exe::NativeString_Assign(&local5.field_284, kText_vline3_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_284, 1), &local5.field_70C);
        local5.field_284.destroy();
        exe::NativeString_Assign(&local5.field_600, kText_vline4_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_600, 1), &local5.field_720);
        local5.field_600.destroy();
        exe::NativeString_Assign(&local5.field_294, kText_row_line_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_294, 1), &local5.field_734);
        local5.field_294.destroy();
        exe::NativeString_Assign(&local5.field_4E0, kText_separator_line_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_4E0, 1), &local5.field_668);
        local5.field_4E0.destroy();
        callVirtual(cloneSubtree7, 13 /* SetVisible */, {1});
        s32 value89 = at<s32>(&string2, 16) + 156;
        at<s32>(&string2, 20) = value89;
        at<float>(&string2, 56) = float(double(place.y) - local5.field_5C.y + at<float>(&string2, 56));
        s32 value90 = at<s32>(pointer<String>(value89)->characters.get(), 0);
        at<s32>(&string2, 24) = value90;
        u32 value91{};
        s32 value92{};
        s32* child_3C{};
        String* string10{};
        s32 damagePoints{};
        ScoreTable* scoreTable_21A0{};
        RewardsScreen* rewardsScreen2{};
        String* string11{};
        s32 value93{};
        s32* result3{};
        GuiWidget* guiWidget{};
        GuiWidget* cloneSubtree8{};
        s32* result4{};
        s32 value_4{};
        s32 fromInt7{};
        s32 value_02{};
        u32 value95{};
        s32 characters35{};
        s32 fromInt8{};
        char* singleton22{};
        s32 characters36{};
        s32 value96{};
        String* string12{};
        s32 fromInt9{};
        s32 constructPrefixedHeader{};
        s32 value97{};
        ScoreTable* scoreTable_21A02{};
        String* string13{};
        s32 value98{};
        for (;;) {
            const s32 value99 = at<s32>(&string2, 16);
            const s32 value100 = at<s32>(pointer<String>(value99), 160);
            checked::checkIteratorOwner(value89, u32(value99) + 156);
            if (value90 == value100) break;
            RewardsScreen* rewardsScreen3 = pointer<RewardsScreen>(at<s32>(&string2, 64));
            auto* cloneSubtree9 = exe::GuiWidget_CloneSubtree(rewardsScreen3->guiWidget_110, rewardsScreen3->field_118);
            string2.length = addressOf(cloneSubtree9);
            checked::checkIteratorNode(value89, value90);
            exe::NativeString_Assign(&local5.field_6DC, *advance(table_E0B5E0, s32(u32(at<s32>(pointer<char>(value90), 12)) * 4)));
            exe::NativeString_Assign(&local5.field_2A4, kText_done_by_value_Text);
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree9, &local5.field_2A4, 1), cloneSubtree9, &local5.field_6DC, -1.0f, 1);
            local5.field_2A4.destroy();
            local5.field_6DC.destroy();
            local5.field_B20.missionRecord_C.address = bitsOf(place.x);
            at<float>(&local5, 2864) = at<float>(&string2, 56);
            at<float>(&local5, 2868) = place.z;
            exe::GuiWidget_SetResolvedPosition(cloneSubtree9, &local5.field_B20.missionRecord_C);
            callVirtual(cloneSubtree9, 13 /* SetVisible */, {1});
            checked::checkIterator(u32(value90) != at<u32>(value89, 4));
            s32 value94 = at<s32>(pointer<u8>(at<s32>(pointer<char>(value90), 20)), 0);
            MissionScore* missionScore2 = pointer<MissionScore>(value90 + 16);
            at<s32>(&string2, 40) = value94;
            at<s32>(&string2, 36) = addressOf(missionScore2);
            for (;;) {
                checked::checkIterator(u32(value90) != at<u32>(at<u32>(&string2, 20), 4));
                string11 = pointer<String>(value90 + 12);
                value93 = at<s32>(string11, 8);
                checked::checkIteratorOwner(addressOf(missionScore2), u32(value90) + 16);
                if (value94 == value93) break;
                checked::checkIteratorNode(addressOf(missionScore2), value94);
                value_4 = at<s32>(pointer<u8>(at<s32>(pointer<String>(value94), 20)), 0);
                value_02 = value94 + 16;
                local.field_4 = value_4;
                local.field_0 = value_02;
                for (;;) {
                    checked::checkIterator(u32(value94) != at<u32>(at<u32>(&string2, 36), 4));
                    value98 = at<s32>(pointer<String>(value94), 20);
                    checked::checkIteratorOwner(value_02, u32(value94) + 16);
                    if (value_4 == value98) break;
                    checked::checkIteratorNode(value_02, value_4);
                    string12 = pointer<String>(value_4 + 12);
                    checked::checkIterator(u32(value94) != at<u32>(at<u32>(&string2, 36), 4));
                    checked::checkIterator(u32(value_4) != at<u32>(value_02, 4));
                    checked::checkIterator(u32(at<u32>(&string2, 24)) != at<u32>(at<u32>(&string2, 20), 4));
                    value95 = at<s32>(pointer<u8>(at<s32>(&string2, 40)), 12);
                    scoreTable_21A02 = g_E188A8->scoreTable_21A0.get();
                    value92 = at<s32>(pointer<u8>(at<s32>(&string2, 24)), 12);
                    damagePoints = exe::ScoreTable_DamagePoints(scoreTable_21A02, value92, string12->length, value95, string12->characters, at<s32>(&string2, 44), pointer<u8>(at<s32>(&string2, 16))[589]);
                    rewardsScreen2 = pointer<RewardsScreen>(at<s32>(&string2, 64));
                    cloneSubtree8 = exe::GuiWidget_CloneSubtree(rewardsScreen2->guiWidget_114, rewardsScreen2->field_118);
                    exe::NativeString_Assign(&local5.field_2B4, kText_damage_value_Text);
                    checked::checkIterator(u32(local.field_4) != at<u32>(value_02, 4));
                    fromInt8 = exe::NativeString_FromInt(&local5.field_9B8, string12->characters);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree8, &local5.field_2B4, 1), damagePoints, fromInt8, 0);
                    local5.field_9B8.destroy();
                    local5.field_2B4.destroy();
                    exe::function_593480(&local5.field_38, at<s32>(&string2, 16) + 180);
                    checked::checkIterator(u32(local.field_4) != at<u32>(value_02, 4));
                    checked::checkIterator(u32(at<u32>(&string2, 24)) != at<u32>(at<u32>(&string2, 20), 4));
                    checked::checkIterator(u32(at<u32>(&string2, 40)) != at<u32>(at<u32>(&string2, 36), 4));
                    checked::checkIterator(u32(local.field_4) != at<u32>(value_02, 4));
                    checked::checkIterator(u32(at<u32>(&string2, 24)) != at<u32>(at<u32>(&string2, 20), 4));
                    checked::checkIterator(u32(at<u32>(&string2, 40)) != at<u32>(at<u32>(&string2, 36), 4));
                    string13 = pointer<String>(at<s32>(&string2, 24) + 12);
                    result3 = exe::function_625900(exe::STL_Map_Subscript(exe::STL_Map_Subscript_62C170(&local5.field_38, at<s32>(&string2, 40) + 12), string13), string12);
                    value96 = at<s32>(pointer<u8>(at<s32>(&string2, 24)), 12);
                    value91 = at<s32>(pointer<u8>(at<s32>(&string2, 40)), 12);
                    scoreTable_21A0 = g_E188A8->scoreTable_21A0.get();
                    guiWidget = pointer<GuiWidget>(damagePoints + exe::ScoreTable_KillPoints(scoreTable_21A0, value91, value96, string12->length, float(double(*result3)), at<s32>(&string2, 44), pointer<u8>(at<s32>(&string2, 16))[589]));
                    exe::NativeString_Assign(&local5.field_4F0, kText_kills_value_Text);
                    checked::checkIterator(u32(local.field_4) != at<u32>(value_02, 4));
                    checked::checkIterator(u32(at<u32>(&string2, 24)) != at<u32>(at<u32>(&string2, 20), 4));
                    checked::checkIterator(u32(at<u32>(&string2, 40)) != at<u32>(at<u32>(&string2, 36), 4));
                    string10 = pointer<String>(at<s32>(&string2, 24) + 12);
                    result4 = exe::function_625900(exe::STL_Map_Subscript(exe::STL_Map_Subscript_62C170(&local5.field_38, at<s32>(&string2, 40) + 12), string10), string12);
                    fromInt7 = exe::NativeString_FromInt(&local5.field_7D8, *result4);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree8, &local5.field_4F0, 1), guiWidget, fromInt7, 0);
                    local5.field_7D8.destroy();
                    local5.field_4F0.destroy();
                    exe::NativeString_Assign(&local5.field_2C4, kText_total_value_Text);
                    fromInt9 = exe::NativeString_FromInt(&local5.field_9C8, guiWidget);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree8, &local5.field_2C4, 1), guiWidget, fromInt9, 0);
                    local5.field_9C8.destroy();
                    local5.field_2C4.destroy();
                    do {
                        local5.field_A78.missionRecord_C.address = bitsOf(place3.x);
                        at<float>(&local5, 2696) = at<float>(&string2, 56);
                        at<float>(&local5, 2700) = place3.z;
                        exe::GuiWidget_SetResolvedPosition(cloneSubtree8, &local5.field_A78.missionRecord_C);
                        callVirtual(cloneSubtree8, 13 /* SetVisible */, {1});
                        checked::checkIterator(u32(at<u32>(&string2, 40)) != at<u32>(at<u32>(&string2, 36), 4));
                        if (at<s32>(pointer<u8>(at<s32>(&string2, 40)), 12) == 0) {
                            exe::NativeString_Assign(&local5.field_610, kText_done_to_value_Text);
                            checked::checkIterator(u32(local.field_4) != at<u32>(value_02, 4));
                            constructPrefixedHeader = exe::NativeString_ConstructPrefixedHeader(&local5.field_950, kText_FE_scoring_friendlyhit, 0, exe::NativeString_Assign(&local5.field_7F0, *advance(table_E0B5E0, s32(u32(string12->length) * 4))));
                            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree8, &local5.field_610, 1), 0, constructPrefixedHeader, -1.0f, 1);
                            local5.field_950.destroy();
                            local5.field_7F0.destroy();
                            local5.field_610.destroy();
                            local5.field_B54 = float(0.699999988079071);
                            local5.field_B58 = float(0.10000000149011612);
                            local5.field_B5C = float(0.10000000149011612);
                            local5.field_B60 = float(1.0);
                            exe::NativeString_Assign(&local5.field_2D4, kText_done_to_value_Text);
                            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree8, &local5.field_2D4, 1), 20 /* SetColor */, {&local5.field_B54});
                            local5.field_2D4.destroy();
                            local5.field_B74 = float(0.699999988079071);
                            local5.field_B78 = float(0.10000000149011612);
                            local5.field_B7C = float(0.10000000149011612);
                            local5.field_B80 = float(1.0);
                            exe::NativeString_Assign(&local5.field_500, kText_total_value_Text);
                            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree8, &local5.field_500, 1), 20 /* SetColor */, {&local5.field_B74});
                            local5.field_500.destroy();
                            local5.field_B94 = float(0.699999988079071);
                            local5.field_B98 = float(0.10000000149011612);
                            local5.field_B9C = float(0.10000000149011612);
                            local5.field_BA0 = float(1.0);
                            exe::NativeString_Assign(&local5.field_2E4, kText_kills_value_Text);
                            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree8, &local5.field_2E4, 1), 20 /* SetColor */, {&local5.field_B94});
                            characters36 = local5.field_2E4.characters.address;
                            if (characters36 == 0) break;
                            characters35 = local5.field_2E4.length + 1;
                            value97 = characters35;
                        }
                        else {
                            checked::checkIterator(u32(local.field_4) != at<u32>(value_02, 4));
                            exe::NativeString_Assign(&local5.field_2F4, *advance(table_E0B5E0, s32(u32(string12->length) * 4)));
                            exe::NativeString_Assign(&local5.field_69C, kText_done_to_value_Text);
                            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree8, &local5.field_69C, 1), 0, &local5.field_2F4, -1.0f, 1);
                            local5.field_69C.destroy();
                            characters35 = local5.field_2F4.characters.address;
                            if (characters35 == 0) break;
                            value97 = local5.field_2F4.length + 1;
                            characters36 = characters35;
                        }
                        singleton22 = exe::SizedStoragePool_GetSingleton(characters35);
                        exe::SizedStoragePool_ReturnBlock(singleton22, singleton22, characters36, value97, 1);
                    } while (false);
                    child_3C = local5.field_3C.get();
                    at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.030555555829778314);
                    exe::STL_MissionKillCounterTree_EraseRange(&local5.field_38, &local2, &local5.field_38, *child_3C, &local5.field_38, child_3C);
                    exe::free(local5.field_3C);
                    local5.field_3C.address = 0;
                    local5.field_40 = 0;
                    exe::function_57F4A0(&local);
                    value_02 = local.field_0;
                    value_4 = local.field_4;
                    value94 = at<s32>(&string2, 40);
                }
                exe::function_57F430(advance(&string2, 36));
                value94 = at<s32>(&string2, 40);
                missionScore2 = pointer<MissionScore>(at<s32>(&string2, 36));
                value90 = at<s32>(&string2, 24);
                cloneSubtree9 = pointer<GuiWidget>(string2.length);
            }
            at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.0027777778450399637);
            exe::NativeString_Assign(&local5.field_510, kText_row_line_FrameBox);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree9, &local5.field_510, 1), 22 /* SetSize */, {&local5});
            local5.field_510.destroy();
            exe::NativeString_Assign(&local5.field_304, kText_row_line_FrameBox);
            local5.field_AD8.missionRecord_C.address = bitsOf(place2.x);
            at<float>(&local5, 2792) = at<float>(&string2, 56);
            at<float>(&local5, 2796) = place2.z;
            exe::GuiWidget_SetResolvedPosition(exe::GuiWidget_FindChildByName(cloneSubtree9, &local5.field_304, 1), &local5.field_AD8.missionRecord_C);
            local5.field_304.destroy();
            exe::function_57F350(advance(&string2, 20));
            value90 = at<s32>(&string2, 24);
            value89 = at<s32>(&string2, 20);
            cloneSubtree7 = pointer<GuiWidget>(at<s32>(&string2, 28));
        }
        exe::NativeString_Assign(&local5.field_620, kText_vline1_FrameBox);
        auto* resolvedPosition14 = exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_620, 1), &place11);
        const s32 characters37 = local5.field_620.characters.address;
        at<float>(&string2, 48) = resolvedPosition14->y;
        if (characters37 != 0) {
            const s32 value101 = local5.field_620.length + 1;
            auto* singleton23 = exe::SizedStoragePool_GetSingleton(value101);
            exe::SizedStoragePool_ReturnBlock(singleton23, singleton23, characters37, value101, 1);
        }
        exe::NativeString_Assign(&local5.field_314, kText_vline1_FrameBox);
        auto* childByName18 = exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_314, 1);
        local5.field_8E0 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 48)));
        local5.field_8E4 = floatOf(string2.length);
        callVirtual(childByName18, 22 /* SetSize */, {&local5.field_8E0});
        local5.field_314.destroy();
        exe::NativeString_Assign(&local5.field_520, kText_vline2_FrameBox);
        auto* childByName19 = exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_520, 1);
        local5.field_800 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 48)));
        local5.field_804 = floatOf(string2.length);
        callVirtual(childByName19, 22 /* SetSize */, {&local5.field_800});
        local5.field_520.destroy();
        exe::NativeString_Assign(&local5.field_324, kText_vline3_FrameBox);
        auto* childByName20 = exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_324, 1);
        local5.field_990 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 48)));
        local5.field_994 = floatOf(string2.length);
        callVirtual(childByName20, 22 /* SetSize */, {&local5.field_990});
        local5.field_324.destroy();
        exe::NativeString_Assign(&local5.field_72C, kText_vline4_FrameBox);
        auto* childByName21 = exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_72C, 1);
        local5.field_810 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 48)));
        local5.field_814 = floatOf(string2.length);
        callVirtual(childByName21, 22 /* SetSize */, {&local5.field_810});
        local5.field_72C.destroy();
        exe::NativeString_Assign(&local5.field_334, kText_row_line_FrameBox);
        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_334, 1), 22 /* SetSize */, {&local5.field_14});
        local5.field_334.destroy();
        exe::NativeString_Assign(&local5.field_530, kText_separator_line_FrameBox);
        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree7, &local5.field_530, 1), 22 /* SetSize */, {&local5.field_14});
        const s32 characters38 = local5.field_530.characters.address;
        if (characters38 == 0) {
            rewardsScreen = pointer<RewardsScreen>(0xFFFFFFFF);
        }
        else {
            const s32 value102 = local5.field_530.length + 1;
            auto* singleton24 = exe::SizedStoragePool_GetSingleton(value102);
            exe::SizedStoragePool_ReturnBlock(singleton24, singleton24, characters38, value102, 1);
            rewardsScreen = pointer<RewardsScreen>(0xFFFFFFFF);
        }
    }
    Vec3 place13{};
    if (at<s32>(pointer<u8>(at<s32>(&string2, 16)), 176) != 0) {
        RewardsScreen* rewardsScreen4 = pointer<RewardsScreen>(at<s32>(&string2, 64));
        g_E08C8B = 0;
        auto* cloneSubtree10 = exe::GuiWidget_CloneSubtree(rewardsScreen4->guiWidget_10C, rewardsScreen4->field_118);
        at<s32>(&string2, 28) = addressOf(cloneSubtree10);
        exe::GuiWidget_SetResolvedPosition(cloneSubtree10, advance(&string2, 52));
        exe::NativeString_Assign(&local5.field_62C, kText_FE_scoring_partyact);
        exe::NativeString_Assign(&local5.field_344, kText_header_Text);
        exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_344, 1), 145, &local5.field_62C, -1.0f, 1);
        local5.field_344.destroy();
        local5.field_62C.destroy();
        exe::NativeString_Assign(&local5.field_354, kText_vline1_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_354, 1), &local5.field_6E4);
        local5.field_354.destroy();
        exe::NativeString_Assign(&local5.field_540, kText_vline2_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_540, 1), &local5.field_6F8);
        local5.field_540.destroy();
        exe::NativeString_Assign(&local5.field_364, kText_vline3_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_364, 1), &local5.field_70C);
        local5.field_364.destroy();
        exe::NativeString_Assign(&local5.field_6AC, kText_vline4_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_6AC, 1), &local5.field_720);
        local5.field_6AC.destroy();
        exe::NativeString_Assign(&local5.field_374, kText_row_line_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_374, 1), &local5.field_734);
        local5.field_374.destroy();
        exe::NativeString_Assign(&local5.field_550, kText_separator_line_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_550, 1), &local5.field_668);
        local5.field_550.destroy();
        callVirtual(cloneSubtree10, 13 /* SetVisible */, {1});
        rewardsScreen = pointer<RewardsScreen>(at<s32>(&string2, 16) + 168);
        at<s32>(&string2, 20) = addressOf(rewardsScreen);
        at<float>(&string2, 56) = float(double(place.y) - local5.field_5C.y + at<float>(&string2, 56));
        s32 value103 = *rewardsScreen->field_4.get();
        at<s32>(&string2, 24) = value103;
        s32 value104{};
        s32 fromInt10{};
        String* string14{};
        s32 constructPrefixedHeader2{};
        String* string15{};
        s32 value107{};
        ScoreTable* scoreTable_21A03{};
        s32* child_30{};
        u32 value108{};
        s32 value_42{};
        s32 value109{};
        String* string16{};
        s32 damagePoints2{};
        s32 value_03{};
        ScoreTable* scoreTable_21A04{};
        RewardsScreen* rewardsScreen5{};
        String* string17{};
        s32* result5{};
        s32 value110{};
        GuiWidget* guiWidget2{};
        GuiWidget* cloneSubtree11{};
        s32* result6{};
        s32 characters39{};
        s32 fromInt11{};
        char* singleton25{};
        s32 characters40{};
        u32 value111{};
        s32 value112{};
        s32 fromInt12{};
        s32 value_43{};
        for (;;) {
            const s32 value113 = at<s32>(&string2, 16);
            const s32 value114 = at<s32>(pointer<String>(value113), 172);
            checked::checkIteratorOwner(addressOf(rewardsScreen), u32(value113) + 168);
            if (value103 == value114) break;
            RewardsScreen* rewardsScreen6 = pointer<RewardsScreen>(at<s32>(&string2, 64));
            auto* cloneSubtree12 = exe::GuiWidget_CloneSubtree(rewardsScreen6->guiWidget_110, rewardsScreen6->field_118);
            string2.length = addressOf(cloneSubtree12);
            checked::checkIteratorNode(addressOf(rewardsScreen), value103);
            exe::NativeString_Assign(&local5.field_638, *advance(table_E0B5E0, s32(u32(at<s32>(pointer<char>(value103), 12)) * 4)));
            exe::NativeString_Assign(&local5.field_384, kText_done_by_value_Text);
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree12, &local5.field_384, 1), rewardsScreen, &local5.field_638, -1.0f, 1);
            local5.field_384.destroy();
            local5.field_638.destroy();
            local5.field_A90.missionRecord_C.address = bitsOf(place.x);
            at<float>(&local5, 2720) = at<float>(&string2, 56);
            at<float>(&local5, 2724) = place.z;
            exe::GuiWidget_SetResolvedPosition(cloneSubtree12, &local5.field_A90.missionRecord_C);
            callVirtual(cloneSubtree12, 13 /* SetVisible */, {1});
            checked::checkIterator(u32(value103) != at<u32>(addressOf(rewardsScreen), 4));
            s32 value105 = at<s32>(&string2, 24);
            s32 value106 = at<s32>(pointer<u8>(at<s32>(pointer<char>(value105), 20)), 0);
            MissionScore* missionScore3 = pointer<MissionScore>(value105 + 16);
            at<s32>(&string2, 40) = value106;
            at<s32>(&string2, 36) = addressOf(missionScore3);
            for (;;) {
                checked::checkIterator(u32(value105) != at<u32>(at<u32>(&string2, 20), 4));
                string17 = pointer<String>(value105 + 12);
                value110 = at<s32>(string17, 8);
                checked::checkIteratorOwner(addressOf(missionScore3), u32(value105) + 16);
                if (value106 == value110) break;
                checked::checkIteratorNode(addressOf(missionScore3), value106);
                value_03 = value106 + 16;
                local.field_4 = at<s32>(pointer<u8>(at<s32>(pointer<String>(value106), 20)), 0);
                local.field_0 = value_03;
                for (;;) {
                    checked::checkIterator(u32(value106) != at<u32>(at<u32>(&string2, 36), 4));
                    value107 = at<s32>(pointer<String>(value106), 20);
                    value_42 = local.field_4;
                    checked::checkIteratorOwner(value_03, u32(value106) + 16);
                    if (value_42 == value107) break;
                    checked::checkIteratorNode(value_03, value_42);
                    value_43 = local.field_4;
                    string14 = pointer<String>(value_43 + 12);
                    checked::checkIterator(u32(value106) != at<u32>(at<u32>(&string2, 36), 4));
                    checked::checkIterator(u32(value_42) != at<u32>(value_03, 4));
                    checked::checkIterator(u32(at<u32>(&string2, 24)) != at<u32>(at<u32>(&string2, 20), 4));
                    value111 = at<s32>(pointer<u8>(at<s32>(&string2, 40)), 12);
                    scoreTable_21A03 = g_E188A8->scoreTable_21A0.get();
                    value109 = at<s32>(pointer<u8>(at<s32>(&string2, 24)), 12);
                    damagePoints2 = exe::ScoreTable_DamagePoints(scoreTable_21A03, value109, string14->length, value111, string14->characters, at<s32>(&string2, 44), pointer<u8>(at<s32>(&string2, 16))[589]);
                    rewardsScreen5 = pointer<RewardsScreen>(at<s32>(&string2, 64));
                    cloneSubtree11 = exe::GuiWidget_CloneSubtree(rewardsScreen5->guiWidget_114, rewardsScreen5->field_118);
                    exe::NativeString_Assign(&local5.field_394, kText_damage_value_Text);
                    checked::checkIterator(u32(local.field_4) != at<u32>(value_03, 4));
                    fromInt12 = exe::NativeString_FromInt(&local5.field_8F0, string14->characters);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree11, &local5.field_394, 1), damagePoints2, fromInt12, 0);
                    local5.field_8F0.destroy();
                    local5.field_394.destroy();
                    exe::function_593480(&local5.field_2C, at<s32>(&string2, 16) + 192);
                    checked::checkIterator(u32(local.field_4) != at<u32>(value_03, 4));
                    checked::checkIterator(u32(at<u32>(&string2, 24)) != at<u32>(at<u32>(&string2, 20), 4));
                    checked::checkIterator(u32(at<u32>(&string2, 40)) != at<u32>(at<u32>(&string2, 36), 4));
                    checked::checkIterator(u32(local.field_4) != at<u32>(value_03, 4));
                    checked::checkIterator(u32(at<u32>(&string2, 24)) != at<u32>(at<u32>(&string2, 20), 4));
                    checked::checkIterator(u32(at<u32>(&string2, 40)) != at<u32>(at<u32>(&string2, 36), 4));
                    string15 = pointer<String>(at<s32>(&string2, 24) + 12);
                    result5 = exe::function_625900(exe::STL_Map_Subscript(exe::STL_Map_Subscript_62C170(&local5.field_2C, at<s32>(&string2, 40) + 12), string15), string14);
                    value104 = at<s32>(pointer<u8>(at<s32>(&string2, 24)), 12);
                    value108 = at<s32>(pointer<u8>(at<s32>(&string2, 40)), 12);
                    scoreTable_21A04 = g_E188A8->scoreTable_21A0.get();
                    guiWidget2 = pointer<GuiWidget>(damagePoints2 + exe::ScoreTable_KillPoints(scoreTable_21A04, value108, value104, string14->length, float(double(*result5)), at<s32>(&string2, 44), pointer<u8>(at<s32>(&string2, 16))[589]));
                    exe::NativeString_Assign(&local5.field_560, kText_kills_value_Text);
                    checked::checkIterator(u32(local.field_4) != at<u32>(value_03, 4));
                    checked::checkIterator(u32(at<u32>(&string2, 24)) != at<u32>(at<u32>(&string2, 20), 4));
                    checked::checkIterator(u32(at<u32>(&string2, 40)) != at<u32>(at<u32>(&string2, 36), 4));
                    string16 = pointer<String>(at<s32>(&string2, 24) + 12);
                    result6 = exe::function_625900(exe::STL_Map_Subscript(exe::STL_Map_Subscript_62C170(&local5.field_2C, at<s32>(&string2, 40) + 12), string16), string14);
                    fromInt11 = exe::NativeString_FromInt(&local5.field_820, *result6);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree11, &local5.field_560, 1), guiWidget2, fromInt11, 0);
                    local5.field_820.destroy();
                    local5.field_560.destroy();
                    exe::NativeString_Assign(&local5.field_3A4, kText_total_value_Text);
                    fromInt10 = exe::NativeString_FromInt(&local5.field_960, guiWidget2);
                    exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree11, &local5.field_3A4, 1), guiWidget2, fromInt10, 0);
                    local5.field_960.destroy();
                    local5.field_3A4.destroy();
                    do {
                        local5.field_A00.field_0 = place3.x;
                        local5.field_A00.field_4 = at<float>(&string2, 56);
                        local5.field_A00.field_8 = place3.z;
                        exe::GuiWidget_SetResolvedPosition(cloneSubtree11, &local5.field_A00);
                        callVirtual(cloneSubtree11, 13 /* SetVisible */, {1});
                        checked::checkIterator(u32(at<u32>(&string2, 40)) != at<u32>(at<u32>(&string2, 36), 4));
                        if (at<s32>(pointer<u8>(at<s32>(&string2, 40)), 12) == 0) {
                            exe::NativeString_Assign(&local5.field_6F0, kText_done_to_value_Text);
                            checked::checkIterator(u32(local.field_4) != at<u32>(value_03, 4));
                            constructPrefixedHeader2 = exe::NativeString_ConstructPrefixedHeader(&local5.field_830, kText_FE_scoring_friendlyhit, 0, exe::NativeString_Assign(&local5.field_900, *advance(table_E0B5E0, s32(u32(string14->length) * 4))));
                            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree11, &local5.field_6F0, 1), 0, constructPrefixedHeader2, -1.0f, 1);
                            local5.field_830.destroy();
                            local5.field_900.destroy();
                            local5.field_6F0.destroy();
                            local5.field_BB4 = float(0.699999988079071);
                            local5.field_BB8 = float(0.10000000149011612);
                            local5.field_BBC = float(0.10000000149011612);
                            local5.field_BC0 = float(1.0);
                            exe::NativeString_Assign(&local5.field_3B4, kText_done_to_value_Text);
                            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree11, &local5.field_3B4, 1), 20 /* SetColor */, {&local5.field_BB4});
                            local5.field_3B4.destroy();
                            local5.field_BD4 = float(0.699999988079071);
                            local5.field_BD8 = float(0.10000000149011612);
                            local5.field_BDC = float(0.10000000149011612);
                            local5.field_BE0 = float(1.0);
                            exe::NativeString_Assign(&local5.field_570, kText_damage_value_Text);
                            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree11, &local5.field_570, 1), 20 /* SetColor */, {&local5.field_BD4});
                            local5.field_570.destroy();
                            local5.field_BF4 = float(0.699999988079071);
                            local5.field_BF8 = float(0.10000000149011612);
                            local5.field_BFC = float(0.10000000149011612);
                            local5.field_C00 = float(1.0);
                            exe::NativeString_Assign(&local5.field_3C4, kText_kills_value_Text);
                            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree11, &local5.field_3C4, 1), 20 /* SetColor */, {&local5.field_BF4});
                            local5.field_3C4.destroy();
                            local5.field_C14 = float(0.699999988079071);
                            local5.field_C18 = float(0.10000000149011612);
                            local5.field_C1C = float(0.10000000149011612);
                            local5.field_C20 = float(1.0);
                            exe::NativeString_Assign(&local5.field_648, kText_total_value_Text);
                            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree11, &local5.field_648, 1), 20 /* SetColor */, {&local5.field_C14});
                            characters40 = local5.field_648.characters.address;
                            if (characters40 == 0) break;
                            characters39 = local5.field_648.length + 1;
                            value112 = characters39;
                        }
                        else {
                            checked::checkIterator(u32(local.field_4) != at<u32>(value_03, 4));
                            exe::NativeString_Assign(&local5.field_580, *advance(table_E0B5E0, s32(u32(string14->length) * 4)));
                            exe::NativeString_Assign(&local5.field_3D4, kText_done_to_value_Text);
                            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree11, &local5.field_3D4, 1), 0, &local5.field_580, -1.0f, 1);
                            local5.field_3D4.destroy();
                            characters39 = local5.field_580.characters.address;
                            if (characters39 == 0) break;
                            value112 = local5.field_580.length + 1;
                            characters40 = characters39;
                        }
                        singleton25 = exe::SizedStoragePool_GetSingleton(characters39);
                        exe::SizedStoragePool_ReturnBlock(singleton25, singleton25, characters40, value112, 1);
                    } while (false);
                    child_30 = local5.field_30.get();
                    at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.030555555829778314);
                    exe::STL_MissionKillCounterTree_EraseRange(&local5.field_2C, &local2, &local5.field_2C, *child_30, &local5.field_2C, child_30);
                    exe::free(local5.field_30);
                    local5.field_30.address = 0;
                    local5.field_34 = 0;
                    exe::function_57F4A0(&local);
                    value_03 = local.field_0;
                    value106 = at<s32>(&string2, 40);
                    missionScore3 = pointer<MissionScore>(at<s32>(&string2, 36));
                }
                exe::function_57F430(advance(&string2, 36));
                value106 = at<s32>(&string2, 40);
                missionScore3 = pointer<MissionScore>(at<s32>(&string2, 36));
                value105 = at<s32>(&string2, 24);
                cloneSubtree12 = pointer<GuiWidget>(string2.length);
            }
            at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.0027777778450399637);
            exe::NativeString_Assign(&local5.field_3E0, kText_row_line_FrameBox);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree12, &local5.field_3E0, 1), 22 /* SetSize */, {&local5});
            local5.field_3E0.destroy();
            exe::NativeString_Assign(&local5.field_6BC, kText_row_line_FrameBox);
            local5.field_A18.field_0 = place2.x;
            local5.field_A18.field_4 = at<float>(&string2, 56);
            local5.field_A18.field_8 = place2.z;
            exe::GuiWidget_SetResolvedPosition(exe::GuiWidget_FindChildByName(cloneSubtree12, &local5.field_6BC, 1), &local5.field_A18);
            local5.field_6BC.destroy();
            exe::function_57F350(advance(&string2, 20));
            value103 = at<s32>(&string2, 24);
            rewardsScreen = pointer<RewardsScreen>(at<s32>(&string2, 20));
            cloneSubtree10 = pointer<GuiWidget>(at<s32>(&string2, 28));
        }
        exe::NativeString_Assign(&local5.field_3F0, kText_vline1_FrameBox);
        auto* resolvedPosition15 = exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_3F0, 1), &place13);
        const s32 characters41 = local5.field_3F0.characters.address;
        at<float>(&string2, 48) = resolvedPosition15->y;
        if (characters41 != 0) {
            const s32 value115 = local5.field_3F0.length + 1;
            auto* singleton26 = exe::SizedStoragePool_GetSingleton(value115);
            exe::SizedStoragePool_ReturnBlock(singleton26, singleton26, characters41, value115, 1);
        }
        exe::NativeString_Assign(&local5.field_590, kText_vline1_FrameBox);
        auto* childByName22 = exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_590, 1);
        local5.field_840 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 48)));
        local5.field_844 = floatOf(string2.length);
        callVirtual(childByName22, 22 /* SetSize */, {&local5.field_840});
        local5.field_590.destroy();
        exe::NativeString_Assign(&local5.field_400, kText_vline2_FrameBox);
        auto* childByName23 = exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_400, 1);
        local5.field_9B0 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 48)));
        local5.field_9B4 = floatOf(string2.length);
        callVirtual(childByName23, 22 /* SetSize */, {&local5.field_9B0});
        local5.field_400.destroy();
        exe::NativeString_Assign(&local5.field_658, kText_vline3_FrameBox);
        auto* childByName24 = exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_658, 1);
        local5.field_850 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 48)));
        local5.field_854 = floatOf(string2.length);
        callVirtual(childByName24, 22 /* SetSize */, {&local5.field_850});
        local5.field_658.destroy();
        exe::NativeString_Assign(&local5.field_410, kText_vline4_FrameBox);
        auto* childByName25 = exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_410, 1);
        local5.field_910 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 48)));
        local5.field_914 = floatOf(string2.length);
        callVirtual(childByName25, 22 /* SetSize */, {&local5.field_910});
        local5.field_410.destroy();
        exe::NativeString_Assign(&local5.field_5A0, kText_row_line_FrameBox);
        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_5A0, 1), 22 /* SetSize */, {&local5.field_14});
        local5.field_5A0.destroy();
        exe::NativeString_Assign(&local5.field_420, kText_separator_line_FrameBox);
        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree10, &local5.field_420, 1), 22 /* SetSize */, {&local5.field_14});
        local5.field_420.destroy();
    }
    const s32 value116 = at<s32>(&string2, 16);
    Vec3 place15{};
    if (at<s32>(pointer<String>(value116), 212) != 0 || at<s32>(pointer<String>(value116), 224) != 0 || at<float>(pointer<String>(value116), 20) > 0.0 || at<s32>(pointer<String>(value116), 476) > 0 || at<s32>(pointer<String>(value116), 80) != 0) {
        RewardsScreen* rewardsScreen7 = pointer<RewardsScreen>(at<s32>(&string2, 64));
        g_E08C8B = 0;
        auto* cloneSubtree13 = exe::GuiWidget_CloneSubtree(rewardsScreen7->guiWidget_10C, rewardsScreen7->field_118);
        at<s32>(&string2, 20) = addressOf(cloneSubtree13);
        exe::GuiWidget_SetResolvedPosition(cloneSubtree13, advance(&string2, 52));
        exe::NativeString_Assign(&local5.field_430, kText_FE_scoring_command);
        exe::NativeString_Assign(&local5.field_718, kText_header_Text);
        exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_718, 1), 180, &local5.field_430, -1.0f, 1);
        local5.field_718.destroy();
        local5.field_430.destroy();
        exe::NativeString_Assign(&local5.field_440, kText_FE_scoring_command_type);
        exe::NativeString_Assign(&local5.field_5B0, kText_done_by_Text);
        exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_5B0, 1), 182, &local5.field_440, -1.0f, 1);
        local5.field_5B0.destroy();
        local5.field_440.destroy();
        exe::NativeString_Assign(&local5.field_170, kText_FE_scoring_command_amount);
        exe::NativeString_Assign(&local5.field_168, kText_done_to_Text);
        exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_168, 1), 184, &local5.field_170, -1.0f, 1);
        local5.field_168.destroy();
        local5.field_170.destroy();
        exe::NativeString_Assign(&local5.field_180, kText_damage_Text);
        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_180, 1), 13 /* SetVisible */, {0});
        local5.field_180.destroy();
        exe::NativeString_Assign(&local5.field_18C, kText_kills_Text);
        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_18C, 1), 13 /* SetVisible */, {0});
        local5.field_18C.destroy();
        exe::NativeString_Assign(&local5.field_19C, kText_vline1_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_19C, 1), &local5.field_6E4);
        local5.field_19C.destroy();
        exe::NativeString_Assign(&local5.field_1AC, kText_vline2_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_1AC, 1), &local5.field_6F8);
        local5.field_1AC.destroy();
        exe::NativeString_Assign(&local5.field_1BC, kText_vline3_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_1BC, 1), &local5.field_70C);
        local5.field_1BC.destroy();
        exe::NativeString_Assign(&local5.field_1CC, kText_vline4_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_1CC, 1), &local5.field_720);
        local5.field_1CC.destroy();
        exe::NativeString_Assign(&local5.field_1DC, kText_row_line_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_1DC, 1), &local5.field_734);
        local5.field_1DC.destroy();
        exe::NativeString_Assign(&local5.field_1EC, kText_separator_line_FrameBox);
        exe::GuiWidget_SetLocalPositionAndBounds(exe::GuiWidget_FindChildByName(cloneSubtree13, &local5.field_1EC, 1), &local5.field_668);
        local5.field_1EC.destroy();
        callVirtual(cloneSubtree13, 13 /* SetVisible */, {1});
        at<float>(&string2, 56) = float(double(place.y) - local5.field_5C.y + at<float>(&string2, 56));
        if (at<s32>(pointer<String>(value116), 212) != 0) {
            RewardsScreen* rewardsScreen8 = pointer<RewardsScreen>(at<s32>(&string2, 64));
            auto* cloneSubtree14 = exe::GuiWidget_CloneSubtree(rewardsScreen8->guiWidget_110, rewardsScreen8->field_118);
            at<s32>(&string2, 36) = addressOf(cloneSubtree14);
            exe::NativeString_Assign(&local5.field_20C, kText_FE_scoring_remaining);
            exe::NativeString_Assign(&local5.field_1FC, kText_done_by_value_Text);
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree14, &local5.field_1FC, 1), 194, &local5.field_20C, -1.0f, 1);
            local5.field_1FC.destroy();
            local5.field_20C.destroy();
            MissionScore* missionScore4 = pointer<MissionScore>(at<s32>(&string2, 36));
            local5.field_A30.field_0 = place.x;
            local5.field_A30.field_4 = at<float>(&string2, 56);
            local5.field_A30.field_8 = place.z;
            exe::GuiWidget_SetResolvedPosition(missionScore4, &local5.field_A30);
            callVirtual(missionScore4, 13, {1});
            const s32 value117 = at<s32>(&string2, 16);
            s32 value118 = at<s32>(pointer<u8>(at<s32>(pointer<String>(value117), 208)), 0);
            GuiWidget* guiWidget3 = pointer<GuiWidget>(value117 + 204);
            at<s32>(&string2, 32) = value118;
            at<s32>(&string2, 28) = addressOf(guiWidget3);
            s32 value119{};
            s32 remainingUnitPoints{};
            s32 fromInt13{};
            s32 concat6{};
            RewardsScreen* rewardsScreen9{};
            GuiWidget* cloneSubtree15{};
            s32 assign6{};
            s32 constructPrefixedHeader3{};
            s32 assign7{};
            s32 value120{};
            for (;;) {
                const s32 value121 = at<s32>(&string2, 16);
                const s32 value122 = at<s32>(pointer<String>(value121), 208);
                checked::checkIteratorOwner(addressOf(guiWidget3), u32(value121) + 204);
                if (value118 == value122) break;
                checked::checkIteratorNode(addressOf(guiWidget3), value118);
                if (at<s32>(pointer<char>(value118), 12) == 0) {
                    checked::checkIterator(u32(value118) != at<u32>(addressOf(guiWidget3), 4));
                    s32 characters42 = at<s32>(pointer<u8>(at<s32>(pointer<char>(value118), 20)), 0);
                    MissionScore* length3 = pointer<MissionScore>(value118 + 16);
                    string2.characters.address = characters42;
                    string2.length = addressOf(length3);
                    for (;;) {
                        checked::checkIterator(u32(value118) != at<u32>(addressOf(guiWidget3), 4));
                        value119 = at<s32>(pointer<char>(value118), 20);
                        checked::checkIteratorOwner(addressOf(length3), u32(value118) + 16);
                        if (characters42 == value119) break;
                        checked::checkIterator(addressOf(length3) != 0);
                        if (u32(characters42) == at<u32>(addressOf(length3), 4)) {
                            checked::checkIterator(false);
                            checked::checkIterator(u32(characters42) != at<u32>(addressOf(length3), 4));
                        }
                        remainingUnitPoints = exe::ScoreTable_RemainingUnitPoints(g_E188A8->scoreTable_21A0, at<s32>(pointer<String>(characters42), 12), at<s32>(pointer<u8>(at<s32>(&string2, 16)), 8));
                        rewardsScreen9 = pointer<RewardsScreen>(at<s32>(&string2, 64));
                        value120 = remainingUnitPoints * at<s32>(pointer<String>(characters42), 16);
                        cloneSubtree15 = exe::GuiWidget_CloneSubtree(rewardsScreen9->guiWidget_114, rewardsScreen9->field_118);
                        exe::NativeString_Assign(&local5.field_21C, kText_damage_value_Text);
                        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree15, &local5.field_21C, 1), 13 /* SetVisible */, {0});
                        local5.field_21C.destroy();
                        exe::NativeString_Assign(&local5.field_22C, kText_kills_value_Text);
                        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree15, &local5.field_22C, 1), 13 /* SetVisible */, {0});
                        local5.field_22C.destroy();
                        exe::NativeString_Assign(&local5.field_23C, kText_total_value_Text);
                        fromInt13 = exe::NativeString_FromInt(&local5.field_860, value120);
                        exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree15, &local5.field_23C, 1), -1, fromInt13, 0);
                        local5.field_860.destroy();
                        local5.field_23C.destroy();
                        exe::NativeString_Assign(&local5.field_24C, kText_done_to_value_Text);
                        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree15, &local5.field_24C, 1), 22 /* SetSize */, {&local5.field_1C});
                        local5.field_24C.destroy();
                        exe::NativeString_Assign(&local5.field_25C, kText_done_to_value_Text);
                        assign6 = exe::NativeString_Assign(&local5.field_9A0, s32(game::exe::var::rdata::rdata_CE584C));
                        assign7 = exe::NativeString_Assign(&local5.field_880, kText_x);
                        checked::checkIterator(u32(characters42) != at<u32>(string2.length, 4));
                        constructPrefixedHeader3 = exe::NativeString_ConstructPrefixedHeader(&local5.field_920, *advance(table_E0B5E0, s32(u32(at<s32>(pointer<String>(characters42), 12)) * 4)), assign6, assign7);
                        checked::checkIterator(u32(characters42) != at<u32>(string2.length, 4));
                        concat6 = exe::NativeString_Concat(exe::NativeString_ConcatInt(constructPrefixedHeader3, &local5.field_870, at<s32>(pointer<String>(characters42), 16)), &local5.field_970, assign6);
                        exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree15, &local5.field_25C, 1), assign6, concat6, -1.0f, 1);
                        local5.field_970.destroy();
                        local5.field_870.destroy();
                        local5.field_920.destroy();
                        local5.field_880.destroy();
                        local5.field_9A0.destroy();
                        local5.field_25C.destroy();
                        local5.field_A48.field_0 = place3.x;
                        local5.field_A48.field_4 = at<float>(&string2, 56);
                        local5.field_A48.field_8 = place3.z;
                        exe::GuiWidget_SetResolvedPosition(cloneSubtree15, &local5.field_A48);
                        callVirtual(cloneSubtree15, 13 /* SetVisible */, {1});
                        at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.030555555829778314);
                        exe::function_57F4A0(&string2);
                        characters42 = string2.characters.address;
                        value118 = at<s32>(&string2, 32);
                        length3 = pointer<MissionScore>(string2.length);
                        guiWidget3 = pointer<GuiWidget>(at<s32>(&string2, 28));
                    }
                }
                exe::function_57F430(advance(&string2, 28));
                value118 = at<s32>(&string2, 32);
                guiWidget3 = pointer<GuiWidget>(at<s32>(&string2, 28));
                missionScore4 = pointer<MissionScore>(at<s32>(&string2, 36));
            }
            at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.0027777778450399637);
            exe::NativeString_Assign(&local5.field_26C, kText_row_line_FrameBox);
            callVirtual(exe::GuiWidget_FindChildByName(missionScore4, &local5.field_26C, 1), 22 /* SetSize */, {&local5});
            local5.field_26C.destroy();
            exe::NativeString_Assign(&local5.field_27C, kText_row_line_FrameBox);
            local5.field_A60.field_0 = place2.x;
            local5.field_A60.field_4 = at<float>(&string2, 56);
            local5.field_A60.field_8 = place2.z;
            exe::GuiWidget_SetResolvedPosition(exe::GuiWidget_FindChildByName(missionScore4, &local5.field_27C, 1), &local5.field_A60);
            local5.field_27C.destroy();
        }
        const s32 value123 = at<s32>(&string2, 16);
        if (at<s32>(pointer<String>(value123), 224) != 0) {
            RewardsScreen* rewardsScreen10 = pointer<RewardsScreen>(at<s32>(&string2, 64));
            auto* cloneSubtree16 = exe::GuiWidget_CloneSubtree(rewardsScreen10->guiWidget_110, rewardsScreen10->field_118);
            string2.length = addressOf(cloneSubtree16);
            exe::NativeString_Assign(&local5.field_29C, kText_FE_scoring_suicide);
            exe::NativeString_Assign(&local5.field_28C, kText_done_by_value_Text);
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree16, &local5.field_28C, 1), 209, &local5.field_29C, -1.0f, 1);
            local5.field_28C.destroy();
            local5.field_29C.destroy();
            local5.field_A78.field_0 = place.x;
            local5.field_A78.field_4 = at<float>(&string2, 56);
            local5.field_A78.field_8 = place.z;
            exe::GuiWidget_SetResolvedPosition(cloneSubtree16, &local5.field_A78);
            callVirtual(cloneSubtree16, 13 /* SetVisible */, {1});
            s32 value124 = at<s32>(pointer<u8>(at<s32>(pointer<String>(value123), 220)), 0);
            GuiWidget* guiWidget4 = pointer<GuiWidget>(value123 + 216);
            at<s32>(&string2, 32) = value124;
            at<s32>(&string2, 28) = addressOf(guiWidget4);
            for (;;) {
                const s32 value125 = at<s32>(&string2, 16);
                const s32 value126 = at<s32>(pointer<String>(value125), 220);
                checked::checkIteratorOwner(addressOf(guiWidget4), u32(value125) + 216);
                if (value124 == value126) break;
                checked::checkIterator(addressOf(guiWidget4) != 0);
                if (u32(value124) == at<u32>(addressOf(guiWidget4), 4)) {
                    checked::checkIterator(false);
                    checked::checkIterator(u32(value124) != at<u32>(addressOf(guiWidget4), 4));
                }
                const s32 suicidePoints = exe::ScoreTable_SuicidePoints(g_E188A8->scoreTable_21A0, at<s32>(pointer<char>(value124), 12), at<s32>(&string2, 44), at<s32>(pointer<u8>(at<s32>(&string2, 16)), 4));
                RewardsScreen* rewardsScreen11 = pointer<RewardsScreen>(at<s32>(&string2, 64));
                const s32 value127 = suicidePoints * at<s32>(pointer<char>(value124), 16);
                auto* cloneSubtree17 = exe::GuiWidget_CloneSubtree(rewardsScreen11->guiWidget_114, rewardsScreen11->field_118);
                exe::NativeString_Assign(&local5.field_2AC, kText_damage_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree17, &local5.field_2AC, 1), 13 /* SetVisible */, {0});
                local5.field_2AC.destroy();
                exe::NativeString_Assign(&local5.field_2BC, kText_kills_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree17, &local5.field_2BC, 1), 13 /* SetVisible */, {0});
                local5.field_2BC.destroy();
                exe::NativeString_Assign(&local5.field_2CC, kText_total_value_Text);
                const s32 fromInt14 = exe::NativeString_FromInt(&local5.field_890, value127);
                exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree17, &local5.field_2CC, 1), -1, fromInt14, 0);
                local5.field_890.destroy();
                local5.field_2CC.destroy();
                local5.field_C34 = float(0.699999988079071);
                local5.field_C38 = float(0.10000000149011612);
                local5.field_C3C = float(0.10000000149011612);
                local5.field_C40 = float(1.0);
                exe::NativeString_Assign(&local5.field_2DC, kText_total_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree17, &local5.field_2DC, 1), 20 /* SetColor */, {&local5.field_C34});
                local5.field_2DC.destroy();
                exe::NativeString_Assign(&local5.field_2EC, kText_done_to_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree17, &local5.field_2EC, 1), 22 /* SetSize */, {&local5.field_1C});
                local5.field_2EC.destroy();
                exe::NativeString_Assign(&local5.field_2FC, kText_done_to_value_Text);
                const s32 assign8 = exe::NativeString_Assign(&local5.field_940, s32(game::exe::var::rdata::rdata_CE584C));
                const s32 assign9 = exe::NativeString_Assign(&local5.field_8B0, kText_x);
                checked::checkIterator(u32(value124) != at<u32>(at<u32>(&string2, 28), 4));
                const s32 constructPrefixedHeader4 = exe::NativeString_ConstructPrefixedHeader(&local5.field_980, *advance(table_E0B5E0, s32(u32(at<s32>(pointer<char>(value124), 12)) * 4)), assign8, assign9);
                checked::checkIterator(u32(value124) != at<u32>(at<u32>(&string2, 28), 4));
                const s32 concat7 = exe::NativeString_Concat(exe::NativeString_ConcatInt(constructPrefixedHeader4, &local5.field_8A0, at<s32>(pointer<char>(value124), 16)), &local5.field_930, assign8);
                exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree17, &local5.field_2FC, 1), assign8, concat7, -1.0f, 1);
                local5.field_930.destroy();
                local5.field_8A0.destroy();
                local5.field_980.destroy();
                local5.field_8B0.destroy();
                local5.field_940.destroy();
                local5.field_2FC.destroy();
                local5.field_B64 = float(0.699999988079071);
                local5.field_B68 = float(0.10000000149011612);
                local5.field_B6C = float(0.10000000149011612);
                local5.field_B70 = float(1.0);
                exe::NativeString_Assign(&local5.field_30C, kText_done_to_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree17, &local5.field_30C, 1), 20 /* SetColor */, {&local5.field_B64});
                local5.field_30C.destroy();
                local5.field_A90.field_0 = place3.x;
                local5.field_A90.field_4 = at<float>(&string2, 56);
                local5.field_A90.field_8 = place3.z;
                exe::GuiWidget_SetResolvedPosition(cloneSubtree17, &local5.field_A90);
                callVirtual(cloneSubtree17, 13 /* SetVisible */, {1});
                at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.030555555829778314);
                exe::function_57F4A0(advance(&string2, 28));
                value124 = at<s32>(&string2, 32);
                guiWidget4 = pointer<GuiWidget>(at<s32>(&string2, 28));
                cloneSubtree16 = pointer<GuiWidget>(string2.length);
            }
            at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.0027777778450399637);
            exe::NativeString_Assign(&local5.field_31C, kText_row_line_FrameBox);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree16, &local5.field_31C, 1), 22 /* SetSize */, {&local5});
            local5.field_31C.destroy();
            exe::NativeString_Assign(&local5.field_32C, kText_row_line_FrameBox);
            local5.field_9E8.missionRecord_C.address = bitsOf(place2.x);
            at<float>(&local5, 2552) = at<float>(&string2, 56);
            at<float>(&local5, 2556) = place2.z;
            exe::GuiWidget_SetResolvedPosition(exe::GuiWidget_FindChildByName(cloneSubtree16, &local5.field_32C, 1), &local5.field_9E8.missionRecord_C);
            local5.field_32C.destroy();
        }
        const s32 value128 = at<s32>(&string2, 16);
        if (at<float>(pointer<String>(value128), 20) > 0.0) {
            RewardsScreen* rewardsScreen12 = pointer<RewardsScreen>(at<s32>(&string2, 64));
            auto* cloneSubtree18 = exe::GuiWidget_CloneSubtree(rewardsScreen12->guiWidget_110, rewardsScreen12->field_118);
            exe::NativeString_Assign(&local5.field_34C, kText_FE_scoring_mapusage);
            exe::NativeString_Assign(&local5.field_33C, kText_done_by_value_Text);
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree18, &local5.field_33C, 1), 226, &local5.field_34C, -1.0f, 1);
            local5.field_33C.destroy();
            local5.field_34C.destroy();
            local5.field_9D0.missionRecord_C.address = bitsOf(place.x);
            at<float>(&local5, 2528) = at<float>(&string2, 56);
            at<float>(&local5, 2532) = place.z;
            exe::GuiWidget_SetResolvedPosition(cloneSubtree18, &local5.field_9D0.missionRecord_C);
            callVirtual(cloneSubtree18, 13 /* SetVisible */, {1});
            const s32 mapUsagePoints = exe::ScoreTable_MapUsagePoints(g_E188A8->scoreTable_21A0, at<s32>(pointer<String>(value128), 20));
            auto* cloneSubtree19 = exe::GuiWidget_CloneSubtree(rewardsScreen12->guiWidget_114, rewardsScreen12->field_118);
            exe::NativeString_Assign(&local5.field_35C, kText_damage_value_Text);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree19, &local5.field_35C, 1), 13 /* SetVisible */, {0});
            local5.field_35C.destroy();
            exe::NativeString_Assign(&local5.field_36C, kText_kills_value_Text);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree19, &local5.field_36C, 1), 13 /* SetVisible */, {0});
            local5.field_36C.destroy();
            exe::NativeString_Assign(&local5.field_37C, kText_total_value_Text);
            const s32 fromInt15 = exe::NativeString_FromInt(&local5.field_8C0, mapUsagePoints);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree19, &local5.field_37C, 1), 230, fromInt15, 0);
            local5.field_8C0.destroy();
            local5.field_37C.destroy();
            s32 value129 = s32(at<float>(pointer<u8>(at<s32>(&string2, 16)), 20));
            if (value129 < 3600) {
                if (value129 < 60) {
                    if (value129 <= 0) value129 = 1;
                    exe::sprintf(&local5.field_C44, kText_d, value129);
                }
                else {
                    const s32 value130 = value129 / 60;
                    const s32 value131 = value130;
                    exe::sprintf(&local5.field_C44, kText_d_02d, value131, value129 - value131 * 60);
                }
            }
            else {
                const s32 value132 = value129 / 3600;
                const s32 value133 = value132;
                const s32 value134 = value129 - value133 * 3600;
                exe::sprintf(&local5.field_C44, kText_d_02d_02d, value133, value134 / 60, value134 % 60);
            }
            exe::NativeString_Assign(&local5.field_38C, kText_done_to_value_Text);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree19, &local5.field_38C, 1), 22 /* SetSize */, {&local5.field_1C});
            local5.field_38C.destroy();
            exe::NativeString_Assign(&local5.field_3AC, &local5.field_C44);
            exe::NativeString_Assign(&local5.field_39C, kText_done_to_value_Text);
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree19, &local5.field_39C, 1), 233, &local5.field_3AC, -1.0f, 0);
            local5.field_39C.destroy();
            local5.field_3AC.destroy();
            local5.field_9E8.field_0 = place3.x;
            local5.field_9E8.field_4 = at<float>(&string2, 56);
            local5.field_9E8.field_8 = place3.z;
            exe::GuiWidget_SetResolvedPosition(cloneSubtree19, &local5.field_9E8);
            callVirtual(cloneSubtree19, 13 /* SetVisible */, {1});
            string2.length = bitsOf(float(at<float>(&string2, 56) + 0.030555555829778314));
            at<float>(&string2, 56) = float(floatOf(string2.length) + 0.0027777778450399637);
            exe::NativeString_Assign(&local5.field_3BC, kText_row_line_FrameBox);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree18, &local5.field_3BC, 1), 22 /* SetSize */, {&local5});
            local5.field_3BC.destroy();
            exe::NativeString_Assign(&local5.field_3CC, kText_row_line_FrameBox);
            local5.field_AC0.field_0 = place2.x;
            local5.field_AC0.field_4 = at<float>(&string2, 56);
            local5.field_AC0.field_8 = place2.z;
            exe::GuiWidget_SetResolvedPosition(exe::GuiWidget_FindChildByName(cloneSubtree18, &local5.field_3CC, 1), &local5.field_AC0);
            local5.field_3CC.destroy();
        }
        if (at<s32>(pointer<u8>(at<s32>(&string2, 16)), 476) > 0) {
            RewardsScreen* rewardsScreen13 = pointer<RewardsScreen>(at<s32>(&string2, 64));
            auto* cloneSubtree20 = exe::GuiWidget_CloneSubtree(rewardsScreen13->guiWidget_110, rewardsScreen13->field_118);
            exe::NativeString_Assign(&local5.field_3E8, kText_FE_scoring_badge);
            exe::NativeString_Assign(&local5.field_68, kText_done_by_value_Text);
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree20, &local5.field_68, 1), 237, &local5.field_3E8, -1.0f, 1);
            local5.field_68.destroy();
            local5.field_3E8.destroy();
            local5.field_AD8.field_0 = place.x;
            local5.field_AD8.field_4 = at<float>(&string2, 56);
            local5.field_AD8.field_8 = place.z;
            exe::GuiWidget_SetResolvedPosition(cloneSubtree20, &local5.field_AD8);
            callVirtual(cloneSubtree20, 13 /* SetVisible */, {1});
            const s32 value135 = at<s32>(pointer<u8>(at<s32>(&string2, 16)), 476);
            auto* cloneSubtree21 = exe::GuiWidget_CloneSubtree(rewardsScreen13->guiWidget_114, rewardsScreen13->field_118);
            exe::NativeString_Assign(&local5.field_3F8, kText_damage_value_Text);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree21, &local5.field_3F8, 1), 13 /* SetVisible */, {0});
            local5.field_3F8.destroy();
            exe::NativeString_Assign(&local5.field_408, kText_kills_value_Text);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree21, &local5.field_408, 1), 13 /* SetVisible */, {0});
            local5.field_408.destroy();
            exe::NativeString_Assign(&local5.field_418, kText_total_value_Text);
            const s32 fromInt16 = exe::NativeString_FromInt(&local5.field_9C0, value135);
            exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree21, &local5.field_418, 1), 241, fromInt16, 0);
            local5.field_9C0.destroy();
            local5.field_418.destroy();
            exe::NativeString_Assign(&local5.field_428, kText_done_to_value_Text);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree21, &local5.field_428, 1), 22 /* SetSize */, {&local5.field_1C});
            local5.field_428.destroy();
            exe::NativeString_Assign(&local5.field_438, kText_done_to_value_Text);
            const s32 value136 = value135 / 100;
            const s32 fromInt17 = exe::NativeString_FromInt(&local5.field_8D0, value136);
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree21, &local5.field_438, 1), 244, fromInt17, -1.0f, 0);
            local5.field_8D0.destroy();
            local5.field_438.destroy();
            local5.field_AF0.field_0 = place3.x;
            local5.field_AF0.field_4 = at<float>(&string2, 56);
            local5.field_AF0.field_8 = place3.z;
            exe::GuiWidget_SetResolvedPosition(cloneSubtree21, &local5.field_AF0);
            callVirtual(cloneSubtree21, 13 /* SetVisible */, {1});
            string2.length = bitsOf(float(at<float>(&string2, 56) + 0.030555555829778314));
            at<float>(&string2, 56) = float(floatOf(string2.length) + 0.0027777778450399637);
            exe::NativeString_Assign(&local5.field_448, kText_row_line_FrameBox);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree20, &local5.field_448, 1), 22 /* SetSize */, {&local5});
            local5.field_448.destroy();
            exe::NativeString_Assign(&local5.field_458, kText_row_line_FrameBox);
            local5.field_B08.field_0 = place2.x;
            local5.field_B08.field_4 = at<float>(&string2, 56);
            local5.field_B08.field_8 = place2.z;
            exe::GuiWidget_SetResolvedPosition(exe::GuiWidget_FindChildByName(cloneSubtree20, &local5.field_458, 1), &local5.field_B08);
            local5.field_458.destroy();
        }
        const s32 value137 = at<s32>(&string2, 16);
        if (at<s32>(pointer<String>(value137), 80) != 0) {
            RewardsScreen* rewardsScreen14 = pointer<RewardsScreen>(at<s32>(&string2, 64));
            auto* cloneSubtree22 = exe::GuiWidget_CloneSubtree(rewardsScreen14->guiWidget_110, rewardsScreen14->field_118);
            at<s32>(&string2, 28) = addressOf(cloneSubtree22);
            exe::NativeString_Assign(&local5.field_478, kText_FE_scoring_missionspec);
            exe::NativeString_Assign(&local5.field_468, kText_done_by_value_Text);
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree22, &local5.field_468, 1), 248, &local5.field_478, -1.0f, 1);
            local5.field_468.destroy();
            local5.field_478.destroy();
            local5.field_B20.field_0 = place.x;
            local5.field_B20.field_4 = at<float>(&string2, 56);
            local5.field_B20.field_8 = place.z;
            exe::GuiWidget_SetResolvedPosition(cloneSubtree22, &local5.field_B20);
            callVirtual(cloneSubtree22, 13 /* SetVisible */, {1});
            s32 value138 = at<s32>(pointer<u8>(at<s32>(pointer<String>(value137), 76)), 0);
            s32 length4 = value137 + 72;
            string2.length = length4;
            at<s32>(&string2, 40) = value138;
            at<s32>(&string2, 36) = length4;
            for (;;) {
                const s32 characters43 = pointer<String>(length4)->characters.address;
                checked::checkIteratorOwner(at<u32>(&string2, 36), length4);
                if (value138 == characters43) break;
                RewardsScreen* rewardsScreen15 = pointer<RewardsScreen>(at<s32>(&string2, 64));
                auto* cloneSubtree23 = exe::GuiWidget_CloneSubtree(rewardsScreen15->guiWidget_114, rewardsScreen15->field_118);
                exe::NativeString_Assign(&local5.field_488, kText_damage_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree23, &local5.field_488, 1), 13 /* SetVisible */, {0});
                local5.field_488.destroy();
                exe::NativeString_Assign(&local5.field_498, kText_kills_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree23, &local5.field_498, 1), 13 /* SetVisible */, {0});
                local5.field_498.destroy();
                exe::NativeString_Assign(&local5.field_4A8, kText_total_value_Text);
                checked::checkIteratorNode(at<u32>(&string2, 36), value138);
                const s32 value139 = value138 + 12;
                const s32 fromInt18 = exe::NativeString_FromInt(&local5.field_7E0, at<s32>(pointer<String>(value138), 20));
                exe::GuiText_SetLocalisedSource(exe::GuiWidget_FindChildByName(cloneSubtree23, &local5.field_4A8, 1), -1, fromInt18, 0);
                local5.field_7E0.destroy();
                local5.field_4A8.destroy();
                exe::NativeString_Assign(&local5.field_4B8, kText_done_to_value_Text);
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree23, &local5.field_4B8, 1), 22 /* SetSize */, {&local5.field_1C});
                local5.field_4B8.destroy();
                exe::NativeString_Assign(&local5.field_4C8, kText_done_to_value_Text);
                checked::checkIterator(u32(value138) != at<u32>(at<u32>(&string2, 36), 4));
                exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree23, &local5.field_4C8, 1), -1, value139, -1.0f, 1);
                local5.field_4C8.destroy();
                local5.field_B38.field_0 = place3.x;
                local5.field_B38.field_4 = at<float>(&string2, 56);
                local5.field_B38.field_8 = place3.z;
                exe::GuiWidget_SetResolvedPosition(cloneSubtree23, &local5.field_B38);
                callVirtual(cloneSubtree23, 13 /* SetVisible */, {1});
                at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.030555555829778314);
                exe::STL_NativeStringIntTree_IncrementIterator(advance(&string2, 36));
                value138 = at<s32>(&string2, 40);
                length4 = string2.length;
                cloneSubtree22 = pointer<GuiWidget>(at<s32>(&string2, 28));
            }
            at<float>(&string2, 56) = float(at<float>(&string2, 56) + 0.0027777778450399637);
            exe::NativeString_Assign(&local5.field_4D8, kText_row_line_FrameBox);
            callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree22, &local5.field_4D8, 1), 22 /* SetSize */, {&local5});
            local5.field_4D8.destroy();
            exe::NativeString_Assign(&local5.field_4E8, kText_row_line_FrameBox);
            local5.field_A00.missionRecord_C.address = bitsOf(place2.x);
            at<float>(&local5, 2576) = at<float>(&string2, 56);
            at<float>(&local5, 2580) = place2.z;
            exe::GuiWidget_SetResolvedPosition(exe::GuiWidget_FindChildByName(cloneSubtree22, &local5.field_4E8, 1), &local5.field_A00.missionRecord_C);
            local5.field_4E8.destroy();
        }
        exe::NativeString_Assign(&local5.field_4F8, kText_vline1_FrameBox);
        const s32 value140 = at<s32>(&string2, 20);
        auto* resolvedPosition16 = exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(value140, &local5.field_4F8, 1), &place15);
        const s32 characters44 = local5.field_4F8.characters.address;
        at<float>(&string2, 36) = resolvedPosition16->y;
        if (characters44 != 0) {
            const s32 value141 = local5.field_4F8.length + 1;
            auto* singleton27 = exe::SizedStoragePool_GetSingleton(value141);
            exe::SizedStoragePool_ReturnBlock(singleton27, singleton27, characters44, value141, 1);
        }
        exe::NativeString_Assign(&local5.field_508, kText_vline1_FrameBox);
        auto* childByName26 = exe::GuiWidget_FindChildByName(value140, &local5.field_508, 1);
        local5.field_7E8 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 36)));
        local5.field_7EC = floatOf(string2.length);
        callVirtual(childByName26, 22 /* SetSize */, {&local5.field_7E8});
        local5.field_508.destroy();
        exe::NativeString_Assign(&local5.field_70, kText_vline2_FrameBox);
        callVirtual(exe::GuiWidget_FindChildByName(value140, &local5.field_70, 1), 13 /* SetVisible */, {0});
        local5.field_70.destroy();
        exe::NativeString_Assign(&local5.field_78, kText_vline3_FrameBox);
        callVirtual(exe::GuiWidget_FindChildByName(value140, &local5.field_78, 1), 13 /* SetVisible */, {0});
        local5.field_78.destroy();
        exe::NativeString_Assign(&local5.field_88, kText_vline4_FrameBox);
        auto* childByName27 = exe::GuiWidget_FindChildByName(value140, &local5.field_88, 1);
        local5.field_7F8 = at<float>(&string2, 68);
        string2.length = bitsOf(float(double(at<float>(&string2, 56)) - at<float>(&string2, 36)));
        local5.field_7FC = floatOf(string2.length);
        callVirtual(childByName27, 22 /* SetSize */, {&local5.field_7F8});
        local5.field_88.destroy();
        exe::NativeString_Assign(&local5.field_98, kText_row_line_FrameBox);
        callVirtual(exe::GuiWidget_FindChildByName(value140, &local5.field_98, 1), 22 /* SetSize */, {&local5.field_14});
        local5.field_98.destroy();
        exe::NativeString_Assign(&local5.field_A8, kText_separator_line_FrameBox);
        callVirtual(exe::GuiWidget_FindChildByName(value140, &local5.field_A8, 1), 22 /* SetSize */, {&local5.field_14});
        const s32 characters45 = local5.field_A8.characters.address;
        if (characters45 == 0) {
            rewardsScreen = pointer<RewardsScreen>(0xFFFFFFFF);
        }
        else {
            const s32 value142 = local5.field_A8.length + 1;
            auto* singleton28 = exe::SizedStoragePool_GetSingleton(value142);
            exe::SizedStoragePool_ReturnBlock(singleton28, singleton28, characters45, value142, 1);
            rewardsScreen = pointer<RewardsScreen>(0xFFFFFFFF);
        }
    }
    RewardsScreen* rewardsScreen16 = pointer<RewardsScreen>(at<s32>(&string2, 64));
    auto* guiWidget_108 = rewardsScreen16->guiWidget_108.get();
    local2.field_0 = at<float>(&string2, 56);
    auto* size12 = exe::GuiWidget_GetSize(guiWidget_108);
    auto* guiWidget_1082 = rewardsScreen16->guiWidget_108.get();
    local2.field_0 -= size12->field_4;
    Vec3 place17{};
    auto* resolvedPosition17 = exe::GuiWidget_GetResolvedPosition(guiWidget_1082, &place17);
    string2.length = bitsOf(float(local2.field_0 - resolvedPosition17->y));
    exe::GuiScroller_SetScrollRange(&rewardsScreen16->field_128, string2.length);
    auto* missionScoring13 = g_E188A8.get();
    g_E08C8C = 0;
    if (part<u8>(missionScoring13->items_18CC, 1559) != 0 && g_F8A2FC->field_4D != 0) {
        auto* profile = &missionScoring13->field_650;
        g_E08C8C = 1;
        at<s32>(&string2, 44) = addressOf(profile);
        const s32 value143 = exe::SessionFilter_ReadRankSetting(profile);
        s32 value144 = value143 - 1;
        if (value143 - 1 >= 0) {
            if (value144 > 19) value144 = 19;
        }
        else {
            value144 = 0;
        }
        exe::GuiText_SetLocalisedCString(rewardsScreen16->guiText_204, rewardsScreen, table_E08E00[value144], 1);
        callVirtual(rewardsScreen16->field_208.get(), 34, {value144, 0, 1.0f});
        s32 value146{};
        if (exe::SessionFilter_ReadRankSetting(profile) == 20) {
            value146 = 0;
        }
        else {
            exe::NativeString_Assign(&string3, kText_RANK);
            at<s32>(&string2, 12) |= 0x100u;
            auto* record = exe::AwardTable_FindRecord(g_E19900 + 16, &string3);
            const s32 value145 = value144 + 1;
            checked::checkIndex<4>(advance(record, 0x44), value145);
            value146 = at<s32>(record->field_48.get(), s32(u32(value145) * 4));
        }
        if (at<s32>(&string2, 12) & 0x100u) {
            const s32 characters46 = string3.characters.address;
            at<s32>(&string2, 12) &= 0xFFFFFEFFu;
            if (characters46 != 0) {
                String* string18 = pointer<String>(string3.length + 1);
                auto* singleton29 = exe::SizedStoragePool_GetSingleton(characters46);
                exe::SizedStoragePool_ReturnBlock(singleton29, singleton29, characters46, string18, 1);
            }
        }
        s32 value147{};
        if (exe::SessionFilter_ReadRankSetting(at<s32>(&string2, 44)) <= 1) {
            value147 = 0;
        }
        else {
            exe::NativeString_Assign(&string3, kText_RANK);
            at<s32>(&string2, 12) |= 0x200u;
            auto* record2 = exe::AwardTable_FindRecord(g_E19900 + 16, &string3);
            checked::checkIndex<4>(advance(record2, 0x44), value144);
            value147 = at<s32>(record2->field_48.get(), s32(u32(value144) * 4));
        }
        if (at<s32>(&string2, 12) & 0x200u) string3.destroy();
        s32 sumMultiScores{};
        do {
            sumMultiScores = exe::MissionProgress_SumMultiScores(at<s32>(pointer<u8>(at<s32>(&string2, 44)), 100));
            const s32 value148 = at<s32>(pointer<u8>(at<s32>(&string2, 44)), 48);
            s32 characters47{};
            s32 length5{};
            if (value148 == -1) {
                const s32 fromInt19 = exe::NativeString_FromInt(&local5.field_808, sumMultiScores);
                exe::GuiText_SetLocalisedSource(rewardsScreen16->guiText_200, value146, fromInt19, 0);
                characters47 = local5.field_808.characters.address;
                if (characters47 == 0) break;
                length5 = local5.field_808.length;
            }
            else {
                const s32 fromInt20 = exe::NativeString_FromInt(&local5.field_818, sumMultiScores - value148);
                exe::GuiText_SetLocalisedSource(rewardsScreen16->guiText_200, value146, fromInt20, 0);
                characters47 = local5.field_818.characters.address;
                if (characters47 == 0) break;
                length5 = local5.field_818.length;
            }
            const s32 value149 = length5 + 1;
            auto* singleton30 = exe::SizedStoragePool_GetSingleton(value149);
            exe::SizedStoragePool_ReturnBlock(singleton30, singleton30, characters47, value149, 1);
        } while (false);
        if (value146 == 0) {
            at<float>(&string2, 68) = float(1.0);
            at<float>(&string2, 36) = float(1.0);
        }
        else {
            const s32 value150 = at<s32>(pointer<u8>(at<s32>(&string2, 44)), 48);
            if (value150 < value147) {
                at<float>(&string2, 68) = float(0.0);
            }
            else {
                string2.length = value150 - value147;
                const double value151 = double(string2.length);
                string2.length = value146 - value147;
                at<float>(&string2, 68) = float(value151 / double(string2.length));
            }
            string2.length = sumMultiScores - value147;
            const double value152 = double(string2.length);
            string2.length = value146 - value147;
            at<float>(&string2, 36) = float(value152 / double(string2.length));
        }
        do {
            at<s32>(pointer<u8>(at<s32>(&string2, 44)), 48) = sumMultiScores;
            s32 characters48{};
            s32 value153{};
            s32 characters49{};
            if (value146 == 0) {
                const s32 fromInt21 = exe::NativeString_FromInt(&local5.field_868, sumMultiScores);
                exe::GuiText_SetLocalisedSource(rewardsScreen16->guiText_1FC, value146, fromInt21, 0);
                characters48 = local5.field_868.characters.address;
                if (characters48 == 0) break;
                characters49 = local5.field_868.length + 1;
                value153 = characters49;
            }
            else {
                exe::NativeString_Assign(&string3, kText_x_);
                const s32 fromInt22 = exe::NativeString_FromInt(&local5.field_858, value146);
                const s32 concat8 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_FromInt(&local5.field_848, sumMultiScores), &local5.field_838, &string3), &local5.field_828, fromInt22);
                exe::GuiText_SetLocalisedSource(rewardsScreen16->guiText_1FC, value146, concat8, 0);
                local5.field_828.destroy();
                local5.field_838.destroy();
                local5.field_848.destroy();
                local5.field_858.destroy();
                characters49 = string3.characters.address;
                if (characters49 == 0) break;
                value153 = string3.length + 1;
                characters48 = characters49;
            }
            auto* singleton31 = exe::SizedStoragePool_GetSingleton(characters49);
            exe::SizedStoragePool_ReturnBlock(singleton31, singleton31, characters48, value153, 1);
        } while (false);
        auto* size13 = exe::GuiWidget_GetSize(rewardsScreen16->guiWidget_20C);
        auto* guiWidget_214 = rewardsScreen16->guiWidget_214.get();
        at<float>(&string2, 28) = size13->field_4;
        auto* size14 = exe::GuiWidget_GetSize(guiWidget_214);
        string2.length = bitsOf(size14->field_0);
        local5.field_28 = at<float>(&string2, 28);
        const double value154 = floatOf(string2.length) - 0.00625;
        string2.length = bitsOf(float(1.0));
        local5.field_24 = float(value154);
        rewardsScreen16->pulseRising = 0;
        at<float>(&string2, 28) = float(0.0);
        const double clampByPointer = exe::Float_ClampByPointer(advance(&string2, 36), advance(&string2, 28), &string2);
        string2.length = bitsOf(float(1.0));
        rewardsScreen16->growTo = float(clampByPointer * local5.field_24);
        at<float>(&string2, 28) = float(0.0);
        const double clampByPointer2 = exe::Float_ClampByPointer(advance(&string2, 68), advance(&string2, 28), &string2);
        local5.field_24 = float(clampByPointer2 * local5.field_24);
        callVirtual(rewardsScreen16->guiWidget_20C.get(), 22 /* SetSize */, {&local5.field_24});
        callVirtual(rewardsScreen16->pulsing.get(), 22, {&local5.field_24});
        missionScoring13 = g_E188A8.get();
    }
    g_E08C8D = 0;
    String string{};
    struct { AwardRecord part; u8 rest[56]; } awardRecord_{};
    AwardRecord& awardRecord = awardRecord_.part;
    if (part<u8>(missionScoring13->items_18CC, 1559) != 0 || rewardsScreen16->saveSlot != 0) {
        const bool hasPendingAwards = exe::Profile_HasPendingAwards(&missionScoring13->field_650);
        auto* p4 = &rewardsScreen16->field_238 + 16;
        g_E08C8D = hasPendingAwards;
        const s32 value155 = at<s32>(p4, 4);
        at<s32>(&string2, 28) = addressOf(p4);
        const s32 value156 = value155 != 0 ? at<s32>(p4, 8) - value155 >> 4 : 0;
        g_E08C8D = u8(g_E08C8D | (value156 != 0));
        g_E08C8D = u8(g_E08C8D | (at<s32>(pointer<u8>(at<s32>(&string2, 16)), 476) > 0));
        auto* localPosition9 = exe::GuiWidget_GetLocalPosition(rewardsScreen16->guiWidget_18C);
        local5.field_8 = localPosition9->x;
        local5.field_C = localPosition9->y;
        local5.field_10 = localPosition9->z;
        exe::function_61E610(advance(&string2, 20), at<s32>(p4, 4), p4);
        for (;;) {
            exe::function_61E610(&string4, at<s32>(p4, 8), p4);
            checked::checkIteratorOwner(at<u32>(&string2, 20), string4.length);
            if (at<s32>(&string2, 24) == s32(string4.characters.address)) break;
            auto* cloneSubtree24 = exe::GuiWidget_CloneSubtree(rewardsScreen16->guiWidget_18C, rewardsScreen16->field_188);
            exe::NativeString_Assign(&local5.field_B8, kText_award_Icon);
            auto* childByName28 = exe::GuiWidget_FindChildByName(cloneSubtree24, &local5.field_B8, 1);
            local5.field_B8.destroy();
            checked::checkIterator(at<u32>(&string2, 20) != 0);
            const s32 value157 = at<s32>(&string2, 24);
            checked::checkIterator(u32(value157) < at<u32>(at<u32>(&string2, 20), 8));
            exe::IconAtlas_ApplyById(g_E198AC->iconAtlas_70, at<s32>(pointer<char>(value157), 4), childByName28);
            exe::NativeString_Assign(&local5.field_C8, kText_award_title_Text);
            auto* childByName29 = exe::GuiWidget_FindChildByName(cloneSubtree24, &local5.field_C8, 1);
            local5.field_C8.destroy();
            checked::checkIterator(u32(value157) < at<u32>(at<u32>(&string2, 20), 8));
            exe::GuiText_SetLocalisedSource(childByName29, childByName28, exe::NativeString_ConstructPrefixedHeader(&local5.field_878, kText_FE_scoring_unlockedunit, childByName28, value157 + 8), 1);
            local5.field_878.destroy();
            exe::NativeString_Assign(&local5.field_D8, kText_award_detail_Text);
            auto* childByName30 = exe::GuiWidget_FindChildByName(cloneSubtree24, &local5.field_D8, 1);
            local5.field_D8.destroy();
            exe::GuiText_SetLocalisedCString(childByName30, childByName28, kText_FE_scoring_unlock_text, 1);
            auto* localPosition10 = exe::GuiWidget_GetLocalPosition(childByName29);
            local2.field_0 = localPosition10->y;
            const double normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(childByName29);
            string2.length = bitsOf(float(normalizedTextHeight + local2.field_0 + 0.006944444444444444));
            exe::GuiWidget_SetLocalY(childByName30, string2.length);
            callVirtual(cloneSubtree24, 13 /* SetVisible */, {1});
            exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree24, &local5.field_8);
            auto* size15 = exe::GuiWidget_GetSize(childByName28);
            local4.field_0 = size15->field_4;
            auto* localPosition11 = exe::GuiWidget_GetLocalPosition(childByName30);
            local2.field_0 = localPosition11->y;
            const double normalizedTextHeight2 = exe::TextContext_GetNormalizedTextHeight(childByName30);
            local2.field_0 = normalizedTextHeight2 + local2.field_0;
            auto* localPosition12 = exe::GuiWidget_GetLocalPosition(childByName29);
            string2.length = bitsOf(float(local2.field_0 - localPosition12->y));
            double value_44{};
            if (local4.field_0 > floatOf(string2.length)) {
                auto* size16 = exe::GuiWidget_GetSize(childByName28);
                value_44 = size16->field_4;
            }
            else {
                auto* localPosition13 = exe::GuiWidget_GetLocalPosition(childByName30);
                local2.field_0 = localPosition13->y;
                const double normalizedTextHeight3 = exe::TextContext_GetNormalizedTextHeight(childByName30);
                local2.field_0 = normalizedTextHeight3 + local2.field_0;
                auto* localPosition14 = exe::GuiWidget_GetLocalPosition(childByName29);
                value_44 = local2.field_0 - localPosition14->y;
            }
            at<float>(&string2, 36) = float(value_44 + 0.013888888888888888);
            auto* size17 = exe::GuiWidget_GetSize(cloneSubtree24);
            local5.field_888 = size17->field_0;
            local5.field_88C = at<float>(&string2, 36);
            callVirtual(cloneSubtree24, 22 /* SetSize */, {&local5.field_888});
            auto* size18 = exe::GuiWidget_GetSize(cloneSubtree24);
            local5.field_C = float(size18->field_4 + 0.006944444444444444 + local5.field_C);
            checked::checkIterator(u32(at<u32>(&string2, 24)) < at<u32>(at<u32>(&string2, 20), 8));
            at<s32>(&string2, 24) += 16;
            rewardsScreen16 = pointer<RewardsScreen>(at<s32>(&string2, 64));
            p4 = pointer<char>(at<s32>(&string2, 28));
        }
        auto* missionScoring14 = g_E188A8.get();
        if (exe::Profile_HasPendingAwards(&missionScoring14->field_650)) {
            exe::function_61EBC0(advance(&string2, 28), at<s32>(&missionScoring14->field_6C0, 80), &missionScoring14->field_6C0 + 76);
            s32 value158 = at<s32>(&string2, 32);
            for (;;) {
                auto* object15 = as<Object_41>(&g_E188A8->field_6C0 + 76);
                exe::function_61EBC0(&string4, object15->field_8, object15);
                checked::checkIteratorOwner(at<u32>(&string2, 28), string4.length);
                if (value158 == s32(string4.characters.address)) break;
                RewardsScreen* rewardsScreen17 = pointer<RewardsScreen>(at<s32>(&string2, 64));
                auto* cloneSubtree25 = exe::GuiWidget_CloneSubtree(rewardsScreen17->guiWidget_18C, rewardsScreen17->field_188);
                exe::NativeString_Assign(&local5.field_E8, kText_award_Icon);
                auto* childByName31 = exe::GuiWidget_FindChildByName(cloneSubtree25, &local5.field_E8, 1);
                const s32 characters50 = local5.field_E8.characters.address;
                at<s32>(&string2, 36) = addressOf(childByName31);
                if (characters50 != 0) {
                    const s32 value159 = local5.field_E8.length + 1;
                    auto* singleton32 = exe::SizedStoragePool_GetSingleton(value159);
                    exe::SizedStoragePool_ReturnBlock(singleton32, singleton32, characters50, value159, 1);
                }
                checked::checkIterator(at<u32>(&string2, 28) != 0);
                checked::checkIterator(u32(value158) < at<u32>(at<u32>(&string2, 28), 8));
                if (at<s32>(pointer<char>(value158), 24) == 0) {
                    checked::checkIterator(u32(value158) < at<u32>(at<u32>(&string2, 28), 8));
                    exe::IconAtlas_ApplyByName(g_E198AC->iconAtlas_70, value158 + 16, childByName31);
                }
                else {
                    checked::checkIterator(u32(value158) < at<u32>(at<u32>(&string2, 28), 8));
                    exe::IconAtlas_ApplyById(g_E198AC->iconAtlas_70, at<s32>(pointer<char>(value158), 24), childByName31);
                }
                exe::NativeString_Assign(&local5.field_F8, kText_award_title_Text);
                auto* childByName32 = exe::GuiWidget_FindChildByName(cloneSubtree25, &local5.field_F8, 1);
                local5.field_F8.destroy();
                checked::checkIterator(u32(value158) < at<u32>(at<u32>(&string2, 28), 8));
                exe::GuiText_SetLocalisedSource(childByName32, value158, value158, 1);
                exe::NativeString_Assign(&local5.field_108, kText_award_detail_Text);
                auto* childByName33 = exe::GuiWidget_FindChildByName(cloneSubtree25, &local5.field_108, 1);
                local5.field_108.destroy();
                checked::checkIterator(u32(value158) < at<u32>(at<u32>(&string2, 28), 8));
                exe::GuiText_SetLocalisedSource(childByName33, value158, value158 + 8, 1);
                auto* localPosition15 = exe::GuiWidget_GetLocalPosition(childByName32);
                local2.field_0 = localPosition15->y;
                const double normalizedTextHeight4 = exe::TextContext_GetNormalizedTextHeight(childByName32);
                string2.length = bitsOf(float(normalizedTextHeight4 + local2.field_0 + 0.006944444444444444));
                exe::GuiWidget_SetLocalY(childByName33, string2.length);
                callVirtual(cloneSubtree25, 13 /* SetVisible */, {1});
                exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree25, &local5.field_8);
                auto* size19 = exe::GuiWidget_GetSize(at<s32>(&string2, 36));
                local4.field_0 = size19->field_4;
                auto* localPosition16 = exe::GuiWidget_GetLocalPosition(childByName33);
                local2.field_0 = localPosition16->y;
                const double normalizedTextHeight5 = exe::TextContext_GetNormalizedTextHeight(childByName33);
                local2.field_0 = normalizedTextHeight5 + local2.field_0;
                auto* localPosition17 = exe::GuiWidget_GetLocalPosition(childByName32);
                string2.length = bitsOf(float(local2.field_0 - localPosition17->y));
                double value_45{};
                if (local4.field_0 > floatOf(string2.length)) {
                    auto* size20 = exe::GuiWidget_GetSize(at<s32>(&string2, 36));
                    value_45 = size20->field_4;
                }
                else {
                    auto* localPosition18 = exe::GuiWidget_GetLocalPosition(childByName33);
                    local2.field_0 = localPosition18->y;
                    const double normalizedTextHeight6 = exe::TextContext_GetNormalizedTextHeight(childByName33);
                    local2.field_0 = normalizedTextHeight6 + local2.field_0;
                    auto* localPosition19 = exe::GuiWidget_GetLocalPosition(childByName32);
                    value_45 = local2.field_0 - localPosition19->y;
                }
                at<float>(&string2, 36) = float(value_45 + 0.013888888888888888);
                auto* size21 = exe::GuiWidget_GetSize(cloneSubtree25);
                local5.field_898 = size21->field_0;
                local5.field_89C = at<float>(&string2, 36);
                callVirtual(cloneSubtree25, 22 /* SetSize */, {&local5.field_898});
                auto* size22 = exe::GuiWidget_GetSize(cloneSubtree25);
                local5.field_C = float(size22->field_4 + 0.006944444444444444 + local5.field_C);
                checked::checkIterator(u32(value158) < at<u32>(at<u32>(&string2, 28), 8));
                value158 += 28;
            }
            exe::function_6277C0(&g_E188A8->field_650);
            rewardsScreen16 = pointer<RewardsScreen>(at<s32>(&string2, 64));
        }
        const s32 value160 = at<s32>(&string2, 16);
        if (at<s32>(pointer<String>(value160), 476) > 0) {
            exe::NativeString_Assign(advance(&string2, 20), s32(game::exe::var::strings::empty));
            s32 value161 = at<s32>(pointer<u8>(at<s32>(pointer<String>(value160), 112)), 0);
            s32 value162 = value160 + 108;
            at<s32>(&string3, 16) = value162;
            at<s32>(&string2, 32) = value161;
            at<s32>(&string2, 28) = value162;
            s32 value163 = value162;
            for (;;) {
                part<s32>(local2.field_0, 4) = pointer<String>(value163)->characters.address;
                checked::checkIteratorOwner(value162, value163);
                if (value161 == part<s32>(local2.field_0, 4)) break;
                checked::checkIteratorNode(value162, value161);
                String* string19 = pointer<String>(value161 + 12);
                exe::NativeString_CopyConstruct(&string, string19);
                if (exe::ScoreTable_IsBadgeEarned(string.length, string.characters)) {
                    auto* cloneSubtree26 = exe::GuiWidget_CloneSubtree(rewardsScreen16->guiWidget_18C, rewardsScreen16->field_188);
                    exe::NativeString_Assign(&local5.field_118, kText_award_Icon);
                    at<s32>(&string2, 68) = addressOf(exe::GuiWidget_FindChildByName(cloneSubtree26, &local5.field_118, 1));
                    local5.field_118.destroy();
                    checked::checkIterator(u32(at<u32>(&string2, 32)) != at<u32>(value162, 4));
                    exe::AwardRecord_CopyConstruct(&awardRecord, exe::AwardTable_FindRecord(g_E19900 + 16, string19));
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    const s32 value164 = (value162 & 0xFFFFFF00u) | exe::NativeString_NotEqualCaseInsensitive(&awardRecord.field_14, &string3);
                    string3.destroy();
                    s32 value165{};
                    s32 length6{};
                    s32 value166{};
                    if (u8(value164) == 0) {
                        value166 = at<s32>(&string2, 68);
                        length6 = pointer<String>(value166)->length;
                        value165 = 0;
                    }
                    else {
                        const s32 concat9 = exe::NativeString_Concat(advance(&string2, 20), &local5.field_8A8, &awardRecord.field_14);
                        value166 = at<s32>(&string2, 68);
                        local5.field_B38.missionRecord_C.address = bitsOf(float(0.0));
                        local5.field_B48 = float(0.0);
                        local5.field_B4C = float(1.0);
                        local5.field_B50 = float(1.0);
                        exe::GUI_SetStateTexture(value166, 0, concat9, &local5.field_B38.missionRecord_C);
                        local5.field_8A8.destroy();
                        length6 = pointer<String>(value166)->length;
                        value165 = 1;
                    }
                    call(u32(at<s32>(pointer<String>(length6), 52)), value166, {value165});
                    exe::NativeString_Assign(&local5.field_128, kText_award_title_Text);
                    auto* childByName34 = exe::GuiWidget_FindChildByName(cloneSubtree26, &local5.field_128, 1);
                    local5.field_128.destroy();
                    exe::GuiText_SetLocalisedSource(childByName34, value164, &awardRecord, 1);
                    exe::NativeString_Assign(&local5.field_138, kText_award_detail_Text);
                    auto* childByName35 = exe::GuiWidget_FindChildByName(cloneSubtree26, &local5.field_138, 1);
                    local5.field_138.destroy();
                    exe::GuiText_SetLocalisedSource(childByName35, value164, &awardRecord.field_C, 1);
                    auto* localPosition20 = exe::GuiWidget_GetLocalPosition(childByName34);
                    local4.field_0 = localPosition20->y;
                    const double normalizedTextHeight7 = exe::TextContext_GetNormalizedTextHeight(childByName34);
                    string2.length = bitsOf(float(normalizedTextHeight7 + local4.field_0 + 0.006944444444444444));
                    exe::GuiWidget_SetLocalY(childByName35, string2.length);
                    callVirtual(cloneSubtree26, 13 /* SetVisible */, {1});
                    exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree26, &local5.field_8);
                    const s32 value167 = at<s32>(&string2, 68);
                    auto* size23 = exe::GuiWidget_GetSize(value167);
                    at<double>(&string4, 0) = size23->field_4;
                    auto* localPosition21 = exe::GuiWidget_GetLocalPosition(childByName35);
                    local4.field_0 = localPosition21->y;
                    const double normalizedTextHeight8 = exe::TextContext_GetNormalizedTextHeight(childByName35);
                    local4.field_0 = normalizedTextHeight8 + local4.field_0;
                    auto* localPosition22 = exe::GuiWidget_GetLocalPosition(childByName34);
                    string2.length = bitsOf(float(local4.field_0 - localPosition22->y));
                    double value_46{};
                    if (at<double>(&string4, 0) > floatOf(string2.length)) {
                        auto* size24 = exe::GuiWidget_GetSize(value167);
                        value_46 = size24->field_4;
                    }
                    else {
                        auto* localPosition23 = exe::GuiWidget_GetLocalPosition(childByName35);
                        local4.field_0 = localPosition23->y;
                        const double normalizedTextHeight9 = exe::TextContext_GetNormalizedTextHeight(childByName35);
                        local4.field_0 = normalizedTextHeight9 + local4.field_0;
                        auto* localPosition24 = exe::GuiWidget_GetLocalPosition(childByName34);
                        value_46 = local4.field_0 - localPosition24->y;
                    }
                    at<float>(&string2, 36) = float(value_46 + 0.013888888888888888);
                    auto* size25 = exe::GuiWidget_GetSize(cloneSubtree26);
                    local5.field_8B8 = size25->field_0;
                    local5.field_8BC = at<float>(&string2, 36);
                    callVirtual(cloneSubtree26, 22 /* SetSize */, {&local5.field_8B8});
                    auto* size26 = exe::GuiWidget_GetSize(cloneSubtree26);
                    local5.field_C = float(size26->field_4 + 0.006944444444444444 + local5.field_C);
                    exe::AwardRecord_DestroyActualStorage(&awardRecord);
                    rewardsScreen16 = pointer<RewardsScreen>(at<s32>(&string2, 64));
                    value163 = at<s32>(&string3, 16);
                }
                exe::STL_NativeStringIntTree_IncrementIterator(advance(&string2, 28));
                value162 = at<s32>(&string2, 28);
                value161 = at<s32>(&string2, 32);
            }
            advance(&string2, 20)->destroy();
        }
        auto* guiWidget_184 = rewardsScreen16->guiWidget_184.get();
        local2.field_0 = local5.field_C;
        auto* size27 = exe::GuiWidget_GetSize(guiWidget_184);
        string2.length = bitsOf(float(local2.field_0 - size27->field_4 + 0.006944444444444444));
        exe::GuiScroller_SetScrollRange(&rewardsScreen16->field_19C, string2.length);
    }
    if ((&rewardsScreen16->field_238)[32] != 0) {
        const s32 value168 = at<s32>(&rewardsScreen16->field_238, 4);
        if (value168 != 0 && at<s32>(&rewardsScreen16->field_238, 8) - value168 >> 4 != 0) {
            callVirtual(rewardsScreen16->guiListbox_D4.get(), 24 /* SetActive */, {0});
            exe::RewardsScreen_FillRankPage(rewardsScreen16);
        }
    }
    Object_42* object16 = nullptr;
    s32 value169 = 0;
    do {
        if (object16->field_E08C88 != 0) ++value169;
        object16 = advance(object16, 1);
    } while (s32(addressOf(object16)) < 6);
    rewardsScreen16->field_1D = value169 > 1;
    exe::NativeString_Assign(&local5.field_148, s32(game::exe::var::strings::empty));
    exe::FrontEndFrame_Select(0, 0, 0, &local5.field_148);
    local5.field_148.destroy();
    exe::RewardsScreen_StepPage(rewardsScreen16, 0);
    exe::NativeString_Assign(&local5.field_158, s32(game::exe::var::strings::empty));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &local5.field_158);
    local5.field_158.destroy();
    rewardsScreen16->saveCountdown = (rewardsScreen16->field_18 == 0) * 4 - 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_RewardsScreen_Enter), "auto_menu", "RewardsScreen_Enter", GAME_MEMBER(RewardsScreen_Enter)},
};
const bool installed = install(rows);
}  // namespace
}
