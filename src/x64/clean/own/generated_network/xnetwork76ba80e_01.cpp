// xnetwork76ba80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork76ba80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork76ba80e {
namespace {
// 76BA80
SessionMessage28* SessionMessage28_BuildSwapSlotRefuse(SessionMessage28* self, s32 arg1, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 28);
    self->field_18 = arg1;
    self->field_4 = 1;
    self->field_1C = arg2;
    self->field_0 = kTable_SessionMessage28;
    return self;
}

// 76BB60
SessionMessage23* SessionMessage23_ConstructFromSettings(SessionMessage23* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 23);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage23;
    std::memcpy(&self->field_18, pointer<void>(arg1), 56u);
    return self;
}

// 76BC40
SessionMessage11* SessionMessage11_ConstructWithValue(SessionMessage11* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 11);
    self->field_18 = arg1;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage11;
    return self;
}

// 76BD70
// to polish: 2 places without a name
s32 SessionMessage2D_ResolveEntity(SessionMessage2D* self) {
    const s32 value_18 = self->field_18;
    if (value_18 >= g_F89A10) return at<s32>(g_F89AA8, (value_18 - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (value_18 - g_F89A0C) * 16 + 12);
}

// 76BFE0
SessionMessage40* SessionMessage40_BuildMuteRemoteVoice(SessionMessage40* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    exe::SessionMessage_ConstructBase(self, 40);
    self->field_18 = arg1;
    self->field_1C = arg2;
    self->field_24 = arg4;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage40;
    self->field_20 = arg3;
    self->field_28 = u8(arg5);
    return self;
}

// 76C190
void Session_BroadcastLoadingBegin(Session* self) {
    if (self->role == 1) {
        SessionMessage sessionMessage{};
        exe::SessionMessage_ConstructBase(&sessionMessage, 14);
        sessionMessage.field_4 = 1;
        sessionMessage.vtable = kTable_Session;
        sessionMessage.name = 0;
        exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
        auto* transport = self->transport.get();
        sessionMessage.vtable = kTable_SessionMessageRoot;
        if (!transport) transport = self->fallbackTransport.get();
        exe::SessionTransport_FlushPeerBuffers(transport);
    }
    self->serverTransport = 0;
    self->field_27C = 1;
}

// 76C230
void Session_BroadcastLoadingEnd(Session* self) {
    if (self->role != 1) {
        self->field_27C = 0;
        return;
    }
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 14);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session;
    sessionMessage.name = 1;
    exe::SessionTransport_BroadcastExcept(self->transport, &sessionMessage, 0);
    self->field_27C = 0;
}

// 76C2C0
// to polish: 2 places without a name
Object_14* Session_AllocHostInfoBlob(GameEmbeddedState* self, Ref<Object_12>* to, s32* to2) {
    auto* allocate2 = as<Object_12>(allocate(136u));
    (*to).address = addressOf(allocate2);
    std::memcpy(allocate2, &self->field_100, 136u);
    (*to)->field_26 = self->field_188->field_9C;
    auto* object = pointer<Object_14>(0x30);
    for (;;) {
        at<s32>((*to), s32(addressOf(object))) = object->field_E1952C;
        at<s32>((*to), s32(addressOf(object)) + 4) = object->field_E19530;
        object = advance(object, 8);
        if (s32(addressOf(object)) >= 104) {
            *to2 = 136;
            return object;
        }
    }
}

// 76C340
s32 Session_ClassifyJoinRequest(GameEmbeddedState* self, Object_15* object, u32) {
    if (at<s32>(self->field_188, 156) != 3) return 1;
    const s32 value_12B = self->field_12B;
    if (s8(self->field_128) + s8(value_12B) >= s8(self->field_127)) return 2;
    if (object->field_58 == 0) {
        const s32 value = s8(self->field_12A) - s8(self->field_129) - s8(self->field_128);
        if (value + s8(self->field_127) <= 0) return 3;
    }
    const u32 value_170 = self->field_170;
    const u32 value_174 = self->field_174;
    const u32 value2 = object->field_4C & value_174;
    if ((object->field_48 & value_170) != value_170 || value2 != value_174) return 4;
    const s32 value_31 = object->field_31;
    if (s8(self->field_12C) < value_31 || s8(self->field_12D) > value_31) return 5;
    self->field_12B = u8(u8(value_12B) + 1);
    return 0;
}

// 76C450
void Session_StampPlayerVoiceTime(s32 arg1, s32 arg2) {
    const s32 global_E188A8 = g_E188A8;
    Object_16* object = pointer<Object_16>(global_E188A8 + 1948);
    s32 value = 0;
    for (;;) {
        if (object->field_0 == arg1) {
            exe::PlayerRecord_StampVoiceTime(value * 280 + global_E188A8 + 1864, arg2);
            return;
        }
        ++value;
        object = advance(object, 280);
        if (value >= 8) return;
    }
}

// 76C4A0
void Session_TickTransportCountdowns(Session* self, float x1) {
    if (x1 > 0.5f) x1 = 0.5f;
    auto* fallbackTransport = self->fallbackTransport.get();
    if (fallbackTransport) exe::SessionTransport_TickCountdown(fallbackTransport, x1);
    auto* transport = self->transport.get();
    if (transport) exe::SessionTransport_TickCountdown(transport, x1);
}

// 76C500
void Session_BroadcastQueuedMessages(Session* self) {
    auto* child_25C = self->field_25C.get();
    while (child_25C != self->field_25C.get() + self->field_260) {
        auto* child_25C2 = (*child_25C).get();
        exe::SessionTransport_BroadcastMessage(self->transport, child_25C2);
        if (child_25C2) callVirtual(child_25C2, 0, {1});
    }
    self->field_260 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_SessionMessage28_BuildSwapSlotRefuse), "auto_network", "SessionMessage28_BuildSwapSlotRefuse", GAME_MEMBER(SessionMessage28_BuildSwapSlotRefuse)},
    {EXE_ROW(fn::network::SessionMessage23_ConstructFromSettings), "auto_network", "SessionMessage23_ConstructFromSettings", GAME_MEMBER(SessionMessage23_ConstructFromSettings)},
    {EXE_ROW(fn::network::SessionMessage11_ConstructWithValue), "auto_network", "SessionMessage11_ConstructWithValue", GAME_MEMBER(SessionMessage11_ConstructWithValue)},
    {EXE_ROW(fn::network::BSP_SessionMessage2D_ResolveEntity), "auto_network", "SessionMessage2D_ResolveEntity", GAME_MEMBER(SessionMessage2D_ResolveEntity)},
    {EXE_ROW(fn::sound::BSP_SessionMessage40_BuildMuteRemoteVoice), "auto_network", "SessionMessage40_BuildMuteRemoteVoice", GAME_MEMBER(SessionMessage40_BuildMuteRemoteVoice)},
    {EXE_ROW(fn::network::Session_BroadcastLoadingBegin), "auto_network", "Session_BroadcastLoadingBegin", GAME_MEMBER(Session_BroadcastLoadingBegin)},
    {EXE_ROW(fn::network::Session_BroadcastLoadingEnd), "auto_network", "Session_BroadcastLoadingEnd", GAME_MEMBER(Session_BroadcastLoadingEnd)},
    {EXE_ROW(fn::network::Session_AllocHostInfoBlob), "auto_network", "Session_AllocHostInfoBlob", GAME_MEMBER(Session_AllocHostInfoBlob)},
    {EXE_ROW(fn::network::Session_ClassifyJoinRequest), "auto_network", "Session_ClassifyJoinRequest", GAME_MEMBER(Session_ClassifyJoinRequest)},
    {EXE_ROW(fn::network::Session_StampPlayerVoiceTime), "auto_network", "Session_StampPlayerVoiceTime", GAME_STDCALL(Session_StampPlayerVoiceTime)},
    {EXE_ROW(fn::network::BSP_Session_TickTransportCountdowns), "auto_network", "Session_TickTransportCountdowns", GAME_MEMBER(Session_TickTransportCountdowns)},
    {EXE_ROW(fn::network::BSP_Session_BroadcastQueuedMessages), "auto_network", "Session_BroadcastQueuedMessages", GAME_MEMBER(Session_BroadcastQueuedMessages)},
};
extern "C" const x32::Fn k3a_0076BFE0 = GAME_MEMBER(SessionMessage40_BuildMuteRemoteVoice); extern "C" void k3_0076BFE0(x32::Cpu& c) { k3a_0076BFE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076BA80 = GAME_MEMBER(SessionMessage28_BuildSwapSlotRefuse); extern "C" void k3_0076BA80(x32::Cpu& c) { k3a_0076BA80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076C4A0 = GAME_MEMBER(Session_TickTransportCountdowns); extern "C" void k3_0076C4A0(x32::Cpu& c) { k3a_0076C4A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076C500 = GAME_MEMBER(Session_BroadcastQueuedMessages); extern "C" void k3_0076C500(x32::Cpu& c) { k3a_0076C500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076BD70 = GAME_MEMBER(SessionMessage2D_ResolveEntity); extern "C" void k3_0076BD70(x32::Cpu& c) { k3a_0076BD70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
