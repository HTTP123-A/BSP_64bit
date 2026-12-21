// by hand: fix_network, 15.12.2026; the judge: proven. 22.12 (N1 step 5): 76C600 joins, both drains are local_queue.h
#include "session_pump_receive_queue_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "local_queue.h"   // the one queue of the local session (N1 step 5)

namespace game::net_session_pump_receive_queue {
namespace {
// an entity's message to the entity dispatcher (780670); it sets the answer on every way: 0 not yet, 1 kept, 2 done
s32 toEntity(SessionMessage* message) {
    s32 outcome = 2;
    exe::Session_DispatchQueuedMessage(message, &outcome);
    return outcome;
}

// gives a message to whoever it is for. The answer: 0 not yet, 1 somebody keeps it, 2 done
s32 deliver(Session* self, SessionMessage* message) {
    s32 outcome = 2;
    const auto is = [&](s32 type) { return callVirtual<bool>(message, 3 /* IsType */, {type}); };
    if (is(14)) self->field_274 = self->role == 2 && message->flag == 0;
    else if (is(15)) {}
    else if (is(16)) exe::Session_ReceiveConnState(self, message, &outcome);
    else if (is(17)) exe::Session_ReceiveLetsPlay(self, message, &outcome);
    else if (is(4)) exe::Session_ReceiveAddPlayer(self, message, &outcome);
    else if (is(6)) exe::Session_ReceiveRemovePlayer(self, message, &outcome);
    else if (is(5)) exe::Session_ApplyServerInfo(self, message, &outcome);
    else if (is(53)) exe::MissionNarrative_ApplyMissionInfoMessage(message, 0);
    else if (is(54)) {
        if (callVirtual<bool>(message, 4 /* AlwaysTrue */)) exe::ObjectiveSync_DispatchReceived(message);
        else outcome = 0;
    }
    else if (is(65)) exe::Stationary_ApplyStateMessage(message);
    else if (is(66)) {
        if (g_F89B3C != 0) {
            const OwnedString none;
            exe::spawn_manager_handle_message(g_F89B3C, message, &none);
        }
    }
    else if (is(67)) {
        if (g_F88C30) exe::PowerUpManager_OnPowerupMessage(g_F88C30, message);
    }
    else if (is(68)) {
        if (g_F88C30) exe::PowerUpManager_OnPowerupEffectMessage(g_F88C30, message);
    }
    else if (is(69)) {
        if (g_F88C30) exe::PowerUpManager_OnPowerupBindingMessage(g_F88C30, message);
    }
    else if (is(7)) message->sender->field_C = 8;
    else if (is(8)) exe::Session_ReceiveSceneName(self, message, &outcome);
    else if (is(9)) exe::Session_ReceiveSceneIndex(self, message, &outcome);
    else if (is(10)) exe::Session_HostRefreshScene(self, message->sender);
    else if (is(11)) exe::Session_ReceiveSceneLoad(self, message, &outcome);
    else if (is(13)) {
        if (self->transport) exe::PlayerRecord_SetSceneCheckResult(message->player, message->flag);
        else exe::Session_ClientCheckSceneLoad(self, message, &outcome);
    }
    else if (is(12)) {
        if (self->transport) exe::Session_HostReceiveSceneLoaded(self, message, &outcome);
        else if (g_E188A8->field_624 == 0) exe::Game_EnterMissionState(g_E188A8);
    }
    else if (is(18)) {
        if (self->role == 1) exe::Session_HostReceiveSceneTerm(self, message, &outcome);
        else exe::Session_ReceiveEndScene(self, message, &outcome);
    }
    else if (is(19)) {
        if (self->role == 1) exe::Session_HostReceiveQuit(self, message, &outcome);
        else exe::Session_ReceiveGameClosed(self, message, &outcome);
    }
    else if (is(20)) exe::Session_ReceiveKicked(self, message, &outcome);
    else if (is(21)) {
        exe::ScoreSyncMessage_Apply(message, 0);
        g_F8A2FC->field_74 = 0;
    }
    else if (is(22)) exe::ObjectiveListsMessage_Apply(message);
    else if (is(25)) {
        if (self->transport) exe::Session_HostSelectPlayer(self, message->value, message->field_1C);
        else exe::Session_ClientApplySelectPlayer(0, message->value, message->field_1C);
    }
    else if (is(26)) exe::Session_SwapSlotRequest(self, message->value, message->field_1C);
    else if (is(27)) exe::Session_SwapSlotAccept(self, message->value, message->field_1C);
    else if (is(28)) exe::Session_SwapSlotRefuse(self, message->value, message->field_1C);
    else if (is(23)) exe::MultiGameLobby_CheckSettingsChanged(message, 0);
    else if (is(24)) exe::Session_ShowChatText(self, self, &message->value, message->field_20);
    else if (is(29)) exe::Session_ReceiveReadyPlayer(self, message, &outcome);
    else if (is(30)) exe::Session_ReceiveAiEnable(self, message);
    else if (is(31)) exe::Session_ReceiveAiSkillLevel(self, message);
    else if (is(32)) exe::Session_ReceivePlayerSurrender(self, message, &outcome);
    else if (is(33)) exe::Session_ReceiveChat(self, message, &outcome);
    else if (is(34)) exe::Session_ReceiveHint(self, message);
    else if (is(35)) exe::Session_ReceiveCounter(self, message);
    else if (is(36)) exe::MapPing_HandleReceived(message);
    else if (is(77)) exe::SessionMessage4D_ReceivePendingSelection(self, message, &outcome);
    else if (is(37)) exe::Session_ReceiveMyPlayer(self, message, &outcome);
    else if (is(42)) exe::MusicDirector_SetLevel(g_F8BBCC, message->value);
    else if (is(43)) exe::Session_ReceiveBlackout(self, message, &outcome);
    else if (is(44)) exe::Session_ReceiveCountdown(self, message, &outcome);
    else if (is(45)) exe::Session_ReceiveMovCamHandModeTargeted(self, message, &outcome);
    else if (is(46)) exe::Session_ReceiveMovCamRefPosPolar(self, message, &outcome);
    else if (is(47)) exe::Session_ReceiveMovCamRefPosRadius(self, message, &outcome);
    else if (is(48)) exe::Session_ReceiveMovCamPathPointProperty(self, message, &outcome);
    else if (is(49)) exe::Session_ReceiveMovCamAddInterpolator(self, message, &outcome);
    else if (is(50)) exe::Session_ReceiveMovCamDeviationFactor(self, message, &outcome);
    else if (is(51)) exe::Session_ReceiveMovCamNewAddPosition(self, message, &outcome);
    else if (is(52)) exe::Session_ReceiveMovCamBlackBar(self, message, &outcome);
    else if (is(194)) {}
    else if (is(38)) {
        if (self->transport) exe::Session_ServerReceiveAddRemoteVoice(self, message, &outcome);
        else exe::Session_ClientReceiveAddRemoteVoice(self, message, &outcome);
    }
    else if (is(39)) {
        if (self->transport) exe::Session_ServerReceiveRemoveRemoteVoice(self, message, &outcome);
        else exe::Session_ClientReceiveRemoveRemoteVoice(self, message, &outcome);
    }
    else if (is(40)) exe::Session_ReceiveMuteRemoteVoice(self, message, &outcome);
    else if (is(41)) exe::Session_ReceiveVoiceData(self, message, &outcome);
    else if (is(85)) exe::PlayerRecord_SetCameraState(message->player, message->tick, &message->value, &message->field_24, message->field_30, message->field_34);
    else if (is(215)) exe::Session_SpawnPlayerVehicles(message->flag != 0);
    else if (is(70)) outcome = toEntity(message);
    else if (is(221)) exe::Session_ReceivePlayerUnlockUnit(self, message);
    else if (is(222)) exe::TacticalLibrary_ReceiveDlcList(g_E198AC->tacticalLibrary_70, message);
    else if (is(225)) exe::SessionMessage_StartDialog_Apply(g_E188A8->dialogue, message);
    else if (is(226)) exe::MessageManager_LoadMessageMap(g_E188A8->messageManager_21DC, &message->value, message->field_20);
    else if (is(227)) exe::Session_ReceiveMessageE3(message);
    else if (is(228)) exe::Session_ReceiveSessionManager(self, message, &outcome);
    else if (is(229)) exe::Session_HandleHitFeedbackMessage(g_F8A0C4, message, &outcome);
    else if (is(230)) exe::WarningManager_ReportCommandBuilding(g_F8A0C4, message, &outcome);
    else if (is(231)) exe::Session_HandleWarningStringMessage(g_F8A0C4, 0, message, &outcome);
    else if (is(232)) exe::Session_ReceiveVoiceChange(self, message, &outcome);
    else if (is(233) && g_E1AED4) {
        OwnedString id;
        id.assign(message->text);
        exe::MetricsSystem_SetSessionId(g_E1AED4, id.length, id.characters);
        exe::MetricsSystem_ReportMissionStart(g_E1AED4, 0, 9, 0);
    }
    return outcome;
}

// the session's list as the one queue of local_queue.h (places counted, never a pointer into the list kept across a handler)
struct SessionQueue {
    Session* self;
    static const Game* game() { return g_E188A8.get(); }
    u32 size() const { return u32(self->queueLength); }
    SessionMessage* at(u32 i) const { return self->queue.get()[i].get(); }
    void removeAt(u32 i) { Ref<SessionMessage>* const list = self->queue.get(); for (u32 k = i; k + 1 < size(); ++k) list[k] = list[k + 1]; --self->queueLength; }
    void setInsertAt(u32 i) { self->nextInQueue.address = addressOf(self->queue.get() + i); }
    void clearInsertAt() { self->nextInQueue.address = 0; }
    bool live() const { return game() != nullptr; }
    bool keepsWaiting(const SessionMessage* message) const { return game()->state >= 10 || message->tick <= 0; }
    void dropped(const SessionMessage* message) { exe::log(game::exe::var::text::multi_msg_s_from_tick_d_is_dropped_in_ga, table_E0AB68[message->kind], message->tick, game()->state); }
    void discard(SessionMessage* message) { callVirtual(message, 0 /* ScalarDelete */, {1}); }
};

// 777850: the host's (and a client's) turn of the queue: the session's own kinds first, entity messages through kind 70
void Session_PumpReceiveQueue(Session* self) {
    exe::GamePeer_FlushMatchingRecords(self->transport ? self->transport : self->fallbackTransport);
    SessionQueue queue{self};
    net::local_queue::drain(queue, [&](SessionMessage* message) { return deliver(self, message); });
}

// 76C600: the turn of the queue when the game is alone (role 0): every message goes to the entity dispatcher (780670)
void Session_DrainMessageQueue(Session* self) {
    SessionQueue queue{self};
    net::local_queue::drain(queue, [](SessionMessage* message) { return toEntity(message); });
}

const x32::Fn kPumpRow = GAME_MEMBER(Session_PumpReceiveQueue), kDrainRow = GAME_MEMBER(Session_DrainMessageQueue);
x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_PumpReceiveQueue), "net_session_pump_receive_queue", "Session_PumpReceiveQueue", kPumpRow},
    {EXE_ROW(fn::network::BSP_Session_DrainMessageQueue), "net_session_pump_receive_queue", "Session_DrainMessageQueue", kDrainRow},
};
extern "C" const x32::Fn k3a_0076C600 = kDrainRow; extern "C" void k3_0076C600(x32::Cpu& c) { k3a_0076C600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00777850 = kPumpRow; extern "C" void k3_00777850(x32::Cpu& c) { k3a_00777850(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
