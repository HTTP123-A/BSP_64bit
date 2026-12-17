// xnetworka47b80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka47b80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka47b80e {
namespace {
// A47B80
s32 XLiveSystem_WriteSessionStats(XLiveSystem* self) {
    struct { Object_17 part; u8 rest[8]; } local_{};
    Object_17& local = local_.part;
    local.xLiveSystem_20.address = addressOf(self);
    self->field_88 = -1.0f;
    const s32 result = callVirtual<s32>(self, 103 /* IsSystemLinkMode */);
    if (u8(result) != 0) return result;
    self->field_88 = 6e+01f;
    auto* onlineStats = g_E188A8.get();
    auto* child_207C = onlineStats->field_207C.get();
    const u32 value = ((onlineStats->field_1FE4 == 1) * 65536 & 0xFFFFFFu) | self->field_4D * 0x1000000;
    local.field_1C = self->field_48;
    const s32 value2 = !child_207C ? self->field_2098.field_12C : child_207C->field_9CC;
    local.field_10 = value2;
    if (value2 == -1 || value2 == 0) return value2;
    local.field_4 = 0u;
    local.field_8 = 0u;
    local.field_C = 0;
    auto* xLiveStatsBlock = g_F8A2FC.get();
    if (xLiveStatsBlock->field_74 == 0) exe::XLiveStatsBlock_FillFromGame(xLiveStatsBlock);
    exe::STL_XLiveStatRecordVector_Assign(&local, &xLiveStatsBlock->field_64);
    const u32 value_8 = local.field_8;
    u32 value_4 = local.field_4;
    if (value_4 > value_8) value_4 = local.field_4;
    exe::function_A47560(&local, value_4, &local, value_8);
    auto* result2 = exe::function_992B30(&local, 0);
    local.field_24 = result2->field_10;
    auto* result3 = exe::function_992B30(&local, 0);
    local.field_14 = 0u;
    local.field_18 = 0;
    u32 value_14 = 0u;
    for (;;) {
        const u32 value_42 = local.field_4;
        if (value_42 == 0u) break;
        const u32 value3 = s32(local.field_8 - value_42) / 80;
        if (value_14 >= value3) break;
        exe::XLiveStatRecord_Assign(result3, local.field_18 + s32(value_42));
        const s32 key00 = result3->key00;
        auto* p = &result3->field_18;
        *p = local.field_10;
        result3->field_24 = result3->field_4;
        const s32 value4 = value >> 24;
        result3->field_20 = key00;
        result3->field_28 = local.field_1C;
        result3->field_30 = u8(value4);
        s32 value5{};
        if (u8(value4) == 0) {
            value5 = 0;
        }
        else {
            const u32 value_43 = local.field_4;
            if (value_43 == 0u) {
                value5 = value_43 - value_14 - 1;
            }
            else {
                const s32 value6 = s32(local.field_8 - value_43) / 80;
                value5 = value6 - s32(value_14) - 1;
            }
        }
        const s32 value_24 = local.field_24;
        result3->field_34 = value5;
        auto* length_error_std = &self->field_2200;
        result3->field_38 = (result3->field_10 != value_24) + 1;
        auto* child_4 = length_error_std->field_4.get();
        auto* result4 = exe::function_4C6090(child_4, child_4->field_4, p);
        exe::function_4CF800(length_error_std, 1);
        ++local.field_14;
        local.field_18 += 80;
        self = local.xLiveSystem_20.get();
        child_4->field_4.address = addressOf(result4);
        (*result4->field_4.get()).address = addressOf(result4);
        value_14 = local.field_14;
    }
    if (u8(value >> 16) != 0) {
        const s32 construct = exe::StatsListMessage_Construct(&local.field_60, &self->field_2200);
        exe::function_76A9F0(&g_E188A8->field_1EF0, construct, 0);
        local.field_60.field_0 = kText_bL;
        if (local.field_78 == 3) exe::function_4C0FD0(&local.field_7C);
        exe::function_4C1F70(&local.field_7C);
        local.field_60.field_0 = kTable_SessionMessageRoot;
    }
    auto* child_42 = self->field_2200.field_4.get();
    const s32 value_0 = child_42->field_0;
    std::memcpy(&local.field_28, pointer<void>(value_0 + 8), 56u);
    const s32 value_48 = local.field_48;
    const s32 value_50 = local.field_50;
    const s32 value_40 = local.field_40;
    const s32 value_3C = local.field_3C;
    const s32 value_1C = local.field_1C;
    const s32 value_34 = local.field_34;
    const s32 value_30 = local.field_30;
    const s32 value_10 = local.field_10;
    auto* onlineStats2 = g_E188A8.get();
    const s32 writeSessionStats = exe::OnlineStats_WriteSessionStats(onlineStats2, value_10, value_30, value_34, value_1C, value_3C, value_40, value_50, value_48, local.field_44, 0, local.field_54, local.field_58);
    const u32 value_44 = local.field_4;
    if (value_44 == 0u) return writeSessionStats;
    exe::function_993990(value_44, local.field_8, &local, local.xLiveSystem_20);
    const s32 free = exe::free(local.field_4);
    return free;
}

// A47EE0
XLiveSystem* XLiveSystem_Construct(XLiveSystem* self) {
    exe::XLiveStatsBlock_Construct(self);
    auto* object = &self->field_DC;
    self->table = kTable_XLiveSystem;
    self->field_84.field_1 = 0;
    self->field_88 = -1.0f;
    self->field_8C = 0;
    self->field_90 = 0;
    object->field_4 = exe::STL_ParticipantPairList_AllocateSentinel();
    object->field_8 = 0;
    auto* object2 = &self->field_F4;
    self->field_EC = 0;
    self->field_ED = 0;
    self->field_EE = 0;
    self->field_EF = 0;
    self->field_F0 = 0;
    object2->field_4 = exe::function_A43D40();
    object2->field_8 = 0;
    auto* object3 = &self->field_100;
    object3->field_4 = exe::function_A43D40();
    object3->field_8 = 0;
    auto* object4 = &self->field_10C;
    object4->field_4 = exe::function_A43D40();
    object4->field_8 = 0;
    auto* object5 = &self->field_118;
    object5->field_4 = exe::function_A43D40();
    object5->field_8 = 0;
    self->updateRequired = 0;
    self->field_140 = 15;
    self->field_13C = 0;
    self->field_12C = 0;
    self->field_154 = 0;
    self->field_158 = 0;
    self->field_160 = 0;
    self->field_161 = 0;
    self->field_162 = 1;
    self->field_163 = 0;
    exe::function_A46B80(&self->field_168, 0);
    self->field_174.sessionRecord_4.address = 0;
    self->field_174.sessionRecord_8.address = 0;
    self->field_180 = 0;
    exe::XLiveMatchmaking_Construct(&self->field_184);
    exe::XLiveHostQos_Construct(as<XLiveHostQos>(self->items_1AE8));
    self->field_1B9C = kTable_XLiveTaskStubPair;
    self->field_1BA0 = kTable_XLiveTaskStubPair;
    exe::function_BF7CD1(&self->field_1BA4, 4, 4, kFunction_XLiveTaskStub_Construct, kFunction_A43030);
    exe::function_BF7CD1(&self->field_1BB4, 4, 4, kFunction_XLiveTaskStub_Construct, kFunction_A43030);
    exe::function_BF7CD1(&self->field_1BC4, 4, 4, kFunction_XLiveTaskStub_Construct, kFunction_A43030);
    self->field_1BD5 = 0;
    self->lastError = 0;
    self->field_1BDC = 0;
    self->field_1BEC = 0;
    self->field_1BF0 = 0;
    self->field_1BF4 = 0;
    exe::XLiveVoice_Construct(&self->field_1C24);
    self->field_1D40 = 0.8f;
    self->field_1D44 = 0;
    self->field_1D48 = 0.0f;
    exe::function_BF7CD1(&self->field_1D5C, 28, 16, kFunction_STL_StringAt4_InitEmpty, kFunction_LegacySboString_Destroy);
    auto* object6 = &self->field_1F1C;
    object6->field_4 = 0;
    object6->field_8 = 0;
    object6->field_C = 0;
    self->field_1F2C = 0.5f;
    self->field_1F30 = 0.99f;
    self->field_1F34 = 0.0f;
    self->field_1F38 = 2.0f;
    exe::function_BF7CD1(&self->field_1F3C, 12, 16, kFunction_A446A0, kFunction_thunk_BSP_GameParticipantPairs_DestroyStorage);
    exe::function_BF7CD1(&self->field_1FFC, 24, 4, kFunction_XLiveTaskStubPair_Construct, kFunction_XLiveTaskStubPair_Destruct);
    exe::function_BF7CD1(&self->field_2064, 12, 4, kFunction_A446E0, kFunction_A44340);
    exe::XLiveSession_Construct(&self->field_2098);
    auto* length_error_std = &self->field_2200;
    length_error_std->field_4.address = addressOf(exe::function_4C1F50());
    length_error_std->field_8 = 0;
    self->field_220C = 0;
    self->field_220E = 0;
    self->field_2210.address = 0;
    exe::XLiveSystem_ClearFriendsList(self);
    exe::XenonSystemManager_GetCommunicationPrivilege(g_F8ABE8, &self->field_84);
    self->field_1C02 = 0;
    self->field_1C06 = 0;
    self->field_1C0A = 0;
    self->field_1C0E = 0;
    self->field_1C12 = 0;
    self->field_1C16 = 0;
    self->field_1C1A = 0;
    self->field_1C1E = 0;
    self->field_1D4C = 0;
    self->field_1D50 = 0;
    self->field_1D54 = 0;
    self->field_1D58 = 0;
    Object_28* object7 = nullptr;
    CharacterString characterString{};
    do {
        const s32 value_D24734 = object7->field_D24734;
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, value_D24734, s32(std::strlen(as<char>(pointer<void>(value_D24734)))));
        exe::function_849170(object6, &characterString);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        object7 = advance(object7, 4);
    } while (object7 < pointer<Object_28>(0x30));
    auto* characterString2 = &self->field_1D5C;
    s32 value = 4;
    for (;;) {
        exe::CharacterString_AssignCounted(characterString2, kText_voice_mask_none, 15);
        characterString2 = advance(characterString2, 28);
        const s32 value2 = value - 1;
        if (value == 1) {
            std::memset(&self->field_9C, 0, 64u);
            return self;
        }
        value = value2;
    }
}

// A48330
// to polish: 2 places without a name
void XLiveSystem_JoinSessionRecord(XLiveSystem* self, SessionRecord* sessionRecord) {
    if (!g_E198B4->multiSessionBrowserScreen_4C) return;
    auto* result = callVirtual<Object_32*>(g_F8A2FC.get(), 32);
    if (result->field_8 == 0) exe::XLiveSystem_AddLocalPlayerRecord(self);
    callVirtual(g_F8A2FC.get(), 104 /* SetNetworkMode */, {0});
    callVirtual(g_F8A2FC.get(), 54, {1});
    auto* object = &self->field_174;
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* sessionRecord_4 = object->sessionRecord_4.get();
        if (!sessionRecord_4) break;
        const u32 value3 = s32(object->sessionRecord_8.address - addressOf(sessionRecord_4)) / 160;
        if (value >= value3) break;
        auto* sessionRecord_42 = object->sessionRecord_4.get();
        Object_33* object2 = pointer<Object_33>(at<s32>(object->sessionRecord_4, value2));
        if (object2) callVirtual(object2, 0, {1});
        ++value;
        value2 += 160;
    }
    auto* sessionRecord_8 = object->sessionRecord_8.get();
    auto* sessionRecord_43 = object->sessionRecord_4.get();
    u32 local[2]{};
    exe::function_573490(object, local, object, sessionRecord_43, object, sessionRecord_8);
    exe::function_575150(object, sessionRecord);
    exe::MultiSessionBrowserScreen_JoinSession(g_E198B4->multiSessionBrowserScreen_4C, sessionRecord_8, sessionRecord, 1);
    self->field_4C = 1;
}

// A48450
// to polish: 57 places without a name, long
void XLiveSystem_RefreshSessionRecords(XLiveSystem* self) {
    auto* object = &self->field_174;
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* sessionRecord_4 = object->sessionRecord_4.get();
        if (!sessionRecord_4) break;
        const u32 value3 = s32(object->sessionRecord_8.address - addressOf(sessionRecord_4)) / 160;
        if (value >= value3) break;
        auto* sessionRecord_42 = object->sessionRecord_4.get();
        Object_33* object2 = pointer<Object_33>(at<s32>(object->sessionRecord_4, value2));
        if (object2) callVirtual(object2, 0, {1});
        ++value;
        value2 += 160;
    }
    auto* sessionRecord_8 = object->sessionRecord_8.get();
    auto* sessionRecord_43 = object->sessionRecord_4.get();
    if (sessionRecord_43 != sessionRecord_8) {
        auto* sessionRecord_82 = object->sessionRecord_8.get();
        const s32 value4 = s32(addressOf(sessionRecord_82) - addressOf(sessionRecord_8)) / 160;
        auto* sessionRecord2 = advance(sessionRecord_43, value4 * 160);
        const s32 value5 = s32(addressOf(sessionRecord_43) - addressOf(sessionRecord_8));
        for (; sessionRecord_8 != sessionRecord_82; sessionRecord_8 = advance(sessionRecord_8, 160)) {
            exe::SessionRecord_Assign(advance(sessionRecord_8, value5), sessionRecord_8);
        }
        auto* object3 = &self->field_174;
        exe::SessionRecord_DestroyRange(sessionRecord2, self->field_174.sessionRecord_8, object3, 0);
        object3->sessionRecord_8.address = addressOf(sessionRecord2);
    }
    SessionRecord sessionRecord{};
    if (self->field_1B74 == 4 && self->field_1B60 != 0) {
        auto* xLiveHostQos = as<XLiveHostQos>(self->items_1AE8);
        sessionRecord.field_20 = 7u;
        sessionRecord.field_1C = 0;
        sessionRecord.field_C = 0;
        exe::SessionRecord_Reset(&sessionRecord);
        sessionRecord.field_4 = 255;
        auto* allocate2 = as<Object_34>(allocate(136u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = kTable_SessionSearchResult;
        }
        const s32 value_2E = xLiveHostQos->field_2E;
        sessionRecord.kind04.address = addressOf(allocate2);
        allocate2->field_C = value_2E;
        allocate2->field_10 = xLiveHostQos->field_32;
        allocate2->field_14 = xLiveHostQos->field_36;
        allocate2->field_18 = xLiveHostQos->field_3A;
        allocate2->field_4 = xLiveHostQos->field_26;
        allocate2->field_8 = xLiveHostQos->field_2A;
        std::memcpy(&allocate2->field_1C, &xLiveHostQos->field_3E, 36u);
        auto* xLiveHostQos2 = advance(xLiveHostQos, 2);
        auto* xLiveHostQos3 = xLiveHostQos;
        XLiveHostQos* xLiveHostQos4{};
        for (;;) {
            xLiveHostQos4 = advance(xLiveHostQos3, 2);
            if (xLiveHostQos3->field_0 == 0) break;
            xLiveHostQos3 = xLiveHostQos4;
        }
        exe::STL_WString_AssignN(&sessionRecord.field_8, xLiveHostQos, s32(addressOf(xLiveHostQos4) - addressOf(xLiveHostQos2)) >> 1);
        auto* child_72 = xLiveHostQos->field_72.get();
        sessionRecord.field_24 = xLiveHostQos->field_22;
        if (child_72) {
            auto* child_722 = xLiveHostQos->field_72.get();
            sessionRecord.field_30 = child_722->field_E;
            sessionRecord.field_38 = child_722->field_10;
            sessionRecord.field_3C = child_722->field_14;
        }
        exe::function_575150(&self->field_174, &sessionRecord);
        exe::XLiveHostQos_Cancel(xLiveHostQos);
        if (sessionRecord.field_20 >= 8u) exe::free(at<s32>(&sessionRecord, 12));
        self->field_ED = 0;
        return;
    }
    s32 value_198C = self->field_198C;
    if (value_198C != 0) {
        auto* object4 = as<Object_10>(self->items_22A);
        Object_36* object5{};
        for (;;) {
            sessionRecord.field_20 = 7u;
            sessionRecord.field_1C = 0;
            sessionRecord.field_C = 0;
            exe::SessionRecord_Reset(&sessionRecord);
            sessionRecord.field_4 = 255;
            auto* allocate3 = as<Object_34>(allocate(136u));
            if (!allocate3) {
                allocate3 = nullptr;
            }
            else {
                allocate3->field_0 = kTable_SessionSearchResult;
            }
            const s32 value_8 = object4->field_8;
            sessionRecord.kind04.address = addressOf(allocate3);
            allocate3->field_C = value_8;
            allocate3->field_10 = object4->field_C;
            allocate3->field_14 = object4->field_10;
            allocate3->field_18 = object4->field_14;
            allocate3->field_4 = object4->field_0;
            allocate3->field_8 = object4->field_4;
            std::memcpy(&allocate3->field_1C, &object4->field_18, 36u);
            const s32 value6 = object4->field_48 + object4->field_44;
            sessionRecord.field_2C = at<s32>(object4, -150);
            auto* object6 = as<Object_36>(advance(object4, -134));
            sessionRecord.field_28 = value6;
            auto* object7 = advance(object6, 2);
            auto* object8 = object6;
            for (;;) {
                object5 = advance(object8, 2);
                if (object8->field_0 == 0) break;
                object8 = object5;
            }
            exe::STL_WString_AssignN(&sessionRecord.field_8, object6, s32(addressOf(object5) - addressOf(object7)) >> 1);
            const s32 value7 = at<u8>(object4, -96);
            const s32 value8 = at<u8>(object4, -92);
            sessionRecord.field_24 = at<s32>(object4, -100);
            const s32 value9 = at<s32>(object4, -24);
            sessionRecord.field_49 = u8(value7);
            const s32 value10 = at<s32>(object4, -20);
            sessionRecord.field_48 = u8(value8);
            const s32 value11 = at<s32>(object4, -84);
            sessionRecord.items_4C[15] = value9;
            const s32 value12 = at<s32>(object4, -88);
            sessionRecord.items_4C[16] = value10;
            const s32 value13 = at<s32>(object4, -8);
            sessionRecord.items_4C[18] = value11;
            const s32 value14 = at<s32>(object4, -4);
            sessionRecord.items_4C[17] = value12;
            const s32 value15 = at<s32>(object4, -80);
            sessionRecord.items_4C[19] = value13;
            const s32 value16 = at<s32>(object4, -76);
            sessionRecord.items_4C[20] = value14;
            const s32 value17 = at<s32>(object4, -72);
            sessionRecord.items_4C[0] = value15;
            const s32 value18 = at<s32>(object4, -68);
            sessionRecord.items_4C[1] = value16;
            const s32 value19 = at<s32>(object4, -64);
            sessionRecord.items_4C[2] = value17;
            const s32 value20 = at<s32>(object4, -60);
            sessionRecord.items_4C[3] = value18;
            const s32 value21 = at<s32>(object4, -56);
            sessionRecord.items_4C[4] = value19;
            const s32 value22 = at<s32>(object4, -52);
            sessionRecord.items_4C[5] = value20;
            const s32 value23 = at<s32>(object4, -48);
            sessionRecord.items_4C[6] = value21;
            const s32 value24 = at<s32>(object4, -44);
            sessionRecord.items_4C[7] = value22;
            const s32 value25 = at<s32>(object4, -40);
            sessionRecord.items_4C[8] = value23;
            const s32 value26 = at<s32>(object4, -36);
            sessionRecord.items_4C[9] = value24;
            const s32 value27 = at<s32>(object4, -32);
            sessionRecord.items_4C[10] = value25;
            const s32 value28 = at<s32>(object4, -28);
            auto* child_4C = object4->field_4C.get();
            sessionRecord.items_4C[11] = value26;
            sessionRecord.items_4C[12] = value27;
            sessionRecord.items_4C[13] = value28;
            if (child_4C) {
                auto* child_4C2 = object4->field_4C.get();
                sessionRecord.field_30 = child_4C2->field_E;
                sessionRecord.field_38 = child_4C2->field_10;
                sessionRecord.field_3C = child_4C2->field_14;
            }
            exe::function_575150(&self->field_174, &sessionRecord);
            if (sessionRecord.field_20 >= 8u) exe::free(at<s32>(&sessionRecord, 12));
            object4 = advance(object4, 246);
            const s32 value29 = value_198C - 1;
            sessionRecord.field_20 = 7u;
            sessionRecord.field_1C = 0;
            sessionRecord.field_C = 0;
            if (value_198C == 1) break;
            value_198C = value29;
        }
    }
    exe::XLiveMatchmaking_Reset(&self->field_184);
    self->field_ED = 0;
}

// A488D0
// to polish: block left with break, long
Object_20* XLiveSystem_Update(XLiveSystem* self, s32 arg1) {
    const s32 value = u8(callVirtual<s32>(self, 103 /* IsSystemLinkMode */));
    if (self->field_220E != 0 && self->field_2098.field_158 != 2) {
        exe::XLiveSession_Delete(&self->field_2098);
        self->field_220E = 0;
    }
    do {
        if (self->field_ED != 0 && u8(value) == 0) {
            if (self->field_EF == 0) {
                if (self->field_1AC0 != 4) break;
            }
            else if (self->field_1B74 != 4) break;
            self->field_ED = 0;
        }
    } while (false);
    do {
        if (self->field_F0 == 0 && self->field_ED == 0 && u8(value) == 0 && self->field_EE != u8(value)) {
            if (self->field_EF == 0) {
                if (self->field_1AC0 != 12) break;
            }
            else if (self->field_1B74 != 4) break;
            self->field_EE = 0;
            exe::XLiveSystem_RefreshSessionRecords(self);
            auto* multiMenu = g_E198B4.get();
            if (multiMenu && multiMenu->multiSessionBrowserScreen_4C) {
                exe::MultiSessionBrowserScreen_BuildRows(multiMenu->multiSessionBrowserScreen_4C, 6);
            }
        }
    } while (false);
    Object_38 local{};
    Object_38 local2{};
    struct { SessionRecord part; u8 rest[92]; } sessionRecord_{};
    SessionRecord& sessionRecord = sessionRecord_.part;
    do {
        const s32 value_1AC0 = self->field_1AC0;
        auto* xLiveMatchmaking = &self->field_184;
        if (value_1AC0 != 1 && value_1AC0 != 2 && self->field_1AC0 != 3) {
            const s32 value_1B74 = self->field_1B74;
            if (value_1B74 != 1 && value_1B74 != 2 && value_1B74 != 3) {
                if (self->field_ED == 0 || u8(value) == 0 || self->field_2210->field_1FE4 != 2) break;
                auto* object = &self->field_174;
                for (u32 i = 0u; i < exe::function_566310(object); ++i) {
                    auto* result = exe::function_5663B0(object, i);
                    auto* result2 = (*result).get();
                    if (result2) callVirtual(result2, 0, {1});
                }
                exe::function_573C90(object);
                auto* object2 = &g_E188A8->field_207C->field_A0;
                local.field_0.address = addressOf(object2);
                exe::function_783FA0(object2, &local2);
                auto* child_4 = local2.field_4.get();
                s32 value2 = 0;
                bool leave = false;
                for (;;) {
                    auto* child_0 = local.field_0.get();
                    auto* child_8 = child_0->field_8.get();
                    if (child_0->field_4 > addressOf(child_8)) child_0 = local.field_0.get();
                    if (child_4 == child_8) {
                        leave = true;
                        break;
                    }
                    auto* child_20 = child_4->field_0->field_20.get();
                    exe::SessionRecord_Construct(&sessionRecord);
                    const s32 value3 = s8(child_20->field_2A) - s8(child_20->field_29) - s8(child_20->field_28);
                    if (value3 + s8(child_20->field_27) > 0) {
                        sessionRecord.field_A0 = 0;
                        std::memset(&sessionRecord.field_A2, 0, 98u);
                        call(imported(kImport_MultiByteToWideChar), 0, {0, 0, child_20, s32(std::strlen(as<char>(child_20))), &sessionRecord.field_A0, 50});
                        exe::WideString_AssignZ(&sessionRecord.field_8, &sessionRecord.field_A0);
                        sessionRecord.field_24 = s8(child_20->field_25);
                        sessionRecord.field_4 = u8(value2);
                        sessionRecord.kind04.address = 0;
                        sessionRecord.field_28 = s8(child_20->field_28);
                        sessionRecord.field_2C = s8(child_20->field_27);
                        sessionRecord.field_30 = 0;
                        sessionRecord.field_48 = child_20->field_2D;
                        sessionRecord.field_49 = child_20->field_2C;
                        sessionRecord.items_4C[15] = child_20->field_70;
                        sessionRecord.items_4C[16] = child_20->field_74;
                        sessionRecord.items_4C[17] = child_20->field_78;
                        sessionRecord.items_4C[18] = child_20->field_7C;
                        sessionRecord.items_4C[19] = child_20->field_80;
                        sessionRecord.items_4C[20] = child_20->field_84;
                        auto* object3 = &child_20->field_30;
                        s32 value4 = 0;
                        do {
                            sessionRecord.items_4C[value4] = object3->field_0;
                            ++value4;
                            object3 = advance(object3, 4);
                        } while (value4 < 14);
                        sessionRecord.field_3C = game::exe::fn::other::fn_7D0000;
                        sessionRecord.field_38 = game::exe::fn::other::fn_7D0000;
                        exe::function_575150(&self->field_174, &sessionRecord);
                    }
                    if (sessionRecord.field_20 >= 8u) exe::free(at<s32>(&sessionRecord, 12));
                    child_4 = advance(child_4, 4);
                    value2 = u8(value2 + 1);
                }
                if (leave) break;
            }
        }
        s32 pollSearch{};
        if (self->field_EF == 0) {
            pollSearch = exe::XLiveMatchmaking_PollSearch(xLiveMatchmaking);
        }
        else {
            pollSearch = exe::XLiveHostQos_Poll(as<XLiveHostQos>(self->items_1AE8));
        }
        if (pollSearch == 0) {
            if (self->field_EE == u8(pollSearch) && self->field_ED != u8(pollSearch)) {
                if (self->field_EF == u8(pollSearch)) {
                    if (self->field_F0 == u8(pollSearch)) {
                        exe::XLiveMatchmaking_ReleaseQosAndRelinkResults(xLiveMatchmaking);
                        self->field_EE = 1;
                        exe::XLiveSystem_RefreshSessionRecords(self);
                        break;
                    }
                }
                else {
                    exe::XLiveHostQos_ReleaseAndRelinkEntries(as<XLiveHostQos>(self->items_1AE8));
                }
                self->field_EE = 1;
            }
            exe::XLiveSystem_RefreshSessionRecords(self);
        }
        else if (pollSearch < 0) {
            if (self->field_EF == 0) {
                exe::XLiveMatchmaking_Reset(xLiveMatchmaking);
            }
            else {
                exe::XLiveHostQos_Cancel(as<XLiveHostQos>(self->items_1AE8));
            }
            self->field_ED = 0;
        }
    } while (false);
    if (self->field_4C != 0) {
        auto* child_207C = g_E188A8->field_207C.get();
        if (child_207C->field_9C == 6 && exe::cNetworkClient_PollCreateResult(&child_207C->field_C8) == 535) {
            exe::function_76A7A0(&g_E188A8->field_1EF0, g_E198B4->multiSessionBrowserScreen_4C->sessionPanel);
            auto* result3 = exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 26);
            self->field_4C = 0;
            return result3;
        }
    }
    if (!callVirtual<bool>(self, 16 /* HasPlayers */)) callVirtual(self, 17 /* Copy */);
    auto* xLiveSession = &self->field_2098;
    exe::XLiveSession_PollOverlapped(xLiveSession);
    const s32 value_158 = xLiveSession->field_158;
    if ((value_158 == 4 || value_158 == 2) && self->field_220D == 0) self->field_220D = 1;
    Object_20* result4{};
    do {
        result4 = callVirtual<Object_20*>(g_F8A2FC.get(), 102 /* IsLiveMode */);
        if (u8(addressOf(result4)) != 0) {
            auto* xenonSystemManager = g_F8ABE8.get();
            result4 = xenonSystemManager->field_12C.get();
            Object_22* child_02{};
            Object_22* child_03{};
            if (result4 == pointer<Object_20>(0x4)) {
                auto* onlineStats = g_E188A8.get();
                auto* child_EC = onlineStats->field_650.field_EC.get();
                auto* child_358 = xenonSystemManager->field_358.get();
                local.field_0.address = addressOf(child_EC);
                local2.field_0.address = addressOf(child_358);
                auto* object4 = child_358 < child_EC ? &local : &local2;
                auto* child_F0 = onlineStats->field_650.field_F0.get();
                auto* child_35C = xenonSystemManager->field_35C.get();
                child_02 = object4->field_0.get();
                local2.field_0.address = addressOf(child_F0);
                local.field_0.address = addressOf(child_35C);
                auto* object5 = child_35C < child_F0 ? &local2 : &local;
                child_03 = object5->field_0.get();
                result4 = &onlineStats->field_650;
                result4->field_EC.address = addressOf(child_02);
                result4->field_F0.address = addressOf(child_03);
                xenonSystemManager->field_12C.address = addressOf(pointer<Object_20>(0x1));
                if (xenonSystemManager->field_358.get() == child_02 && xenonSystemManager->field_35C.get() == child_03) break;
            }
            else {
                if (result4 != pointer<Object_20>(0xA)) break;
                auto* object6 = &g_E188A8->field_650;
                object6->field_EC.address = 0;
                object6->field_F0.address = 0;
                child_02 = nullptr;
                child_03 = nullptr;
            }
            result4 = exe::XLiveSystem_RequestUploadStorage(xenonSystemManager, child_02, child_03);
        }
    } while (false);
    if (self->field_1C24.field_104 == 0) return result4;
    auto* updateFriendsAndVoice = exe::XLiveSystem_UpdateFriendsAndVoice(self, arg1);
    return updateFriendsAndVoice;
}

// A48E90
bool XLiveSystem_ClearByte4AndContinue_Slot1B4(XLiveSystem* self) {
    self->field_4 = 0;
    return true;
}

// A48F10
XLiveVoice* XLiveVoice_Construct(XLiveVoice* self) {
    self->field_78.address = 0;
    self->field_7C = 0u;
    self->field_80 = 0;
    self->field_104 = 0;
    self->field_70 = 0;
    self->field_74 = 0;
    self->field_10C = 0;
    self->field_114 = -100;
    self->field_118 = 0;
    self->field_84 = 0;
    self->items_C4[0] = 0;
    self->field_108 = 0;
    return self;
}

// A49000
s32 XLiveVoice_GetLocalChatData(XLiveVoice* self, s32 arg1, u32, s32* to) {
    Ref<s32> local{};
    local.address = addressOf(to);
    auto* local2 = local.get();
    *local2 = 0;
    auto* child_78 = self->field_78.get();
    const s32 value_118 = self->field_118;
    local.address = addressOf(pointer<s32>(0xC8));
    const s32 result = callInterface<s32>(child_78, 17, {value_118, arg1, &local, local2});
    return ~(result != 0 ? -1 : 0) & local.address;
}

// A49040
s32 XLiveVoice_SubmitIncomingChatData(XLiveVoice* self, s32 arg1, s32 arg2, Object_48* object) {
    Object_49& local = argumentObject<Object_49>(2);
    local.field_0 = part<u16>(local.field_0, 0);
    auto* child_4 = local.field_4.get();
    callInterface(self->field_78.get(), 19, {child_4->field_0, child_4->field_4, arg1, &local});
    return 0;
}

// A49110
s32 XLiveVoice_ApplyTalkerPriority(XLiveVoice* self, Object_50* record) {
    if (self->field_84 != 0) {
        if (self->items_C4[0] != 0) {
            callInterface(self->field_78.get(), 18, {record->field_0, record->field_4, 0, -1});
            return 0;
        }
        s32 value_8 = record->field_8;
        if (record->field_18 != 0 || record->field_28 != 0) value_8 = -1;
        callInterface(self->field_78.get(), 18, {record->field_0, record->field_4, 0, value_8});
    }
    return 0;
}

// A49180
// to polish: 5 places without a name
s32 XLiveVoice_SetMuteAllAndReapply(XLiveVoice* self, s32 slot, s32 value) {
    at<s32>(self, slot * 4 + 196) = value;
    const s32 value2 = 0;
    for (u32 i = 0u; i < self->field_7C; ++i) {
        Object_51* object = pointer<Object_51>(self->field_80 + s32(i * 56));
        if (self->field_84 != 0) {
            s32 value_4{};
            s32 value3{};
            s32 value_8{};
            Object_47* child_78{};
            s32 value_0{};
            if (self->items_C4[0] == 0) {
                value_8 = object->field_8;
                if (object->field_18 != 0 || object->field_28 != 0) value_8 = -1;
                child_78 = self->field_78.get();
                value_4 = object->field_4;
                value_0 = object->field_0;
                value3 = at<s32>(pointer<u8>(child_78->table), 72);
            }
            else {
                value_4 = object->field_4;
                child_78 = self->field_78.get();
                value_0 = object->field_0;
                value3 = at<s32>(pointer<u8>(child_78->table), 72);
                value_8 = -1;
            }
            call(u32(value3), value3, {child_78, value_0, value_4, 0, value_8});
        }
    }
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_WriteSessionStats), "auto_network", "XLiveSystem_WriteSessionStats", GAME_MEMBER(XLiveSystem_WriteSessionStats)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_Construct), "auto_network", "XLiveSystem_Construct", GAME_MEMBER(XLiveSystem_Construct)},
    {EXE_ROW(fn::network::XLiveSystem_JoinSessionRecord), "auto_network", "XLiveSystem_JoinSessionRecord", GAME_MEMBER(XLiveSystem_JoinSessionRecord)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_RefreshSessionRecords), "auto_network", "XLiveSystem_RefreshSessionRecords", GAME_MEMBER(XLiveSystem_RefreshSessionRecords)},
    {EXE_ROW(fn::network::XLiveSystem_Update), "auto_network", "XLiveSystem_Update", GAME_MEMBER(XLiveSystem_Update)},
    {EXE_ROW(fn::network::XLiveSystem_ClearByte4AndContinue_Slot1B4), "auto_network", "XLiveSystem_ClearByte4AndContinue_Slot1B4", GAME_MEMBER(XLiveSystem_ClearByte4AndContinue_Slot1B4)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_Construct), "auto_network", "XLiveVoice_Construct", GAME_MEMBER(XLiveVoice_Construct)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_GetLocalChatData), "auto_network", "XLiveVoice_GetLocalChatData", GAME_MEMBER(XLiveVoice_GetLocalChatData)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_SubmitIncomingChatData), "auto_network", "XLiveVoice_SubmitIncomingChatData", GAME_MEMBER(XLiveVoice_SubmitIncomingChatData)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_ApplyTalkerPriority), "auto_network", "XLiveVoice_ApplyTalkerPriority", GAME_MEMBER(XLiveVoice_ApplyTalkerPriority)},
    {EXE_ROW(fn::sound::BSP_XLiveVoice_SetMuteAllAndReapply), "auto_network", "XLiveVoice_SetMuteAllAndReapply", GAME_MEMBER(XLiveVoice_SetMuteAllAndReapply)},
};
extern "C" const x32::Fn k3a_00A47EE0 = GAME_MEMBER(XLiveSystem_Construct); extern "C" void k3_00A47EE0(x32::Cpu& c) { k3a_00A47EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49000 = GAME_MEMBER(XLiveVoice_GetLocalChatData); extern "C" void k3_00A49000(x32::Cpu& c) { k3a_00A49000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A48450 = GAME_MEMBER(XLiveSystem_RefreshSessionRecords); extern "C" void k3_00A48450(x32::Cpu& c) { k3a_00A48450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49040 = GAME_MEMBER(XLiveVoice_SubmitIncomingChatData); extern "C" void k3_00A49040(x32::Cpu& c) { k3a_00A49040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49110 = GAME_MEMBER(XLiveVoice_ApplyTalkerPriority); extern "C" void k3_00A49110(x32::Cpu& c) { k3a_00A49110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A49180 = GAME_MEMBER(XLiveVoice_SetMuteAllAndReapply); extern "C" void k3_00A49180(x32::Cpu& c) { k3a_00A49180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A48F10 = GAME_MEMBER(XLiveVoice_Construct); extern "C" void k3_00A48F10(x32::Cpu& c) { k3a_00A48F10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
