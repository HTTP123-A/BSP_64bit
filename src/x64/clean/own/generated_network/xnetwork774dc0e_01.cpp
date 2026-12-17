// xnetwork774dc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork774dc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork774dc0e {
namespace {
// 774DC0
SessionMessage* SessionMessage_VOICEDATA_ConstructFromPacket(SessionMessage* self, Object_2* object) {
    exe::SessionMessage_ConstructBase(self, 41);
    self->field_4 = 2;
    self->vtable = kTable_SessionMessage;
    self->name = object->field_0;
    self->direction = object->field_4;
    exe::function_774150(&self->entries, &object->field_8);
    return self;
}

// 774E30
void Session_SendLocalVoice(Session* self, Object_2* object, u32) {
    const s32 role = self->role;
    if (role == 1 || role == 2) {
        auto* playerByXuid = exe::Session_FindPlayerByXuid(object->field_0, object->field_4);
        if (playerByXuid) {
            auto* child_50 = playerByXuid->field_50.get();
            if (child_50) {
                exe::PlayerRecord_StampVoiceTime(child_50->playerRecord_D50, 1);
                if (g_E188A8->field_5D4 == 13) {
                    auto* playerByXuid2 = exe::Session_FindPlayerByXuid(object->field_0, object->field_4);
                    struct { SessionMessage part; u8 rest[12]; } sessionMessage_{};
                    SessionMessage& sessionMessage = sessionMessage_.part;
                    auto* constructFromPacket = exe::SessionMessage_VOICEDATA_ConstructFromPacket(&sessionMessage, object);
                    exe::Session_SendToTeamUnmuted(self, playerByXuid2->field_28, constructFromPacket, object->field_0, object->field_4, child_50);
                    exe::SessionMessage_VOICEDATA_Destruct(&sessionMessage);
                }
                else {
                    struct { SessionMessage part; u8 rest[12]; } sessionMessage2_{};
                    SessionMessage& sessionMessage2 = sessionMessage2_.part;
                    auto* constructFromPacket2 = exe::SessionMessage_VOICEDATA_ConstructFromPacket(&sessionMessage2, object);
                    exe::Session_SendToUnmutedPlayers(self, constructFromPacket2, object->field_0, object->field_4, child_50);
                    exe::SessionMessage_VOICEDATA_Destruct(&sessionMessage2);
                }
            }
        }
    }
}

// 774F40
Object_10* function_774F40(Length_error_std* self, u32, Object_10* object, Length_error_std* length_error_std, u32, Object_10* object2, u32, Object_10* object3, s32 arg8, u32) {
    if (self != length_error_std) {
        exe::function_773740(self, arg8);
        length_error_std->field_8 -= arg8;
    }
    (*object2->field_4.get()).address = addressOf(object3);
    (*object3->field_4.get()).address = addressOf(object);
    (*object->field_4.get()).address = addressOf(object2);
    auto* child_4 = object->field_4.get();
    object->field_4.address = object3->field_4.address;
    object3->field_4.address = object2->field_4.address;
    object2->field_4.address = addressOf(child_4);
    return object2;
}

// 7750E0
Object_11* function_7750E0(Object_11* self, Object_12* object) {
    auto* result = exe::function_76E990();
    self->field_4.address = addressOf(result);
    self->field_8 = 0;
    auto* child_4 = object->field_4.get();
    exe::function_7745A0(self, self, *result, object, *child_4, object, child_4, object);
    return self;
}

// 775160
s32* SessionHostInfo_BuildBlob(GameEmbeddedState* self, Ref<Object_14>* to, s32* to2) {
    auto* allocate2 = as<Object_14>(allocate(152u));
    (*to).address = addressOf(allocate2);
    auto* object_6 = g_E188A8.get();
    auto* object = &object_6->field_6A0;
    if (object->field_0 == 0) object = &object_6->field_68C;
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_F1B03C;
    exe::strncpy(allocate2, value_4, 32);
    (*to)->field_1F = 0;
    u32 global_F88A34 = g_F88A34;
    if (global_F88A34 >= 4u) global_F88A34 = 4u;
    s32 global_F88A38 = g_F88A38;
    if (global_F88A38 == 0) global_F88A38 = game::exe::var::data::data_F1B03C;
    exe::strncpy(&(*to)->field_20, global_F88A38, global_F88A34);
    at<u8>(&(*to)->field_20, s32(global_F88A34)) = 0;
    auto* object_62 = g_E188A8.get();
    auto* to3 = (*to).get();
    to3->field_28 = object_62->field_698;
    to3->field_2C = object_62->field_69C;
    (*to)->field_59 = g_E188A8->field_6A9;
    (*to)->field_30 = g_E188A8->field_6A8;
    const bool rankSetting = exe::SessionFilter_ReadRankSetting(&g_E188A8->field_650);
    (*to)->field_31 = rankSetting;
    (*to)->field_50 = g_F8ABE8->field_358;
    (*to)->field_54 = g_F8ABE8->field_35C;
    const s32 languageName = exe::GameSettings_GetLanguageName(game::exe::var::settingsObject);
    exe::strncpy(&(*to)->field_32, languageName, 16);
    auto* object_63 = g_E188A8.get();
    auto* to4 = (*to).get();
    to4->field_48 = object_63->field_728;
    to4->field_4C = object_63->field_72C;
    auto* child_18C = self->field_18C.get();
    call(u32(child_18C->field_C8->field_20), &child_18C->field_C8, {*to});
    (*to)->field_58 = g_F8A2FC->field_4C;
    *to2 = 152;
    return to2;
}

// 776050
// to polish: block left with break
void function_776050(Length_error_std* self, Length_error_std* length_error_std) {
    if (length_error_std != self) {
        auto* child_4 = self->field_4.get();
        auto* child_0 = child_4->field_0.get();
        auto* child_42 = length_error_std->field_4.get();
        auto* child_02 = child_42->field_0.get();
        s32 stricmp{};
        s32 stricmp2{};
        while (child_0 != child_4 && child_02 != child_42) {
            bool leave = false;
            bool leave2 = false;
            bool leave3 = false;
            do {
                if (child_02->field_8 == 0) {
                    stricmp = child_0->field_8 != 0 ? -1 : 0;
                }
                else {
                    if (child_0->field_8 == 0) {
                        stricmp2 = child_02->field_8 != 0 ? -1 : 0;
                        break;
                    }
                    stricmp = exe::stricmp(child_02->field_C, child_0->field_C);
                }
                if (stricmp < 0) {
                    leave2 = true;
                    break;
                }
                if (child_0->field_8 == 0) {
                    stricmp2 = child_02->field_8 != 0 ? -1 : 0;
                }
                else {
                    if (child_02->field_8 == 0) {
                        leave3 = true;
                        break;
                    }
                    stricmp2 = exe::stricmp(child_0->field_C, child_02->field_C);
                }
            } while (false);
            if (!leave2 && !leave3 && stricmp2 < 0) {
                child_0 = child_0->field_0.get();
                leave = true;
            }
            if (!leave2 && !leave) {
                const u32 value_14 = child_02->field_14;
                const u32 value_142 = child_0->field_14;
                if (value_14 > value_142 || (value_14 >= value_142 && child_02->field_10 >= child_0->field_10)) {
                    child_0 = child_0->field_0.get();
                    leave = true;
                }
            }
            if (leave) continue;
            auto* child_03 = child_02->field_0.get();
            exe::function_773740(self, 1);
            --length_error_std->field_8;
            (*child_02->field_4.get()).address = addressOf(child_03);
            (*child_03->field_4.get()).address = addressOf(child_0);
            (*child_0->field_4.get()).address = addressOf(child_02);
            auto* child_43 = child_0->field_4.get();
            child_0->field_4.address = child_03->field_4.address;
            child_03->field_4.address = child_02->field_4.address;
            child_02->field_4.address = addressOf(child_43);
            child_02 = child_03;
        }
        if (child_02 != child_42) {
            exe::function_774F40(self, self, child_4, length_error_std, length_error_std, child_02, length_error_std, child_42, length_error_std->field_8, 0);
        }
    }
}

// 776230
void PeerManager_PumpMessageQueues(PeerManager* self) {
    if (g_E188A8) {
        auto* mNetworkServer_188 = self->mNetworkServer_188.get();
        auto* mNetworkServer = mNetworkServer_188 ? mNetworkServer_188 : self->mNetworkServer_18C.get();
        struct { Object_20 part; u8 rest[8]; } local_{};
        Object_20& local = local_.part;
        if (mNetworkServer) {
            if (!mNetworkServer_188) mNetworkServer_188 = self->mNetworkServer_18C.get();
            auto* child_34 = mNetworkServer_188->field_34.get();
            call(imported(kImport_EnterCriticalSection), 0, {child_34});
            ++child_34->field_18;
            auto* child_0 = mNetworkServer_188->field_28.field_4->field_0.get();
            auto* object = &mNetworkServer_188->field_28;
            for (;;) {
                auto* child_4 = object->field_4.get();
                if (child_0 == child_4) break;
                auto* child_8 = child_0->field_8.get();
                exe::Session_OnPeerAdded(self, child_8);
                exe::MMultiPlayer_ServerAddPlayer(self, child_8);
                exe::Session_HostRefreshScene(self, child_8);
                local.field_4.address = addressOf(child_0);
                auto* child_02 = child_0->field_0.get();
                if (child_0 != object->field_4.get()) {
                    (*child_0->field_4.get()).address = addressOf(child_02);
                    child_0->field_0->field_4.address = child_0->field_4.address;
                    exe::free(child_0);
                    --object->field_8;
                }
                child_0 = child_02;
            }
            exe::function_76E850(object);
            auto* mNetworkServer_1882 = self->mNetworkServer_188.get();
            if (!mNetworkServer_1882) mNetworkServer_1882 = self->mNetworkServer_18C.get();
            auto* child_342 = mNetworkServer_1882->field_34.get();
            --child_342->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_342});
            if (self->field_F4 != 0) {
                auto* result = callVirtual<Object_26*>(g_1090AB0.get(), 8, {&local});
                const float x = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
                if (x - g_E0AF18 > 0.25f) {
                    g_E0AF18 = x;
                    auto* mNetworkServer_1883 = self->mNetworkServer_188.get();
                    if (mNetworkServer_1883) exe::MNetworkServer_KickTimedOutPeers(mNetworkServer_1883, 8.0f);
                    auto* mNetworkServer_18C = self->mNetworkServer_18C.get();
                    if (mNetworkServer_18C) exe::MNetworkClient_CheckServerSilence(mNetworkServer_18C, 8.0f);
                }
            }
            auto* mNetworkServer_1884 = self->mNetworkServer_188.get();
            if (!mNetworkServer_1884) mNetworkServer_1884 = self->mNetworkServer_18C.get();
            auto* child_24 = mNetworkServer_1884->field_24.get();
            call(imported(kImport_EnterCriticalSection), 0, {child_24});
            ++child_24->field_18;
            auto* child_03 = mNetworkServer_1884->field_18.field_4->field_0.get();
            auto* object2 = &mNetworkServer_1884->field_18;
            for (;;) {
                auto* child_42 = object2->field_4.get();
                if (child_03 == child_42) break;
                auto* child_82 = child_03->field_8.get();
                if (child_82->field_D50 != 0) exe::Session_HostRemovePeerPlayer(self, object2, child_82);
                exe::Session_OnPeerRemoved(self, child_82);
                local.field_4.address = addressOf(child_03);
                auto* child_04 = child_03->field_0.get();
                if (child_03 != object2->field_4.get()) {
                    (*child_03->field_4.get()).address = addressOf(child_04);
                    child_03->field_0->field_4.address = child_03->field_4.address;
                    exe::free(child_03);
                    --object2->field_8;
                }
                child_03 = child_04;
            }
            exe::function_76E850(object2);
            auto* mNetworkServer_1885 = self->mNetworkServer_188.get();
            if (!mNetworkServer_1885) mNetworkServer_1885 = self->mNetworkServer_18C.get();
            auto* child_242 = mNetworkServer_1885->field_24.get();
            --child_242->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_242});
        }
    }
}

// 776540
void function_776540(Object_28* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            auto* object = &child_0->field_8;
            exe::function_774050(object);
            exe::free(object->field_4);
            object->field_4 = 0;
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 7767F0
Object_31* function_7767F0(s32 arg1, s32 arg2, Object_12* object) {
    auto* allocate2 = as<Object_31>(allocate(20u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* object2 = &allocate2->field_8;
    if (object2) exe::function_7750E0(object2, object);
    return allocate2;
}

// 777820
void Session_ReceiveHint(Session* self, s32 arg1) {
    if (self->role != 1) exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(self), arg1 + 24, 1);
}

// 778450
void Session_PumpStep(Session* self, float x1) {
    const s32 global_F876A1 = g_F876A1;
    g_F876A1 = 1;
    const float x_278 = self->field_278;
    if (x_278 > 0.0f) {
        const float x = x_278 - x1;
        self->field_278 = x;
        if (0.0f >= x) {
            auto* transport = self->transport.get();
            if (transport) {
                callVirtual(transport, 0, {1});
                self->transport.address = 0;
            }
            auto* fallbackTransport = self->fallbackTransport.get();
            if (fallbackTransport) {
                callVirtual(fallbackTransport, 0, {1});
                self->fallbackTransport.address = 0;
            }
            self->field_278 = -1.0f;
        }
    }
    auto* object_18 = g_F8A2FC.get();
    if (object_18) callVirtual(object_18, 23, {x1});
    if (self->role == 0) {
        exe::Session_DrainMessageQueue(self);
        g_F876A1 = u8(global_F876A1);
        return;
    }
    exe::Session_UpdateTransport(self, x1);
    auto* fallbackTransport2 = self->fallbackTransport.get();
    if (fallbackTransport2) exe::MNetworkClient_MergePendingHosts(fallbackTransport2);
    exe::Session_UpdateClientClockScale(self);
    exe::Session_PumpReceiveQueue(self);
    exe::PeerManager_PumpMessageQueues(self);
    g_F876A1 = u8(global_F876A1);
}

// 778560
void Multiplayer_Tick(Multiplayer* self, float x1) {
    exe::Session_PumpStep(self, x1);
    exe::Session_FlushOutboundStep(self, x1, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SessionMessage_VOICEDATA_ConstructFromPacket), "auto_network", "SessionMessage_VOICEDATA_ConstructFromPacket", GAME_MEMBER(SessionMessage_VOICEDATA_ConstructFromPacket)},
    {EXE_ROW(fn::sound::BSP_Session_SendLocalVoice), "auto_network", "Session_SendLocalVoice", GAME_MEMBER(Session_SendLocalVoice)},
    {EXE_ROW(fn::network::fn_774F40), "auto_network", "function_774F40", GAME_MEMBER(function_774F40)},
    {EXE_ROW(fn::network::fn_7750E0), "auto_network", "function_7750E0", GAME_MEMBER(function_7750E0)},
    {EXE_ROW(fn::network::SessionHostInfo_BuildBlob), "auto_network", "SessionHostInfo_BuildBlob", GAME_MEMBER(SessionHostInfo_BuildBlob)},
    {EXE_ROW(fn::network::fn_776050), "auto_network", "function_776050", GAME_MEMBER(function_776050)},
    {EXE_ROW(fn::network::BSP_PeerManager_PumpMessageQueues), "auto_network", "PeerManager_PumpMessageQueues", GAME_MEMBER(PeerManager_PumpMessageQueues)},
    {EXE_ROW(fn::network::fn_776540), "auto_network", "function_776540", GAME_MEMBER(function_776540)},
    {EXE_ROW(fn::network::fn_7767F0), "auto_network", "function_7767F0", GAME_STDCALL(function_7767F0)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveHint), "auto_network", "Session_ReceiveHint", GAME_MEMBER(Session_ReceiveHint)},
    {EXE_ROW(fn::network::BSP_Session_PumpStep), "auto_network", "Session_PumpStep", GAME_MEMBER(Session_PumpStep)},
    {EXE_ROW(fn::network::Multiplayer_Tick), "auto_network", "Multiplayer_Tick", GAME_MEMBER(Multiplayer_Tick)},
};
extern "C" const x32::Fn k3a_00774E30 = GAME_MEMBER(Session_SendLocalVoice); extern "C" void k3_00774E30(x32::Cpu& c) { k3a_00774E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00778450 = GAME_MEMBER(Session_PumpStep); extern "C" void k3_00778450(x32::Cpu& c) { k3a_00778450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00774DC0 = GAME_MEMBER(SessionMessage_VOICEDATA_ConstructFromPacket); extern "C" void k3_00774DC0(x32::Cpu& c) { k3a_00774DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00774F40 = GAME_MEMBER(function_774F40); extern "C" void k3_00774F40(x32::Cpu& c) { k3a_00774F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007750E0 = GAME_MEMBER(function_7750E0); extern "C" void k3_007750E0(x32::Cpu& c) { k3a_007750E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00776050 = GAME_MEMBER(function_776050); extern "C" void k3_00776050(x32::Cpu& c) { k3a_00776050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00776230 = GAME_MEMBER(PeerManager_PumpMessageQueues); extern "C" void k3_00776230(x32::Cpu& c) { k3a_00776230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00777820 = GAME_MEMBER(Session_ReceiveHint); extern "C" void k3_00777820(x32::Cpu& c) { k3a_00777820(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
