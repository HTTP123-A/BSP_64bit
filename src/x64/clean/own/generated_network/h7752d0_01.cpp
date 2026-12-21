// by hand: fix_ai, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h7752d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7752d0 {
namespace {
// two internet addresses for the log, the second one backwards
void logAddresses(u32 format, u32 server, u32 peer) {
    exe::function_4254B0(format, u8(server), u8(server >> 8), u8(server >> 16), server >> 24, peer >> 24, u8(peer >> 16), u8(peer >> 8), u8(peer));
}

// 7752D0
// to polish: 39 places without a name, block left with break, long
void MMultiPlayer_ServerAddPlayer(MMultiPlayer* self, Object_4* peer) {
    auto* sessionTransport_188 = self->sessionTransport_188.get();
    Object_4* object{};
    if (sessionTransport_188->field_10 == 0) {
        object = nullptr;
    }
    else {
        auto* child_C = sessionTransport_188->field_C.get();
        char* p = pointer<char>(at<s32>(child_C, 0));
        checked::checkIterator(p != child_C);
        object = pointer<Object_4>(at<s32>(p, 8));
    }
    String string{};
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    Object_11* claimParticipantRecord{};
    if (object == peer && (self->field_F4 != 1 || self->field_168 == 0)) {
        auto* game2 = g_E188A8.get();
        const s32 value_6A9 = game2->field_6A9;
        const s32 value_6A8 = game2->field_6A8;
        string.length = game2->field_698.address;
        void* global_F88A38 = g_F88A38.get();
        const s32 value = u8(value_6A9);
        string.characters.address = game2->field_69C.address;
        if (!global_F88A38) global_F88A38 = pointer<void>(game::exe::var::data::data_F1B03C);
        auto* object2 = &game2->field_6A0;
        if (game2->field_6A0.field_0 == 0) object2 = &game2->field_68C;
        auto* child_4 = object2->field_4.get();
        if (!child_4) child_4 = pointer<Object_15>(game::exe::var::data::data_F1B03C);
        const s32 result = callVirtual<s32>(peer, 1);
        claimParticipantRecord = exe::Game_ClaimParticipantRecord(g_E188A8, 0, peer, child_4, global_F88A38, string.length, string.characters, value, value_6A8, result);
        claimParticipantRecord->field_90 = exe::SessionFilter_ReadRankSetting(&g_E188A8->profile);
        g_E188A8->localSlot.address = claimParticipantRecord->field_1C.address;
    }
    else {
        auto* child_8 = peer->field_8.get();
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        exe::Session_PostSystemChatLine(8, 7, self, exe::NativeString_Assign(&string2, child_8), &string);
        string2.destroy();
        string.destroy();
        const s32 result2 = callVirtual<s32>(peer, 1);
        const s32 value_30 = child_8->field_30;
        auto* child_28 = child_8->field_28.get();
        void* p2 = &child_8->field_20;
        auto* game3 = g_E188A8.get();
        claimParticipantRecord = exe::Game_ClaimParticipantRecord(game3, 1, peer, child_8, p2, child_28, child_8->field_2C, child_8->field_59, value_30, result2);
        claimParticipantRecord->field_90 = child_8->field_31;
    }
    const u32 value_D78 = peer->field_D78;
    peer->field_D50.address = addressOf(claimParticipantRecord);
    struct { SessionMessage part; u8 rest[164]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    sessionMessage.position[0] = 0;
    part<s32>(sessionMessage.position, 1) = 0;
    sessionMessage.field_31 = 0;
    sessionMessage.field_35 = 0;
    sessionMessage.field_39 = 0;
    sessionMessage.field_3D = 0;
    sessionMessage.field_41 = 0;
    sessionMessage.field_45 = 0;
    sessionMessage.field_49 = 0;
    sessionMessage.field_4D = 0;
    sessionMessage.field_4F = 0;
    if (value_D78 == 0u) {
        claimParticipantRecord->field_94.address = addressOf(pointer<char>(0x2));
    }
    else {
        exe::function_A4D49A(peer->field_D78, as<Object_8>(sessionMessage.position), 0);
        if (exe::function_A4D434(as<Object_8>(sessionMessage.position), &sessionMessage.field_28) == 0) {
            claimParticipantRecord->field_94.address = sessionMessage.field_28.address;
        }
    }
    char* p3 = pointer<char>(u32(shiftRight(self->field_268, 32)));
    const s32 value2 = part<s32>(self->field_268, 0);
    auto* child_1C = claimParticipantRecord->field_1C.get();
    exe::SessionMessage_ConstructBase(&sessionMessage, 37);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage37;
    sessionMessage.name.length = addressOf(child_1C);
    sessionMessage.name.characters.address = addressOf(p3);
    sessionMessage.entries = value2;
    exe::Session_SendMessageToNonlocalPeer(self, peer, &sessionMessage);
    s32 value3 = 0;
    char* p4 = nullptr;
    Object_5 local{};
    u32 value4{};
    u32 value5{};
    do {
        auto* object3 = as<Object_11>(advance(g_E188A8.get(), value3 + 1864));
        if (object3 != claimParticipantRecord && object3->field_8 != 0) {
            auto* child_50 = object3->field_50.get();
            auto* child_82 = child_50->field_8.get();
            child_1C = !child_82 ? pointer<char>(addressOf(child_1C) & 0xFFFFFF00u) : pointer<char>((addressOf(child_1C) & 0xFFFFFF00u) | child_82->field_58);
            const u32 value_D782 = child_50->field_D78;
            value4 = (value4 & 0xFFFFFFu) | u8(value_D782 >> 16) * 0x1000000;
            const u32 value6 = (value5 & 0xFF00FFFFu) | (value_D782 >> 24) * 65536;
            const u32 value7 = (value_D782 & 0xFFFFFFu) | u8(value_D782) * 0x1000000;
            const u32 value8 = (value4 >> 24) * 256;
            const u32 value9 = (((value7 & 0xFF00FFFFu) | u8(value7 >> 8) * 65536) & 0xFFFF00FFu) | value8;
            const u32 value10 = (value9 & 0xFFFFFF00u) | u8(value6 >> 16);
            const s32 value_DC = object3->field_DC;
            const s32 value_D8 = object3->field_D8;
            value5 = (value6 & 0xFFFFFFu) | object3->field_90 * 0x1000000;
            at<u8>(&string2, 12) = object3->field_88;
            sessionMessage.field_24 = object3->field_89;
            auto* child_80 = object3->field_80.get();
            local.field_50 = value_DC;
            string2.length = addressOf(child_80);
            const s32 value_86 = child_82->field_86;
            string2.characters.address = object3->field_84.address;
            auto* child_1C2 = object3->field_1C.get();
            local.field_4C = value_D8;
            string.length = addressOf(child_1C2);
            local.field_48 = object3->field_D4;
            local.field_44 = object3->field_D0;
            local.field_40.address = addressOf(&object3->field_E0);
            local.field_3C.address = addressOf(child_1C);
            local.field_38 = child_82->field_82;
            local.field_34 = child_82->field_7E;
            local.field_24 = value_86;
            local.field_28 = child_82->field_8A;
            local.field_2C = child_82->field_8E;
            local.field_30 = child_82->field_92;
            auto* child_94 = object3->field_94.get();
            std::memcpy(&local, &child_82->field_5A, 36u);
            const s32 value11 = value5 >> 24;
            const s32 result3 = callVirtual<s32>(child_50, 1);
            const s32 value12 = at<s32>(&sessionMessage, 36);
            const s32 value13 = at<s32>(&string2, 12);
            auto* characters = string2.characters.get();
            void* p5 = &object3->field_78;
            char* length2 = pointer<char>(string2.length);
            void* p6 = &object3->field_58;
            char* length3 = pointer<char>(string.length);
            const s32 value_0 = local.field_0;
            const s32 value_4 = local.field_4;
            const s32 value_8 = local.field_8;
            const s32 value_C = local.field_C;
            const s32 value_10 = local.field_10;
            const s32 value_14 = local.field_14;
            const s32 value_18 = local.field_18;
            const s32 value_1C = local.field_1C;
            const s32 value_20 = local.field_20;
            const s32 value_24 = local.field_24;
            const s32 value_28 = local.field_28;
            const s32 value_2C = local.field_2C;
            const s32 value_302 = local.field_30;
            const s32 value_34 = local.field_34;
            const s32 value_38 = local.field_38;
            auto* child_3C = local.field_3C.get();
            auto* child_40 = local.field_40.get();
            const s32 value_44 = local.field_44;
            const s32 value_48 = local.field_48;
            const s32 value_4C = local.field_4C;
            const s32 value_50 = local.field_50;
            exe::Session_SendMessageToNonlocalPeer(self, peer, exe::SessionMessage04_BuildAddPlayer(&sessionMessage.field_98, length3, length2, characters, p6, p5, value10, value12, value13, result3, value11, child_94, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_302, value_34, value_38, child_3C, child_40, value_44, value_48, value_4C, value_50));
            logAddresses(kText_ADD_PLAYER__Server_d_d_d_d_Peer_d_d_d_d, object3->field_50->field_D78, value_D782);
            auto* child_20 = object3->field_20.get();
            if (s32(addressOf(child_20)) >= 0) {
                exe::SessionMessage_ConstructBase(&sessionMessage, 25);
                sessionMessage.field_4 = 1;
                sessionMessage.vtable = kTable_Session;
                sessionMessage.name.length = addressOf(p4);
                sessionMessage.name.characters.address = addressOf(child_20);
                exe::Session_SendMessageToNonlocalPeer(self, peer, &sessionMessage);
                if (object3->field_C != 0) {
                    exe::SessionMessage_ConstructBase(&sessionMessage, 29);
                    sessionMessage.field_4 = 1;
                    sessionMessage.vtable = kTable_Session_;
                    sessionMessage.name.length = addressOf(p4);
                    part<u8>(sessionMessage.name.characters, 0) = 1;
                    part<u8>(sessionMessage.name.characters, 1) = 1;
                    exe::Session_SendMessageToNonlocalPeer(self, peer, &sessionMessage);
                }
            }
        }
        ++p4;
        value3 += 280;
    } while (value3 < 2240);
    s32 value17 = 6348;
    char* p9 = nullptr;
    do {
        value5 = (value5 & 0xFFFFFFu) | pointer<u8>(at<s32>(g_E188A8, value17))[10] * 0x1000000;
        exe::SessionMessage_ConstructBase(&sessionMessage, 30);
        sessionMessage.field_4 = 1;
        sessionMessage.vtable = kTable_Session__;
        sessionMessage.name.length = addressOf(p9);
        part<u8>(sessionMessage.name.characters, 0) = u8(value5 >> 24);
        exe::Session_SendMessageToNonlocalPeer(self, peer, &sessionMessage);
        string.length = at<s32>(pointer<u8>(at<s32>(g_E188A8, value17)), 44);
        exe::SessionMessage_ConstructBase(&sessionMessage, 31);
        sessionMessage.field_4 = 1;
        sessionMessage.vtable = kTable_SessionMessage31;
        sessionMessage.name.length = addressOf(p9);
        sessionMessage.name.characters.address = string.length;
        exe::Session_SendMessageToNonlocalPeer(self, peer, &sessionMessage);
        value17 += 4;
        ++p9;
    } while (value17 < 6380);
    auto* child_503 = claimParticipantRecord->field_50.get();
    auto* child_83 = child_503->field_8.get();
    auto* p10 = !child_83 ? pointer<char>(addressOf(child_1C) & 0xFFFFFF00u) : pointer<char>((addressOf(child_1C) & 0xFFFFFF00u) | child_83->field_58);
    const u32 value_D783 = child_503->field_D78;
    const u32 value18 = (value5 & 0xFF00FFFFu) | (value_D783 >> 24) * 65536;
    const u32 value19 = (value_D783 & 0xFFFFFFu) | u8(value_D783) * 0x1000000;
    const u32 value20 = (((value19 & 0xFF00FFFFu) | u8(value19 >> 8) * 65536) & 0xFFFFFF00u) | u8(value18 >> 16);
    const s32 value21 = u8(value_D783 >> 16);
    const u32 value22 = (value20 & 0xFFFF00FFu) | u8(value21) * 256;
    logAddresses(kText_P2P_VOICE___PeerTableToC_S_d_d_d_d_P_d_d, value_D783, value_D783);
    const s32 value_DC2 = claimParticipantRecord->field_DC;
    const s32 value_D82 = claimParticipantRecord->field_D8;
    string.length = claimParticipantRecord->field_94.address;
    auto* child_504 = claimParticipantRecord->field_50.get();
    const u32 value25 = (value18 & 0xFFFFFFu) | claimParticipantRecord->field_90 * 0x1000000;
    sessionMessage.field_24 = claimParticipantRecord->field_88;
    at<u8>(&string2, 12) = claimParticipantRecord->field_89;
    auto* child_802 = claimParticipantRecord->field_80.get();
    local.field_50 = value_DC2;
    local.field_4C = value_D82;
    local.field_48 = claimParticipantRecord->field_D4;
    const s32 value_D0 = claimParticipantRecord->field_D0;
    string2.length = addressOf(child_802);
    auto* child_84 = claimParticipantRecord->field_84.get();
    local.field_44 = value_D0;
    string2.characters.address = addressOf(child_84);
    auto* child_1C3 = claimParticipantRecord->field_1C.get();
    const s32 value_82 = child_83->field_82;
    local.field_40.address = addressOf(&claimParticipantRecord->field_E0);
    local.field_3C.address = addressOf(p10);
    const s32 value_7E = child_83->field_7E;
    local.field_38 = value_82;
    const s32 value_862 = child_83->field_86;
    local.field_34 = value_7E;
    local.field_24 = value_862;
    local.field_28 = child_83->field_8A;
    local.field_2C = child_83->field_8E;
    local.field_30 = child_83->field_92;
    char* length4 = pointer<char>(string.length);
    std::memcpy(&local, &child_83->field_5A, 36u);
    const s32 value26 = value25 >> 24;
    const s32 result4 = callVirtual<s32>(child_504, 1);
    const s32 value27 = at<s32>(&string2, 12);
    const s32 value28 = at<s32>(&sessionMessage, 36);
    auto* characters2 = string2.characters.get();
    void* p13 = &claimParticipantRecord->field_78;
    char* length5 = pointer<char>(string2.length);
    void* p14 = &claimParticipantRecord->field_58;
    const s32 value_02 = local.field_0;
    const s32 value_42 = local.field_4;
    const s32 value_83 = local.field_8;
    const s32 value_C2 = local.field_C;
    const s32 value_102 = local.field_10;
    const s32 value_142 = local.field_14;
    const s32 value_182 = local.field_18;
    const s32 value_1C2 = local.field_1C;
    const s32 value_202 = local.field_20;
    const s32 value_242 = local.field_24;
    const s32 value_282 = local.field_28;
    const s32 value_2C2 = local.field_2C;
    const s32 value_303 = local.field_30;
    const s32 value_342 = local.field_34;
    const s32 value_382 = local.field_38;
    auto* child_3C2 = local.field_3C.get();
    auto* child_402 = local.field_40.get();
    const s32 value_442 = local.field_44;
    const s32 value_482 = local.field_48;
    const s32 value_4C2 = local.field_4C;
    const s32 value_502 = local.field_50;
    auto* buildAddPlayer = exe::SessionMessage04_BuildAddPlayer(&sessionMessage.field_98, child_1C3, length5, characters2, p14, p13, value22, value27, value28, result4, value26, length4, value_02, value_42, value_83, value_C2, value_102, value_142, value_182, value_1C2, value_202, value_242, value_282, value_2C2, value_303, value_342, value_382, child_3C2, child_402, value_442, value_482, value_4C2, value_502);
    exe::SessionTransport_BroadcastExcept(self->sessionTransport_188, buildAddPlayer, 0);
    exe::SessionMessage_ConstructBase(&sessionMessage.field_98, 23);
    sessionMessage.field_9C = 1;
    sessionMessage.field_98.field_0 = kTable_SessionMessage23;
    std::memcpy(&sessionMessage.field_B0, pointer<void>(game::exe::var::data::data_E1955C), 56u);
    exe::Session_SendMessageToNonlocalPeer(self, peer, &sessionMessage.field_98);
    exe::Session_SendMessageToNonlocalPeer(self, peer, exe::SessionMessage18_BuildSubScene(&sessionMessage, game::exe::var::data::data_E195C4, g_E188A8->mission->field_1098));
    sessionMessage.vtable = kTable_SessionMessage24;
    sessionMessage.name.destroy();
    auto* sessionTransport_1882 = self->sessionTransport_188.get();
    Object_4* object4{};
    if (sessionTransport_1882->field_10 == 0) {
        object4 = nullptr;
    }
    else {
        char* characters3 = pointer<char>(at<s32>(sessionTransport_1882->field_C.get(), 0));
        auto* child_C2 = sessionTransport_1882->field_C.get();
        string2.characters.address = addressOf(characters3);
        checked::checkIterator(characters3 != child_C2);
        object4 = pointer<Object_4>(at<s32>(characters3, 8));
    }
    if (object4 != peer) self->field_12B = u8(self->field_12B + 255);
    auto* sessionInfo = &self->field_100;
    exe::SessionInfo_RecountSlots(sessionInfo);
    const s32 value29 = s8(self->field_12B);
    const s32 value30 = s8(self->field_129);
    const s32 value31 = s8(self->field_12A);
    const s32 value32 = s8(self->field_127);
    const s32 value33 = s8(self->field_128);
    exe::function_4254B0(kText_MMultiPlayer_ServerAddPlayer_slot_d_d_pr, value33, value32, value31, value30, value29, s8(self->field_12C), s8(self->field_12D));
    const s32 value34 = addressOf(&self->field_8);
    const float averagePeerQuality = exe::Session_AveragePeerQuality(value34);
    const s32 value_170 = self->field_170;
    local.field_50 = value34;
    const s32 value_174 = self->field_174;
    local.field_50 = bitsOf(averagePeerQuality);
    const s32 value_12C = self->field_12C;
    void* p15 = &self->field_130;
    const s32 value_129 = self->field_129;
    const s32 value_127 = self->field_127;
    const s32 value_169 = self->field_169;
    const s32 value_12A = self->field_12A;
    const s32 value_128 = self->field_128;
    const s32 value_503 = local.field_50;
    auto* buildServerInfo = exe::SessionMessage05_BuildServerInfo(&sessionMessage.field_98, value_128, value_12A, sessionInfo, value_169, value_127, value_129, value_12C, self->field_12D, p15, value_170, value_174, value_503);
    exe::SessionTransport_BroadcastExcept(self->sessionTransport_188, buildServerInfo, 0);
    auto* game4 = g_E188A8.get();
    s32 value35 = 6348;
    s32 value36 = 0;
    s32 value37 = 0;
    s32 value38 = 0;
    s32 value39 = -1;
    s32 value40 = -1;
    bool leave = false;
    for (;;) {
        Object_17* object5 = pointer<Object_17>(at<s32>(game4, value35));
        if (object5->field_9 == 0) {
            if (object5->field_28 == 0) {
                ++value37;
            }
            else {
                ++value36;
            }
        }
        else {
            const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(game4);
            game4 = g_E188A8.get();
            if (effectiveGameMode == 7) break;
            Object_17* object6 = pointer<Object_17>(at<s32>(game4, value35));
            if (object6->field_28 == 0 && value39 < 0) {
                value39 = value38;
            }
            else if (object6->field_28 == 1 && value40 < 0) value40 = value38;
        }
        value35 += 4;
        ++value38;
        if (value35 >= 6380) {
            leave = true;
            break;
        }
    }
    bool leave2{};
    do {
        leave2 = false;
        if (!leave) {
            if (exe::Game_GetEffectiveGameMode(game4) == 7) break;
        }
        else {
            value38 = 0;
            if (exe::Game_GetEffectiveGameMode(game4) == 7) break;
        }
        if (value36 >= value37) {
            leave2 = true;
        }
        else {
            value39 = value40;
            leave2 = true;
        }
    } while (false);
    if (!leave2) value39 = value38;
    exe::Session_HostSelectPlayer(self, claimParticipantRecord->field_1C, value39);
    auto* sessionTransport_1883 = self->sessionTransport_188.get();
    Object_4* object7{};
    if (sessionTransport_1883->field_10 == 0) {
        object7 = nullptr;
    }
    else {
        auto* child_C3 = sessionTransport_1883->field_C.get();
        char* p16 = pointer<char>(at<s32>(child_C3, 0));
        checked::checkIterator(p16 != child_C3);
        object7 = pointer<Object_4>(at<s32>(p16, 8));
    }
    if (object7 == peer && (self->field_F4 != 1 || self->field_168 == 0)) {
        string2.length = 0;
        string2.characters.address = 0;
        at<s32>(&string2, 8) = 0;
        auto* game5 = g_E188A8.get();
        string2.length = game5->field_734.address;
        string2.characters.address = game5->field_730.address;
        exe::Session_SendMessageE3(&string2);
        return;
    }
    exe::function_4254B0(kText_Sending_PIMPS_to_new_client_d, claimParticipantRecord->field_1C);
    s32 value41 = 0;
    s32 value42 = 0;
    for (;;) {
        auto* object8 = as<Object_11>(advance(g_E188A8.get(), value41 + 1864));
        if (object8 != claimParticipantRecord && object8->field_8 != 0) {
            exe::SessionMessage_ConstructBase(&sessionMessage.field_50, 227);
            sessionMessage.field_54 = 1;
            sessionMessage.field_50 = kTable_SessionMessage;
            sessionMessage.field_68 = 0;
            sessionMessage.field_6C = 0;
            sessionMessage.field_70 = 0;
            const s32 value_E4 = object8->field_E4;
            const s32 value_E0 = object8->field_E0;
            sessionMessage.field_70 = object8->field_E8;
            sessionMessage.field_6C = value_E4;
            auto* child_505 = claimParticipantRecord->field_50.get();
            sessionMessage.field_68 = value_E0;
            sessionMessage.field_74.address = object8->field_1C.address;
            exe::Session_SendMessageToNonlocalPeer(self, child_505, &sessionMessage.field_50);
            exe::function_4254B0(kText_player_d_pimp_d_d, object8->field_1C, sessionMessage.field_68, sessionMessage.field_6C);
            const s32 value43 = at<s32>(g_E188A8, value41 + 2136);
            exe::SessionMessage_ConstructBase(&sessionMessage.field_78, 221);
            sessionMessage.field_7C = 1;
            sessionMessage.field_78 = kTable_Session___;
            sessionMessage.field_90 = value42;
            sessionMessage.field_94 = value43;
            exe::Session_SendMessageToNonlocalPeer(self, claimParticipantRecord->field_50, &sessionMessage.field_78);
            exe::function_4254B0(kText_player_d_unlock_unit_d, object8->field_1C, sessionMessage.field_94);
            sessionMessage.field_78 = kTable_SessionMessageRoot;
            exe::function_7F7D90(&sessionMessage.field_50);
        }
        ++value42;
        value41 += 280;
        if (value41 >= 2240) return;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MMultiPlayer_ServerAddPlayer), "auto_network", "MMultiPlayer_ServerAddPlayer", GAME_MEMBER(MMultiPlayer_ServerAddPlayer)},
};
extern "C" const x32::Fn k3a_007752D0 = GAME_MEMBER(MMultiPlayer_ServerAddPlayer); extern "C" void k3_007752D0(x32::Cpu& c) { k3a_007752D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
