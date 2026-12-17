// by hand: fix_network, 15.12.2026; the judge: proven
#include "session_receive_add_player_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_session_receive_add_player {
namespace {
// 773120
// to polish: 7 places without a name
void Session_ReceiveAddPlayer(Session* self, Object_3* object, u32) {
    const s32 value_5C = object->field_5C;
    const s32 value_B0 = object->field_B0;
    const s32 value_B4 = object->field_B4;
    const s32 value_B8 = object->field_B8;
    SessionTarget* sessionTarget = pointer<SessionTarget>((addressOf(object) & 0xFFFFFF00u) | object->field_54);
    const s32 value_24 = object->field_24;
    const s32 value_58 = object->field_58;
    auto* game2 = g_E188A8.get();
    const s32 value_20 = object->field_20;
    const s32 value_18 = object->field_18;
    void* p = &object->field_48;
    auto* object2 = &object->field_28;
    exe::Game_OccupyParticipantSlot(game2, value_18, object2, p, value_20, value_24, value_58, sessionTarget, value_5C, value_B0, value_B4, value_B8, object->field_BC);
    auto* object3 = as<Object_12>(advance(g_E188A8.get(), object->field_18 * 280 + 1864));
    object3->field_90 = object->field_60;
    object3->field_94 = object->field_61;
    const s32 localSlot = g_E188A8->localSlot;
    Object_6 local2{};
    Object_7 local3{};
    struct { Object_8 part; u8 rest[4]; } local4_{};
    Object_8& local4 = local4_.part;
    SessionTarget* sessionTarget_8{};
    if (object->field_18 == 0) {
        auto* fallbackTransport = self->fallbackTransport.get();
        if (fallbackTransport->field_10 == 0) {
            sessionTarget_8 = nullptr;
        }
        else {
            auto* child_C = fallbackTransport->field_C.get();
            auto* child_C2 = (*child_C).get();
            sessionTarget_8 = child_C2->sessionTarget_8.get();
        }
    }
    else {
        sessionTarget_8 = as<SessionTarget>(allocate(3520u));
        if (!sessionTarget_8) {
            sessionTarget_8 = nullptr;
        }
        else {
            exe::SessionTarget_Construct(sessionTarget_8, 0, 0);
            sessionTarget_8->field_0 = game::exe::var::rdata::rdata_D03860;
        }
        exe::SessionTarget_ReleaseSlot(sessionTarget_8->sessionTarget_D6C);
        at<s32>(&local2, 2) = 0;
        at<s32>(&local3, 2) = 0;
        part<u16>(local3.field_4, 2) = 0;
        local2.field_0 = 2;
        local2.field_2 = u16(exe::function_A4D494(1000));
        if (callVirtual<bool>(g_F8A2FC.get(), 102)) {
            std::memcpy(&local4, &object->field_62, 36u);
            exe::function_A4D48E(&local4, g_E188A8->field_207C + 2412, &local2.field_4);
            sessionTarget_8->field_D74 = at<s32>(&local2, 0);
            sessionTarget_8->field_D78 = local2.field_4;
            sessionTarget_8->field_D7C = local3.field_0;
            sessionTarget_8->field_D80 = local3.field_4;
        }
        sessionTarget_8->field_D50.address = addressOf(object3);
        sessionTarget = sessionTarget_8;
    }
    object3->sessionTarget_50.address = addressOf(sessionTarget_8);
    if (g_F8A2FC) {
        local4.field_20 = 15u;
        local4.field_1C = 0;
        local4.field_C = 0;
        const s32 value_242 = object->field_24;
        local4.field_0 = object->field_20;
        auto* object4 = &object->field_28;
        local4.field_4 = value_242;
        auto* object5 = advance(object4, 1);
        Object_4* object6{};
        for (;;) {
            object6 = advance(object4, 1);
            if (object4->field_0 == 0) break;
            object4 = object6;
        }
        exe::CharacterString_AssignCounted(&local4.field_8, &object->field_28, s32(addressOf(object6) - addressOf(object5)));
        callVirtual(g_F8A2FC.get(), 86, {&local4, (addressOf(sessionTarget) & 0xFFFFFF00u) | object->field_9E});
        callVirtual(g_F8A2FC.get(), 43, {local4.field_0, local4.field_4});
        exe::VoiceMuteTable_Add(&self->field_190, object->field_20, object->field_24);
        callVirtual(g_F8A2FC.get(), 10);
        if (local4.field_20 >= 16u) exe::free(at<s32>(&local4, 12));
    }
    if (localSlot != object->field_18) return;
    Object_5 local{};
    local.field_0 = 0;
    local.field_4 = 0;
    local.field_8 = 0;
    auto* game3 = g_E188A8.get();
    local.field_0 = game3->field_734;
    local.field_4 = game3->field_730;
    exe::Session_SendMessageE3(&local);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_ReceiveAddPlayer), "net_session_receive_add_player", "Session_ReceiveAddPlayer", GAME_MEMBER(Session_ReceiveAddPlayer)},
};
extern "C" const x32::Fn k3a_00773120 = GAME_MEMBER(Session_ReceiveAddPlayer); extern "C" void k3_00773120(x32::Cpu& c) { k3a_00773120(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
