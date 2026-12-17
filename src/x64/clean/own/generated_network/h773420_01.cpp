// by hand: fix_network, 15.12.2026; the judge: weak
#include "h773420_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h773420 {
namespace {
// 773420
// to polish: block left with break
void Session_ReceiveRemovePlayer(Session* self, Object_3* object, u32) {
    Object_6* object2{};
    do {
        object2 = as<Object_6>(advance(g_E188A8.get(), object->field_18 * 280 + 1864));
        auto* object_9 = g_F8A2FC.get();
        if (object_9) {
            if (!object2) break;
            callVirtual(object_9, 44, {object2->field_80, object2->field_84});
            exe::VoiceMuteTable_Remove(&self->field_190, object2->field_80, object2->field_84);
        }
        if (object2) {
            auto* child_50 = object2->field_50.get();
            if (child_50) callVirtual(child_50, 0, {1});
        }
    } while (false);
    const s32 value_20 = object2->field_20;
    if (value_20 <= 0) {
        if (value_20 == -1) {
            auto* participantByName = exe::Game_FindParticipantByName(g_E188A8, as<Object_7>(object2->items_58));
            if (participantByName) participantByName->field_A = 0;
        }
    }
    else {
        exe::Game_RestoreMissionParticipantRecord(g_E188A8, value_20);
        auto* game2 = g_E188A8.get();
        const s32 state = game2->state;
        if (state == 13 || state == 10 || state == 16) {
            auto* object3 = as<Object_7>(object2->items_58);
            const s32 value = game2->players[object2->field_20] - s32(addressOf(object3)) + 88;
            s32 value_0{};
            do {
                value_0 = object3->items_0[0];
                at<u8>(object3, value) = u8(value_0);
                object3 = advance(object3, 1);
            } while (u8(value_0) != 0);
        }
    }
    struct { Object_4 part; u8 rest[4]; } local_{};
    Object_4& local = local_.part;
    local.field_20 = 15u;
    local.field_1C = 0;
    local.field_C = 0;
    local.field_0 = object2->field_80;
    auto* object4 = as<Object_7>(object2->items_58);
    local.field_4 = object2->field_84;
    exe::CharacterString_AssignCounted(&local.field_8, object4, s32(std::strlen(as<char>(object4))));
    callVirtual(g_F8A2FC.get(), 87, {&local});
    exe::Game_NotifyPlayerLeft(g_E188A8, object2);
    if (local.field_20 >= 16u) exe::free(at<s32>(&local, 12));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_ReceiveRemovePlayer), "auto_network", "Session_ReceiveRemovePlayer", GAME_MEMBER(Session_ReceiveRemovePlayer)},
};
extern "C" const x32::Fn k3a_00773420 = GAME_MEMBER(Session_ReceiveRemovePlayer); extern "C" void k3_00773420(x32::Cpu& c) { k3a_00773420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
